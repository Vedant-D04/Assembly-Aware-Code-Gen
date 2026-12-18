"""Quick look at a finished scale test: are the inputs large, and how do dynamic costs compare with static wins.

    python3 scaletest_tools/inspect_scaletest.py /scratch/$USER/assembly-aware/scaletest/v1
"""
import json
import statistics
import sys
from collections import Counter
from pathlib import Path

out = Path(sys.argv[1])
med = lambda xs: round(statistics.median(xs), 3) if xs else None  # noqa: E731

sizes = [p.stat().st_size for p in (out / "tests").glob("*/large-s1-*.in")]
print(f"scale-1.0 inputs: {len(sizes)} files, median {med(sizes)} bytes, max {max(sizes, default=0)} bytes")

ref_top = {}
for run in sorted((out / "rescore").iterdir()):
    if not run.is_dir():
        continue
    buckets, statics, rows_seen, examples = Counter(), [], 0, []
    per_problem = {"greedy": {}, "best_of_8": {}, "refine": {}}  # pid -> best (lowest) executed-instruction ratio among strong wins
    for f in sorted(run.glob("p*.json")):
        r = json.loads(f.read_text())
        for row in r.get("reference", []):
            if row["scale"] == 1.0 and row.get("instructions"):
                ref_top.setdefault(r["problem_id"], []).append(row["instructions"])
        for c in r.get("candidates", []):
            ratio = (c.get("instruction_ratio") or {}).get("1.0")
            if ratio is None:
                continue
            rows_seen += 1
            arm = c["arm"] if c["arm"] in ("greedy", "refine") else "best_of_8"
            best = per_problem[arm].get(r["problem_id"])
            per_problem[arm][r["problem_id"]] = ratio if best is None else min(best, ratio)
            edges = [(0.5, "<0.5"), (0.9, "0.5-0.9"), (0.98, "0.9-0.98"), (1.02, "0.98-1.02 (same)"), (1.1, "1.02-1.1")]
            buckets[next((name for edge, name in edges if ratio < edge), ">1.1")] += 1
            statics.append(c.get("static_reduction_percent") or 0)
            if 0.98 <= ratio < 1.02 and len(examples) < 4:
                examples.append((r["problem_id"], c["arm"], c.get("draw"), round(c.get("static_reduction_percent") or 0, 1),
                                 round(ratio, 4)))
    order = ["<0.5", "0.5-0.9", "0.9-0.98", "0.98-1.02 (same)", "1.02-1.1", ">1.1"]
    print(f"\n{run.name}: {rows_seen} candidates, median static cut {med(statics)}%")
    print("  executed-instruction ratio vs seed at scale 1.0: " + ", ".join(f"{k}: {buckets[k]}" for k in order))
    print("  examples of 'same':", examples)
    for arm, best in per_problem.items():
        if not best:
            continue
        real = [v for v in best.values() if v < 0.98]
        print(f"  {arm} per problem: {len(best)} problems with a strong static win; real (>=2% fewer executed): "
              f"{len(real)}; >=10%: {sum(v < 0.9 for v in real)}; >=50%: {sum(v < 0.5 for v in real)}; "
              f"median cut among real: {med([round(100 * (1 - v), 1) for v in real])}%")

tops = [statistics.median(v) for v in ref_top.values()]
print(f"\nseed program executed instructions at scale 1.0: median {med(tops):,} min {min(tops, default=0):,} "
      f"max {max(tops, default=0):,}")
