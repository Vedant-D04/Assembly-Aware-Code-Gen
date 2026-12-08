"""Ask the saved LoRA adapter for a short C++ optimization playbook."""

import argparse
from pathlib import Path
from types import SimpleNamespace

from pilot import MODEL, REVISION, adapter_for
from grpo_reference_preflight import sha

PROMPT = """Write a short, general playbook for rewriting an accepted C++17 program.
The goal is to reduce its weighted static x86-64 instruction count under g++ -O3 while
preserving behavior for all valid inputs and keeping measured runtime within 2.5% of the seed.

In at most five short bullets, describe which changes you would look for in the C++ and
its compiler assembly, which correctness rules you would protect, and how you would
verify the rewrite. Make each rule concrete and applicable across programs. Return text only.
"""


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--run", type=Path, required=True)
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    adapter = adapter_for(SimpleNamespace(run=args.run, arm="trained"), sha(args.run / "snapshot.json"))

    import torch
    from peft import PeftModel
    from transformers import AutoModelForCausalLM, AutoTokenizer

    tokenizer = AutoTokenizer.from_pretrained(MODEL, revision=REVISION, local_files_only=True)
    model = AutoModelForCausalLM.from_pretrained(
        MODEL, revision=REVISION, torch_dtype=torch.bfloat16, attn_implementation="sdpa",
        device_map={"": 0}, use_safetensors=True, local_files_only=True)
    model = PeftModel.from_pretrained(model, str(adapter), is_trainable=False).eval()
    chat = tokenizer.apply_chat_template(
        [{"role": "user", "content": PROMPT}], tokenize=False, add_generation_prompt=True)
    batch = tokenizer(chat, return_tensors="pt").to("cuda:0")
    limit = 384
    with torch.inference_mode():
        answer = model.generate(**batch, max_new_tokens=limit, do_sample=False, temperature=None,
                                top_p=None, top_k=None, pad_token_id=tokenizer.eos_token_id)
    ids = answer[0, batch["input_ids"].shape[1]:]
    text = tokenizer.decode(ids, skip_special_tokens=True).strip()
    if not text:
        raise RuntimeError("The adapter returned an empty playbook")
    args.output.write_text(text + "\n")
    print(text, flush=True)
    if len(ids) >= limit:
        print("Response reached the output token budget.", flush=True)
    print(f"Saved {args.output}", flush=True)


if __name__ == "__main__":
    main()
