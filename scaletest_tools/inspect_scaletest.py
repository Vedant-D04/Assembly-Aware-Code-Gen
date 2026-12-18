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

tops = [statistics.median(v) for v in ref_top.values()]
print(f"\nseed program executed instructions at scale 1.0: median {med(tops):,} min {min(tops, default=0):,} "
      f"max {max(tops, default=0):,}")
