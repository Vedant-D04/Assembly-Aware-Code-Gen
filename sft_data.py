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
    user = [{'role': 'user', 'content': record['prompt']}]
    prefix = tokenizer.apply_chat_template(user, tokenize=True, add_generation_prompt=True)
    full = tokenizer.apply_chat_template(user + [{'role': 'assistant', 'content': record['solution']}],
                                         tokenize=True, add_generation_prompt=False)
    if not prefix or full[:len(prefix)] != prefix:
        raise ValueError(f"Chat template boundary is not prefix-stable: {record['problem_id']}")
    if len(full) > context_limit:
        raise ValueError(f"{record['problem_id']}: {len(full)} tokens exceeds {context_limit}; refusing truncation or silent exclusion")
    if len(full) <= len(prefix):
        raise ValueError('Supervised answer has no tokens')
    return {'problem_id': record['problem_id'], 'input_ids': full, 'attention_mask': [1] * len(full),
            'labels': [-100] * len(prefix) + full[len(prefix):]}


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
