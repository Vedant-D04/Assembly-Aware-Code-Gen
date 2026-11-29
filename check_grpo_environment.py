#!/usr/bin/env python3
"""CPU-only import and tiny LoRA gradient smoke check. No model downloads."""

import argparse
import importlib.metadata
import json
import platform
import sys
from pathlib import Path


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    print("Importing training libraries; first imports on shared storage may be slow", flush=True)
    import torch
    import datasets
    from peft import LoraConfig, get_peft_model
    from transformers import Qwen2Config, Qwen2ForCausalLM
    from trl import GRPOConfig, GRPOTrainer

    torch.set_num_threads(2)
    torch.manual_seed(42)
    config = Qwen2Config(vocab_size=64, hidden_size=32, intermediate_size=64,
                         num_hidden_layers=1, num_attention_heads=4,
                         num_key_value_heads=2, max_position_embeddings=64,
                         bos_token_id=1, eos_token_id=2, pad_token_id=0,
                         attention_dropout=0.0)
    model = get_peft_model(Qwen2ForCausalLM(config), LoraConfig(
        task_type="CAUSAL_LM", r=4, lora_alpha=8, lora_dropout=0.0,
        target_modules=["q_proj", "v_proj"]))
    tokens = torch.randint(3, 64, (2, 8))
    loss = model(input_ids=tokens, labels=tokens).loss
    loss.backward()
    trainable = [(name, parameter) for name, parameter in model.named_parameters() if parameter.requires_grad]
    if not torch.isfinite(loss) or not any(p.grad is not None and torch.isfinite(p.grad).all() and p.grad.abs().sum() > 0 for _, p in trainable):
        raise RuntimeError("Tiny LoRA backward pass produced no usable gradients")
    # CPU configuration compatibility only, not the proposed pilot hyperparameters.
    trial_config = GRPOConfig(output_dir=str(args.output.parent / "unused_smoke_output"),
                              use_cpu=True, bf16=False, fp16=False, report_to="none",
                              per_device_train_batch_size=1, gradient_accumulation_steps=4,
                              num_generations=4, beta=0.02, use_vllm=False)
    datasets.Dataset.from_dict({"prompt": ["smoke check"]})
    result = {"status": "passed_cpu_smoke", "python": sys.version, "host": platform.node(),
              "packages": {name: importlib.metadata.version(name) for name in [
                  "torch", "transformers", "accelerate", "huggingface-hub", "numpy", "trl", "peft", "datasets", "pyarrow"]},
              "grpo_trainer_import": GRPOTrainer.__name__, "kl_configuration_supported": trial_config.beta == 0.02,
              "tiny_lora_loss": loss.item(), "trainable_parameters": sum(p.numel() for _, p in trainable),
              "scope": "CPU imports and randomly initialized tiny-model backward only; not a Qwen1.5B GRPO training or GPU validation"}
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(result, indent=2) + "\n")
    print(json.dumps(result, indent=2), flush=True)


if __name__ == "__main__":
    main()
