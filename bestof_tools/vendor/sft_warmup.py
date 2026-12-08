#!/usr/bin/env python3
"""SFT warm-up on audited human references; no RL reward or held-out targets."""
import argparse
import importlib.metadata
import json
import math
import platform
import random
import subprocess
import sys
from pathlib import Path

import sft_data
from grpo_reference_preflight import load, save, sha
from grpo_train_smoke import MODEL, REVISION
from sft_data import prepare_references, encode_reference, AssistantCollator, coverage_status


def make_training_checks(callback_base, collator, output):
    class Checks(callback_base):
        def on_log(self, args, state, control, logs=None, **kwargs):
            for key in ['loss', 'grad_norm']:
                if key in (logs or {}) and not math.isfinite(float(logs[key])):
                    raise RuntimeError(f'Nonfinite SFT training metric: {key}={logs[key]}')
            if state.global_step == 1:
                value = (logs or {}).get('grad_norm')
                if value is None or not math.isfinite(float(value)) or float(value) <= 0:
                    raise RuntimeError(f'First SFT update lacks a finite nonzero gradient norm: {value}')

        def on_epoch_end(self, args, state, control, **kwargs):
            save(output / 'coverage.json', {'epoch': state.epoch,
                 'counts': dict(collator.counts), 'distinct_problems': len(collator.counts)})
    return Checks()


def tokenize_references(records, output, model_id=MODEL, revision=REVISION):
    from transformers import AutoConfig, AutoTokenizer
    tokenizer = AutoTokenizer.from_pretrained(model_id, revision=revision, use_fast=True)
    tokenizer.padding_side = 'right'
    if tokenizer.pad_token_id is None:
        tokenizer.pad_token = tokenizer.eos_token
    context = AutoConfig.from_pretrained(model_id, revision=revision).max_position_embeddings
    encoded, lengths = [], []
    for number, row in enumerate(records, 1):
        feature = encode_reference(tokenizer, row, context)
        encoded.append(feature)
        labels = sum(v != -100 for v in feature['labels'])
        lengths.append({k: row[k] for k in ['problem_id', 'human_submission_id', 'source_sha256', 'statement_sha256', 'original_examples']})
        lengths[-1].update(total_tokens=len(feature['input_ids']), supervised_tokens=labels,
                           prompt_or_boundary_masked_tokens=len(feature['input_ids']) - labels,
                           boundary_masked_tokens=feature['boundary_masked_tokens'])
        if number % 100 == 0 or number == len(records):
            print(f'Full statement/solution encoded: {number}/{len(records)}; no truncation', flush=True)
    save(output / 'tokenization_audit.json', {'context_limit': context, 'assistant_only_loss': True,
         'masking_protocol': 'full_conversation_character_offsets_v2',
         'boundary_policy': 'mask tokens crossing prompt boundary only when answer overlap is whitespace',
         'non_whitespace_code_supervision_complete': True,
         'data_script_sha256': sha(Path(sft_data.__file__)),
         'truncated': 0, 'excluded': 0, 'examples': lengths})
    print(f"Tokenization passed: {len(records)} references; boundary-spanning whitespace tokens masked in {sum(r['boundary_masked_tokens'] > 0 for r in lengths)} references", flush=True)
    return encoded, tokenizer


def assistant_suffix_loss(model, inputs, num_items_in_batch=None):
    """Causal LM loss over assistant labels, without materializing prompt logits."""
    import torch
    from torch.nn import functional as F

    labels = inputs["labels"]
    if labels.shape[0] != 1:
        raise ValueError("Assistant suffix loss requires a single example per microbatch")
    start = int((labels[0] != -100).nonzero(as_tuple=True)[0][0])
    if start < 1:
        raise ValueError("Expected a prompt before the assistant labels")
    model_inputs = {name: value for name, value in inputs.items() if name != "labels"}
    outputs = model(**model_inputs, logits_to_keep=labels.shape[1] - start + 1)
    logits = outputs.logits[:, :-1, :].float()
    targets = labels[:, start:].to(logits.device)
    flat_logits = logits.reshape(-1, logits.shape[-1])
    flat_targets = targets.reshape(-1)
    if num_items_in_batch is None:
        loss = F.cross_entropy(flat_logits, flat_targets, ignore_index=-100)
    else:
        divisor = torch.as_tensor(num_items_in_batch, device=logits.device)
        loss = F.cross_entropy(flat_logits, flat_targets, ignore_index=-100, reduction="sum") / divisor
    return loss, outputs


def training_indices(size, epoch, seed):
    indices = list(range(size))
    if epoch:
        random.Random(seed + epoch).shuffle(indices)
    return indices


def train(args, records, provenance):
    print('Importing SFT libraries in the existing GRPO environment...', flush=True)
    import torch
    from datasets import Dataset
    from peft import LoraConfig, get_peft_model
    from transformers import AutoModelForCausalLM, Trainer, TrainerCallback, TrainingArguments, set_seed
    expected = {'torch': '2.5.1+cu121', 'transformers': '4.57.6', 'accelerate': '1.10.1', 'peft': '0.17.1', 'datasets': '3.6.0'}
    actual = {k: importlib.metadata.version(k) for k in expected}
    if actual != expected:
        raise ValueError(f'Environment changed: {actual}; do not silently change the training stack')
    if not torch.cuda.is_available() or not torch.cuda.is_bf16_supported():
        raise ValueError('SFT requires the allocated BF16 GPU')
    sharded = getattr(args, "sharded", False)
    if sharded and torch.cuda.device_count() != 2:
        raise ValueError("The full-length pilot requires two visible GPUs in a single process")
    args.output.mkdir(parents=True, exist_ok=False)
    set_seed(42)
    encoded, tokenizer = tokenize_references(records, args.output, args.model, args.revision)
    placement = {"device_map": "balanced"} if sharded else {}
    model = AutoModelForCausalLM.from_pretrained(args.model, revision=args.revision, torch_dtype=torch.bfloat16,
                                               attn_implementation='sdpa', use_safetensors=True, low_cpu_mem_usage=True,
                                               **placement)
    if sharded and set(model.hf_device_map.values()) != {0, 1}:
        raise ValueError(f"Expected a GPU-only split across both cards: {model.hf_device_map}")
    model.config.use_cache = False
    lora = LoraConfig(task_type='CAUSAL_LM', r=8, lora_alpha=16, lora_dropout=0,
                     target_modules=['q_proj', 'k_proj', 'v_proj', 'o_proj', 'gate_proj', 'up_proj', 'down_proj'])
    model = get_peft_model(model, lora)
    ordered_first_epoch = getattr(args, "ordered_first_epoch", False)
    expected_order = []
    seen_order = []
    if ordered_first_epoch:
        expected_order = [encoded[i]["problem_id"] for epoch in range(args.epochs)
                          for i in training_indices(len(encoded), epoch, 42)]

    class OrderCheckedCollator(AssistantCollator):
        def __call__(self, features):
            ids = [item["problem_id"] for item in features]
            offset = len(seen_order)
            if ids != expected_order[offset:offset + len(ids)]:
                raise RuntimeError(f"Training order differs from the frozen schedule at example {offset + 1}")
            seen_order.extend(ids)
            return super().__call__(features)

    collator_class = OrderCheckedCollator if ordered_first_epoch else AssistantCollator
    collator = collator_class(tokenizer.pad_token_id)
    learning_rate = getattr(args, "learning_rate", 2e-5)
    settings = TrainingArguments(output_dir=str(args.output), num_train_epochs=args.epochs, max_steps=-1,
        per_device_train_batch_size=1, gradient_accumulation_steps=4, learning_rate=learning_rate,
        lr_scheduler_type='cosine', warmup_ratio=0.05, optim='adamw_torch', max_grad_norm=1,
        weight_decay=0, bf16=True, fp16=False, gradient_checkpointing=True,
        gradient_checkpointing_kwargs={'use_reentrant': False}, save_strategy='epoch', save_total_limit=args.epochs,
        logging_steps=5, logging_first_step=True, logging_nan_inf_filter=False,
        eval_strategy='no', report_to='none', seed=42, data_seed=42,
        dataloader_drop_last=False, dataloader_num_workers=0, remove_unused_columns=False,
        save_safetensors=True)

    class AssistantSuffixTrainer(Trainer):
        def compute_loss(self, model, inputs, return_outputs=False, num_items_in_batch=None):
            loss, outputs = assistant_suffix_loss(model, inputs, num_items_in_batch)
            return (loss, outputs) if return_outputs else loss

    class OrderedFirstEpochTrainer(AssistantSuffixTrainer):
        def _get_train_sampler(self, train_dataset=None):
            dataset = self.train_dataset if train_dataset is None else train_dataset
            seed = self.args.data_seed

            class FirstEpochSampler(torch.utils.data.SequentialSampler):
                epoch = 0

                def set_epoch(self, epoch):
                    self.epoch = epoch

                def __iter__(self):
                    return iter(training_indices(len(self), self.epoch, seed))

            return FirstEpochSampler(dataset)

    assistant_logits_only = sharded or getattr(args, "assistant_logits_only", False)
    trainer_class = AssistantSuffixTrainer if assistant_logits_only else Trainer
    if ordered_first_epoch:
        trainer_class = OrderedFirstEpochTrainer
    trainer = trainer_class(model=model, args=settings, train_dataset=Dataset.from_list(encoded),
                      data_collator=collator, processing_class=tokenizer,
                      callbacks=[make_training_checks(TrainerCallback, collator, args.output)])
    if trainer.accelerator.num_processes != 1:
        raise ValueError('This warm-up is configured for one GPU process')
    if sharded and not trainer.is_model_parallel:
        raise ValueError("Trainer did not recognize the two-GPU model split")
    before = {n: p.detach().cpu().clone() for n, p in model.named_parameters() if p.requires_grad}
    if not before:
        raise ValueError('No trainable adapter parameters')
    metadata = {'status': 'running', 'training_method': 'supervised_assistant_only_cross_entropy',
        'model': args.model, 'revision': args.revision, 'provenance': provenance, 'epochs_requested': args.epochs,
        'packages': actual, 'host': platform.node(), 'gpu': torch.cuda.get_device_name(0),
        'config': settings.to_dict(), 'lora': json.loads(json.dumps(lora.to_dict(), default=lambda v: sorted(v) if isinstance(v, set) else str(v))),
        'script_sha256': sha(Path(__file__)),
        'data_script_sha256': sha(Path(sft_data.__file__)),
        'parameter_placement': model.hf_device_map if sharded else 'single_gpu',
        'assistant_logits_only': assistant_logits_only,
        'ordered_first_epoch': ordered_first_epoch,
        'expected_optimizer_steps': args.epochs * math.ceil(len(records) / settings.gradient_accumulation_steps),
        'longest_sequence_tokens': max(len(r['input_ids']) for r in encoded),
        'reward_function': None, 'instruction_reward': False, 'kl_regularization': False,
        'target_loss_scope': 'assistant solution and assistant end tokens only; prompt and padding masked'}
    save(args.output / 'sft_metadata.json', metadata)
    print(f'Starting SFT: {len(records)} accepted reference solutions, {args.epochs} epochs; one checkpoint per epoch', flush=True)
    try:
        result = trainer.train()
        if ordered_first_epoch:
            if seen_order != expected_order:
                raise RuntimeError("Training did not consume the full frozen schedule")
            save(args.output / "training_order.json", {
                "epochs": [seen_order[i:i + len(records)] for i in range(0, len(seen_order), len(records))]
            })
        trainer.save_model(str(args.output / 'adapter'))
        tokenizer.save_pretrained(str(args.output / 'adapter'))
        coverage = coverage_status(provenance['selected_training_ids'], collator.counts, args.epochs)
        changed = any(not torch.equal(p.detach().cpu(), before[n]) for n, p in model.named_parameters() if n in before)
        metadata.update(status='completed', optimizer_steps=trainer.state.global_step, epoch=trainer.state.epoch,
                        coverage=coverage, adapter_parameters_changed=changed, trainer_metrics=result.metrics,
                        max_gpu_memory_allocated_gib=max(torch.cuda.max_memory_allocated(i)
                                                         for i in range(torch.cuda.device_count())) / 1024**3)
        if (not coverage['complete'] or not changed or trainer.state.epoch < args.epochs - 1e-6
                or trainer.state.global_step != metadata['expected_optimizer_steps']):
            raise RuntimeError('SFT coverage, epoch completion or adapter-update check failed')
    except Exception as exc:
        metadata.update(status='failed', error=repr(exc))
        save(args.output / 'sft_metadata.json', metadata)
        raise
    save(args.output / 'sft_metadata.json', metadata)
    print(json.dumps({k: metadata[k] for k in ['status', 'optimizer_steps', 'epoch', 'coverage', 'adapter_parameters_changed', 'max_gpu_memory_allocated_gib']}, indent=2), flush=True)


def generate(args, provenance):
    from grpo_reference_preflight import inputs
    from grpo_pilot_validation import generate as generate_saved
    index, _, _, _, audit = inputs(args.dataset_root, 1, 42)
    if (args.method == 'trained') != (args.adapter is not None):
        raise ValueError('Use base without an adapter or trained with an SFT adapter')
    if args.adapter and not (args.adapter / 'adapter_model.safetensors').is_file():
        raise ValueError('Missing SFT checkpoint adapter')
    generate_saved(args, index, provenance['validation_ids'], audit, args.output)


def validate(args, provenance):
    training = args.run / 'training'
    metadata = load(training / 'sft_metadata.json')
    if metadata['status'] != 'completed' or metadata['provenance'] != provenance:
        raise ValueError('SFT did not complete with the same certified dataset')
    checkpoints = {}
    for path in training.glob('checkpoint-*'):
        state = load(path / 'trainer_state.json')
        epoch = round(state['epoch'])
        if not math.isclose(state['epoch'], epoch, abs_tol=1e-6) or epoch in checkpoints:
            raise ValueError('Unexpected or duplicate epoch checkpoint')
        checkpoints[epoch] = path
    expected = set(range(1, metadata['epochs_requested'] + 1))
    if set(checkpoints) != expected:
        raise ValueError(f'Missing epoch checkpoints: {sorted(expected - set(checkpoints))}')
    tools = Path(__file__).resolve().parent
    wrapper = tools.parent / 'nyu_grpo_run.sh'
    validation = args.run / 'validation_checkpoints'
    validation.mkdir(exist_ok=False)
    def call_generate(output, method, adapter=None):
        cmd = ['bash', str(wrapper), '--gpu', 'python', '-u', str(Path(__file__).resolve()), 'generate',
               '--dataset-root', str(args.dataset_root), '--example-suite', str(args.example_suite),
               '--model', metadata['model'], '--revision', metadata['revision'],
               '--output', str(output), '--method', method]
        if adapter:
            cmd += ['--adapter', str(adapter)]
        subprocess.run(cmd, check=True)
    base = validation / 'base_generation'
    call_generate(base, 'base')
    summary = {'training_method': 'supervised_warmup_not_grpo', 'checkpoints': {}}
    for epoch, adapter in sorted(checkpoints.items()):
        pair = validation / f'epoch{epoch}'
        pair.mkdir()
        (pair / 'base').symlink_to((base / 'base').resolve(), target_is_directory=True)
        call_generate(pair, 'trained', adapter)
        subprocess.run([sys.executable, '-u', str(tools / 'recheck_original_examples.py'),
            '--dataset-root', str(args.dataset_root), '--example-suite', str(args.example_suite),
            '--validation-root', str(pair), '--output', str(pair / 'all_original_examples')], check=True)
        comparison = load(pair / 'all_original_examples/comparison_summary.json')
        summary['checkpoints'][f'epoch{epoch}'] = {k: v for k, v in comparison.items() if k != 'results'}
        summary['checkpoints'][f'epoch{epoch}']['adapter_path'] = str(adapter)
        save(validation / 'sft_comparison_summary.json', summary)
        print(f"SFT epoch {epoch}: {comparison['per_method']}; matched={comparison['common_passing_count']}", flush=True)
    print(f'SFT validation complete: {validation / "sft_comparison_summary.json"}', flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('phase', choices=['preflight', 'tokenize-check', 'train', 'generate', 'validate'])
    parser.add_argument('--dataset-root', type=Path, required=True)
    parser.add_argument('--example-suite', type=Path, required=True)
    parser.add_argument('--output', type=Path)
    parser.add_argument('--run', type=Path)
    parser.add_argument('--epochs', type=int, default=3)
    parser.add_argument('--method', choices=['base', 'trained'])
    parser.add_argument('--adapter', type=Path)
    parser.add_argument('--model', default=MODEL)
    parser.add_argument('--revision', default=REVISION)
    args = parser.parse_args()
    for field in ['dataset_root', 'example_suite', 'output', 'run', 'adapter']:
        if getattr(args, field) is not None:
            setattr(args, field, getattr(args, field).resolve())
    if args.epochs < 1:
        parser.error('Epoch count must be positive')
    if args.phase in ['tokenize-check', 'train', 'generate'] and args.output is None:
        parser.error('--output is required')
    if args.phase == 'generate' and not args.method:
        parser.error('--method is required')
    if args.phase == 'validate' and args.run is None:
        parser.error('--run is required')
    records, provenance = prepare_references(args.dataset_root, args.example_suite)
    if args.phase == 'preflight':
        compiler = subprocess.run(['g++', '--version'], capture_output=True, text=True, check=True).stdout.splitlines()[0]
        target = subprocess.run(['g++', '-dumpmachine'], capture_output=True, text=True, check=True).stdout.strip()
        if compiler != provenance['compiler']['version'] or target != provenance['compiler']['target']:
            raise ValueError('Run preflight on the NYU host with audited GCC, outside Singularity')
        print('SFT preflight passed. No model imported/downloaded or GPU used.', flush=True)
    elif args.phase == 'tokenize-check':
        args.output.mkdir(parents=True, exist_ok=False)
        tokenize_references(records, args.output, args.model, args.revision)
        print('CPU tokenizer check complete; no model weights loaded or updated.', flush=True)
    elif args.phase == 'train':
        train(args, records, provenance)
    elif args.phase == 'generate':
        generate(args, provenance)
    else:
        validate(args, provenance)


if __name__ == '__main__':
    main()
