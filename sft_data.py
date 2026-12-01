"""Audited training-only references, assistant-only labels and padding for SFT."""
import hashlib
import json
from collections import Counter

from grpo_reference_preflight import inputs, safe_path, sha
from original_example_suite import load_suite, training_selection, verified_cases
from step2_qwen14b_baseline import PROMPT


def prepare_references(root, suite_path, expected_count=538):
    print('Verifying source/sample hashes and split membership...', flush=True)
    index, humans, _, meta, audit = inputs(root, 1, 42)
    suite = load_suite(suite_path, audit)
    selected = training_selection(suite, 0, 42)
    if len(selected) != expected_count:
        raise ValueError(f'Expected {expected_count} eligible training references, found {len(selected)}')
    records = []
    for pid in selected:
        cases = verified_cases(suite_path.parent, suite['problems'][pid])
        human = humans[pid]
        if human['status'].lower() != 'correct':
            raise ValueError(f'Failed human reference cannot be a supervised target: {pid}')
        path = safe_path(root, f"Project_CodeNet/data/{pid}/C++/{human['submission_id']}.cpp")
        if sha(path) != human['source_hash']:
            raise ValueError(f'Human reference changed: {pid}')
        code = path.read_text()
        if not code.strip():
            raise ValueError(f'Empty supervised target: {pid}')
        statement = index[pid]['problem_statement']
        records.append({'problem_id': pid, 'prompt': PROMPT.format(statement=statement), 'solution': code,
                        'human_submission_id': human['submission_id'], 'source_sha256': sha(path),
                        'statement_sha256': hashlib.sha256(statement.encode()).hexdigest(), 'original_examples': len(cases)})
    manifest = json.loads((audit / 'split_manifest.json').read_text())
    validation = manifest['validation']['problems']
    forbidden = set(validation) | set(manifest['evaluation']['problems'])
    if set(selected) & forbidden:
        raise ValueError('Supervised targets overlap validation/evaluation')
    for pid in validation:
        verified_cases(suite_path.parent, suite['problems'][pid])
    print(f'References ready: {len(records)} training targets; {len(validation)} validation problems; evaluation excluded', flush=True)
    return records, {'example_suite_sha256': sha(suite_path), 'split_manifest_sha256': sha(audit / 'split_manifest.json'),
                     'original_index_sha256': sha(audit / 'original_sample_index.jsonl'),
                     'human_references_sha256': sha(audit / 'human_references.csv'),
                     'selected_training_ids': selected, 'validation_ids': sorted(validation),
                     'compiler': meta['compiler'], 'generated_tests_used': False}


def encode_reference(tokenizer, record, context_limit):
    if not getattr(tokenizer, 'is_fast', False):
        raise ValueError('Assistant masking requires a fast tokenizer with character offsets')
    user = [{'role': 'user', 'content': record['prompt']}]
    prefix_text = tokenizer.apply_chat_template(user, tokenize=False, add_generation_prompt=True)
    full_text = tokenizer.apply_chat_template(user + [{'role': 'assistant', 'content': record['solution']}],
                                             tokenize=False, add_generation_prompt=False)
    if not prefix_text or not record['solution'].strip() or not full_text.startswith(prefix_text + record['solution']):
        raise ValueError(f"Chat rendering changed the prompt or reference text: {record['problem_id']}")
    encoded = tokenizer(full_text, add_special_tokens=False, return_offsets_mapping=True, truncation=False)
    full, offsets = encoded['input_ids'], encoded['offset_mapping']
    if len(full) != len(offsets):
        raise ValueError('Tokenizer offsets and IDs differ in length')
    if len(full) > context_limit:
        raise ValueError(f"{record['problem_id']}: {len(full)} tokens exceeds {context_limit}; refusing truncation or silent exclusion")
    boundary, code_end = len(prefix_text), len(prefix_text) + len(record['solution'])
    labels, crossing = [], 0
    covered = bytearray(len(record['solution']))
    for token, (start, end) in zip(full, offsets):
        if not 0 <= start <= end <= len(full_text):
            raise ValueError('Invalid tokenizer character offsets')
        if start < boundary < end:
            crossing += 1
            if full_text[boundary:min(end, code_end)].strip():
                raise ValueError(f"Boundary token overlaps non-whitespace solution text: {record['problem_id']}")
        supervised = start >= boundary and end > start
        labels.append(token if supervised else -100)
        if supervised:
            lo, hi = max(start, boundary) - boundary, min(end, code_end) - boundary
            if lo < hi:
                covered[lo:hi] = b'\x01' * (hi - lo)
    if any(not char.isspace() and not covered[i] for i, char in enumerate(record['solution'])):
        raise ValueError(f"Non-whitespace solution content lacks supervised coverage: {record['problem_id']}")
    if not any(label != -100 for label in labels):
        raise ValueError('Supervised answer has no tokens')
    if tokenizer.eos_token_id is not None and not any(
            label == tokenizer.eos_token_id and start >= code_end
            for label, (start, _) in zip(labels, offsets)):
        raise ValueError('Assistant end token is not supervised')
    return {'problem_id': record['problem_id'], 'input_ids': full, 'attention_mask': [1] * len(full),
            'labels': labels, 'boundary_masked_tokens': crossing}


def padded_batch(features, pad_id):
    if not features:
        raise ValueError('Empty training batch')
    width = max(len(f['input_ids']) for f in features)
    batch = {'input_ids': [], 'attention_mask': [], 'labels': []}
    for f in features:
        n = len(f['input_ids'])
        if len(f['labels']) != n or f['attention_mask'] != [1] * n:
            raise ValueError('Malformed or already padded feature')
        if not any(label != -100 for label in f['labels']):
            raise ValueError('No supervised labels in training example')
        batch['input_ids'].append(f['input_ids'] + [pad_id] * (width - n))
        batch['attention_mask'].append(f['attention_mask'] + [0] * (width - n))
        # Pad by position, not token value: real EOS tokens may equal pad_id.
        batch['labels'].append(f['labels'] + [-100] * (width - n))
    return batch


def coverage_status(selected, counts, epochs):
    unexpected = set(counts) - set(selected)
    bad = {pid: counts.get(pid, 0) for pid in selected if counts.get(pid, 0) != epochs}
    return {'complete': not unexpected and not bad, 'expected_epochs': epochs,
            'unique_problems': len(set(counts) & set(selected)), 'examples_collated': sum(counts.values()),
            'unexpected_ids': sorted(unexpected), 'incorrect_exposure_counts': bad}


class AssistantCollator:
    def __init__(self, pad_id):
        self.pad_id = pad_id
        self.counts = Counter()

    def __call__(self, features):
        import torch
        batch = padded_batch(features, self.pad_id)
        self.counts.update(f['problem_id'] for f in features)
        return {k: torch.tensor(v, dtype=torch.long) for k, v in batch.items()}
