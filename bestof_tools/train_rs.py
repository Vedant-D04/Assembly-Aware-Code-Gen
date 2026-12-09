"""Step 3: fine-tune on the model's own best real wins plus the 167 human-derived records.

Runs in the GRPO overlay on one A100 (bash nyu_grpo_run.sh --gpu ...).

Selection, per training problem, from a scored best-of-8 run on the training split:
  - candidate is a verified improvement (originals, lower weighted count, runtime gate),
  - it also passes the human-agreement tests (and so does its endl-cleaned scored program),
  - the upper bound of its paired runtime ratio interval is at most --max-runtime-bound (1.01),
  - prompt plus answer fit --token-cap (4,096, the cap 62577 was trained with).
Among those, keep the largest count reduction (ties: fewer generated tokens). The target is the
model's raw answer (short explanation plus code block), checked to extract to the scored program.

Training: a fresh rank-8 LoRA on the base model with the 62577 recipe (sft_warmup.train,
2e-5, 3 epochs, assistant-only loss). Self-generated records use the ID "<pid>#self" so a
problem can contribute both its human-derived record and its own win.
"""

import argparse
import json
import os
import sys
from pathlib import Path
from types import SimpleNamespace

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import bestof  # noqa: E402


def choose(run, plan, scores, tokenizer, cap, bound):
    from sft_data import encode_reference

    records, report = [], {}
    for pid in sorted(scores):
        score = scores[pid]
        folders = bestof.candidate_folders(run, pid)
        options = []
        for (arm, draw, folder), row in zip(folders, score["candidates"]):
            interval = row.get("paired_interval_95") or [None, None]
            if not (bestof.is_win(row) and bestof.passes_strong(row) and interval[1] is not None
                    and interval[1] <= bound):
                continue
            options.append((-row["count_reduction_percent"], row.get("generated_tokens", 0), arm, draw, folder, row))
        if not options:
            report[pid] = {"status": "no_qualifying_win"}
            continue
        prompt = plan["problems"][pid]["retry_prompt"]
        chosen = None
        for _, _, arm, draw, folder, row in sorted(options, key=lambda o: o[:2]):
            answer = (folder / "raw_response.txt").read_text().strip()
            generation = json.loads((folder / "generation.json").read_text())
            code = (folder / "solution.cpp").read_text()
            if (bestof.extract_code(answer) != code or bestof.sha(folder / "solution.cpp") != generation["source_sha256"]
                    or (folder / "prompt.txt").read_text() != prompt):
                raise ValueError(f"Saved answer does not match its scored program: {folder}")
            record = {"problem_id": f"{pid}#self", "prompt": prompt, "solution": answer,
                      "human_submission_id": None, "source_sha256": generation["source_sha256"],
                      "statement_sha256": None, "original_examples": None}
            length = len(encode_reference(tokenizer, record, 10 ** 9)["input_ids"])
            if length <= cap:
                chosen = record
                report[pid] = {"status": "selected", "arm": arm, "draw": draw, "tokens": length,
                               "count_reduction_percent": row["count_reduction_percent"],
                               "runtime_bound": row["paired_interval_95"][1], "qualifying": len(options)}
                break
        if chosen is None:
            report[pid] = {"status": "over_token_cap", "qualifying": len(options)}
        else:
            records.append(chosen)
    return records, report


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--bestof-run", type=Path, required=True, help="Scored best-of-8 run on the training split")
    parser.add_argument("--parent", type=Path, required=True, help="rewrite-ordered167-62577 run folder")
    parser.add_argument("--out", type=Path, required=True)
    parser.add_argument("--max-runtime-bound", type=float, default=1.01)
    parser.add_argument("--token-cap", type=int, default=4096)
    parser.add_argument("--learning-rate", type=float, default=2e-5)
    parser.add_argument("--epochs", type=int, default=3)
    parser.add_argument("--select-only", action="store_true")
    args = parser.parse_args()

    from transformers import AutoTokenizer
    run = args.bestof_run
    prepared, plan = bestof.load(run / "prepared.json"), bestof.load(run / "plan.json")
    if prepared.get("split") != "training":
        raise ValueError("Self-training data must come from the training split")
    parent_meta = bestof.load(args.parent / "training/sft_metadata.json")
    snapshot_path = args.parent / "snapshot.json"
    snapshot = bestof.load(snapshot_path)
    if (parent_meta["status"] != "completed" or parent_meta["config"]["learning_rate"] != 2e-5
            or parent_meta["provenance"]["snapshot_sha256"] != bestof.sha(snapshot_path)
            or len(snapshot["records"]) != 167):
        raise ValueError("Expected the completed 62577 run and its 167-record snapshot")
    scores = {}
    for pid in plan["problems"]:
        path = run / "scores" / f"{pid}.json"
        if not path.exists():
            raise ValueError(f"Training best-of-8 run is not fully scored: {pid}")
        scores[pid] = bestof.load(path)
    tokenizer = AutoTokenizer.from_pretrained(bestof.MODEL, revision=bestof.REVISION, use_fast=True,
                                              local_files_only=True)
    own, report = choose(run, plan, scores, tokenizer, args.token_cap, args.max_runtime_bound)
    human = snapshot["records"]
    records = human + own
    args.out.mkdir(parents=True, exist_ok=False)
    counts = {}
    for row in report.values():
        counts[row["status"]] = counts.get(row["status"], 0) + 1
    provenance = {
        "parent_snapshot_sha256": bestof.sha(snapshot_path), "bestof_plan_sha256": bestof.sha(run / "plan.json"),
        "bestof_run": str(run), "generation_adapter_sha256": prepared["adapter_sha256"],
        "selection": {"max_runtime_bound": args.max_runtime_bound, "token_cap": args.token_cap,
                      "rule": "verified win, passes human-agreement tests, largest count reduction"},
        "selection_counts": counts, "human_records": len(human), "self_records": len(own),
        "selected_training_ids": [row["problem_id"] for row in records],
    }
    bestof.save(args.out / "selection.json", {**provenance, "problems": report})
    bestof.save(args.out / "dataset.json", {**provenance, "records": records})
    provenance["dataset_sha256"] = bestof.sha(args.out / "dataset.json")
    print(f"Selected {len(own)} self-generated wins ({counts}); training on {len(records)} records", flush=True)
    if args.select_only:
        return
    if not own:
        raise ValueError("No qualifying self-generated wins")
    from sft_warmup import train
    train(SimpleNamespace(output=args.out / "training", model=bestof.MODEL, revision=bestof.REVISION,
                          epochs=args.epochs, sharded=os.environ.get("RS_SHARDED") == "1", assistant_logits_only=True,
                          ordered_first_epoch=False, learning_rate=args.learning_rate),
          records, provenance)


if __name__ == "__main__":
    main()
