import json
from pathlib import Path

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np

root = Path("data/qwen15b_originals_recheck")
out = Path("reports/qwen15b_final_analysis")
out.mkdir(parents=True, exist_ok=True)

s = json.loads((root / "summary.json").read_text())

assert s["expected"] == s["recorded"] == 300

methods = ["standard", "assembly_aware", "iterative"]
labels = ["Standard", "Assembly-aware", "Iterative"]
rows = [s["methods"][m] for m in methods]

assert all(r["certified_problems"] == 100 for r in rows)

x = np.arange(3)
colors = ["#64748b", "#2563eb", "#0d9488"]

plt.rcParams.update({
    "font.size": 11,
    "figure.dpi": 150,
    "axes.spines.top": False,
    "axes.spines.right": False
})

def save(name):
    plt.tight_layout()
    plt.savefig(out / f"{name}.png", dpi=300,
                bbox_inches="tight")
    plt.savefig(out / f"{name}.pdf",
                bbox_inches="tight")
    plt.close()
    print("Saved:", name)

# 1. Correctness before and after
plt.figure(figsize=(8, 5))
a = plt.bar(x - .18,
            [r["historical_passes"] for r in rows],
            .36, label="Single original example",
            color="#94a3b8")
b = plt.bar(x + .18,
            [r["passes"] for r in rows],
            .36, label="All original examples",
            color="#2563eb")
plt.bar_label(a, fmt="%d%%", padding=3)
plt.bar_label(b, fmt="%d%%", padding=3)
plt.xticks(x, labels)
plt.ylabel("Pass rate (%)")
plt.ylim(0, 35)
plt.title("Effect of Stricter Correctness Evaluation")
plt.legend()
save("correctness_comparison")

# 2. Failure breakdown
plt.figure(figsize=(8, 5))
bottom = np.zeros(3)

for status, label, color in [
    ("sample_pass", "Passed", "#0d9488"),
    ("original_example_fail", "Example failure", "#eab308"),
    ("compile_error", "Compilation error", "#dc2626")
]:
    values = [r["statuses"].get(status, 0) for r in rows]
    bars = plt.bar(x, values, bottom=bottom,
                   label=label, color=color)
    plt.bar_label(bars, label_type="center")
    bottom += values

plt.xticks(x, labels)
plt.ylabel("Number of problems")
plt.title("Correctness and Failure Breakdown")
plt.legend(loc="upper center",
           bbox_to_anchor=(.5, -.1), ncol=3)
save("failure_breakdown")

# 3. Assembly reduction and cleanup control
plt.figure(figsize=(8, 5))
comparisons = [
    s["comparisons"]["assembly_aware"],
    s["comparisons"]["iterative"]
]

raw = [c["raw_on_cleanup_cohort"]["mean_percent"]
       for c in comparisons]
clean = [c["cleanup"]["mean_percent"]
         for c in comparisons]

xx = np.arange(2)
a = plt.bar(xx - .18, raw, .36,
            label="Raw", color="#94a3b8")
b = plt.bar(xx + .18, clean, .36,
            label="After endl cleanup", color="#2563eb")
plt.bar_label(a, fmt="%.2f%%", padding=3)
plt.bar_label(b, fmt="%.2f%%", padding=3)
plt.axhline(0, color="black", linewidth=.8)
plt.xticks(xx, [
    f"Assembly-aware (n={comparisons[0]['cleanup']['count']})",
    f"Iterative (n={comparisons[1]['cleanup']['count']})"
])
plt.ylabel("Mean weighted instruction reduction (%)")
plt.title("Assembly Efficiency on Matched Passing Solutions")
plt.ylim(min(raw + clean + [0]) - 8,
         max(raw + clean + [0]) + 8)
plt.legend()
save("assembly_cleanup_comparison")

# 4. Total token consumption
plt.figure(figsize=(8, 5))
inputs = [r["tokens"]["input_tokens"] for r in rows]
generated = [r["tokens"]["generated_tokens"] for r in rows]

plt.bar(x, inputs, label="Input tokens", color="#94a3b8")
bars = plt.bar(x, generated, bottom=inputs,
               label="Generated tokens", color="#2563eb")
plt.bar_label(bars,
              labels=[f"{a+b:,}" for a,b in zip(inputs, generated)],
              padding=3)
plt.xticks(x, labels)
plt.ylabel("Total tokens")
plt.ylim(0, max(np.array(inputs)+generated)*1.18)
plt.title("Inference Token Consumption")
plt.legend()
save("token_consumption")

# 5. Cost per passing solution
plt.figure(figsize=(8, 5))
cost = [
    r["tokens"]["generated_tokens"] / r["passes"]
    for r in rows
]
bars = plt.bar(x, cost, color=colors)
plt.bar_label(bars, fmt="%.0f", padding=3)
plt.xticks(x, labels)
plt.ylabel("Generated tokens per passing solution")
plt.ylim(0, max(cost)*1.2)
plt.title("Generation Cost per Passing Solution")
save("tokens_per_pass")

# 6. Correctness versus inference cost
plt.figure(figsize=(8, 5))
for i, r in enumerate(rows):
    total = inputs[i] + generated[i]
    plt.scatter(total, r["passes"],
                s=110, color=colors[i], label=labels[i])

plt.xlabel("Total inference tokens")
plt.ylabel("All-original-example pass rate (%)")
plt.title("Correctness–Inference Cost Trade-off")
plt.ylim(0, 15)
plt.legend()
save("correctness_cost_tradeoff")

print("All final plots saved to:", out)
