"""Sample additional rewrites using the pilot's Qwen generation path."""

import copy
import importlib.metadata
import time
from pathlib import Path

from grpo_reference_preflight import load, save, sha
from step2_qwen14b_baseline import extract_code


def generate_samples(args, selected, audit, output):
    print(f"Importing GPU libraries for {args.method} validation generation...", flush=True)
    import torch
    from transformers import AutoModelForCausalLM, AutoTokenizer, set_seed
    if not torch.cuda.is_available():
        raise ValueError("GPU required for validation generation")
    directory = output / args.method
    directory.mkdir(parents=True, exist_ok=True)
    model_id, revision = args.model, args.revision
    max_new_tokens = args.max_new_tokens
    contexts = args.revision_contexts
    first_draw = getattr(args, "first_draw", 1)
    config = {"model": model_id, "revision": revision, "method": args.method,
              "validation_ids": selected, "seed": 42, "draws": args.draws, "do_sample": True,
              "temperature": 0.7, "top_p": 0.95, "max_new_tokens": max_new_tokens,
              "precision": "bf16", "revision_contexts_sha256": args.revision_contexts_sha256,
              "script_sha256": sha(Path(__file__)),
              "split_manifest_sha256": sha(audit / "split_manifest.json"),
              "original_index_sha256": sha(audit / "original_sample_index.jsonl"),
              "adapter_config_sha256": sha(args.adapter / "adapter_config.json") if args.adapter else None,
              "adapter_weights_sha256": sha(args.adapter / "adapter_model.safetensors") if args.adapter else None,
              "packages": {name: importlib.metadata.version(name) for name in ["torch", "transformers", "peft"]}}
    if first_draw != 1:
        config["first_draw"] = first_draw
    metadata = directory / "run_meta.json"
    if metadata.exists() and load(metadata) != config:
        raise ValueError("Validation generation configuration changed; use a new output directory")
    save(metadata, config)
    pending = [(pid, draw) for pid in selected for draw in range(first_draw, first_draw + args.draws)
               if not (directory / pid / f"sample-{draw}" / "generation.json").exists()]
    if not pending:
        print(f"{args.method}: all {len(selected) * args.draws} generations already recorded", flush=True)
        return
    set_seed(42)
    tokenizer = AutoTokenizer.from_pretrained(model_id, revision=revision)
    model = AutoModelForCausalLM.from_pretrained(model_id, revision=revision,
        torch_dtype=torch.bfloat16, attn_implementation="sdpa", device_map={"": 0}, use_safetensors=True)
    if args.adapter:
        from peft import PeftModel
        model = PeftModel.from_pretrained(model, str(args.adapter), is_trainable=False)
    model.eval()
    generation = copy.deepcopy(model.generation_config)
    generation.do_sample = True
    generation.num_beams = 1
    generation.temperature = config['temperature']
    generation.top_p = config['top_p']
    generation.top_k = 0
    generation.pad_token_id = tokenizer.eos_token_id
    for number, (pid, draw) in enumerate(pending, 1):
        seed = 42 + int(pid[1:]) + draw * 100000
        set_seed(seed)
        folder = directory / pid / f"sample-{draw}"
        folder.mkdir(parents=True, exist_ok=True)
        prompt = contexts[pid]["retry_prompt"]
        (folder / "prompt.txt").write_text(prompt)
        chat = tokenizer.apply_chat_template([{"role": "user", "content": prompt}], tokenize=False, add_generation_prompt=True)
        encoded = tokenizer(chat, return_tensors="pt").to("cuda:0")
        length = encoded["input_ids"].shape[1]
        result = {"problem_id": pid, "method": args.method, "input_tokens": length,
                  "generated_tokens": 0, "status": "context_limit", "draw": draw, "sample_seed": seed}
        if length + max_new_tokens <= model.config.max_position_embeddings:
            try:
                torch.cuda.synchronize()
                started = time.perf_counter()
                with torch.inference_mode():
                    generated = model.generate(**encoded, generation_config=generation, max_new_tokens=max_new_tokens)
                torch.cuda.synchronize()
                result["generation_seconds"] = time.perf_counter() - started
                tokens = generated[0, length:]
                text = tokenizer.decode(tokens, skip_special_tokens=True)
                (folder / "raw_response.txt").write_text(text)
                result.update(generated_tokens=len(tokens), hit_token_limit=len(tokens) >= max_new_tokens)
                try:
                    code = extract_code(text)
                except ValueError as exc:
                    result.update(status="invalid_output", error=str(exc))
                else:
                    source = folder / "solution.cpp"
                    source.write_text(code)
                    result.update(status="generated", source_sha256=sha(source))
                del tokens, generated
            except torch.cuda.OutOfMemoryError as exc:
                result.update(status="generation_oom", error=str(exc)[:1000])
                torch.cuda.empty_cache()
        save(folder / "generation.json", result)
        print(f"{args.method} [{number}/{len(pending)}] {pid}/sample-{draw}: {result['status']}", flush=True)
