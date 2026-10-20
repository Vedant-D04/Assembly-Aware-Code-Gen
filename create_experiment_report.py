"""Create reproducible figures and a static report from saved experiment results."""

import argparse
import hashlib
import html
import json
import statistics
from collections import Counter
from pathlib import Path

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt


GREEN, RED, GREY, BLUE = "#16836b", "#bd4655", "#747b83", "#2877b5"


def load(path):
    return json.loads(path.read_text())


def median(values):
    return statistics.median(values) if values else None


def reduction(reference, candidate):
    return 100 * (reference - candidate) / reference


def build(baseline, runtime_path, output):
    results = [load(p) for p in sorted((baseline / "problems").glob("*/result.json"))]
    assert results, "No baseline problem results found"
    assert len({r["problem_id"] for r in results}) == len(results)
    baseline_summary = load(baseline / "summary.json")
    assert len(results) == baseline_summary["all"]["attempted"]
    correct = [r for r in results if r["status"] == "correct"]
    gaps = [reduction(r["weighted_instruction_count"], r["human_best_weighted_count"])
            for r in correct]
    snapshot = load(runtime_path)
    problems = snapshot["problems"]
    assert len(problems) == snapshot["problems_completed"]
    assert len({p["problem_id"] for p in problems}) == len(problems)
    assert all(p["search_complete"] for p in problems)
    assert snapshot["test_scope"] == "original_native_input_only"
    assert set(p["problem_id"] for p in problems) <= set(r["problem_id"] for r in correct)
    rows = []
    for p in problems:
        h, q = p["fastest_human"], p["llm"]
        a = p.get("closest_lower_count_alternative")
        rows.append({
            "problem_id": p["problem_id"],
            "human_candidates": p["completed"],
            "direction": p.get("timing_confirmation", {}).get("observed_direction", "missing"),
            "human_time_ms": h["time_ms"], "qwen_time_ms": q["suite_median_wall_sum_ms"],
            "human_count": h["weighted_count"], "qwen_count": q["weighted_instruction_count"],
            "time_reduction_percent": reduction(q["suite_median_wall_sum_ms"], h["time_ms"]),
            "count_reduction_percent": reduction(q["weighted_instruction_count"], h["weighted_count"]),
            "alternative": a,
        })
    alternatives = [r["alternative"] for r in rows if r["alternative"] is not None]
    confirmed_both = [r for r in rows if r["direction"] == "human_faster" and r["count_reduction_percent"] > 0]
    either_both = [r for r in rows if (r["time_reduction_percent"] > 0 and r["count_reduction_percent"] > 0)
                   or (r["alternative"] and r["alternative"]["time_ms"] < r["qwen_time_ms"]
                       and r["alternative"]["weighted_count"] < r["qwen_count"])]
    stats = {
        "baseline_attempted": len(results), "baseline_statuses": dict(Counter(r["status"] for r in results)),
        "baseline_passed": len(correct), "baseline_pass_percent": 100 * len(correct) / len(results),
        "minimum_count_gap_median_percent": median(gaps),
        "minimum_count_gap_mean_percent": statistics.mean(gaps),
        "minimum_count_human_lower": sum(g > 0 for g in gaps),
        "runtime_completed": len(rows), "runtime_selected": len(snapshot["selected_problems"]),
        "runtime_remaining": len(snapshot["selected_problems"]) - len(rows),
        "human_candidates_evaluated": sum(r["human_candidates"] for r in rows),
        "timing_directions": dict(Counter(r["direction"] for r in rows)),
        "confirmed_faster_and_lower_count": len(confirmed_both),
        "confirmed_both_count_reduction_median_percent": median([r["count_reduction_percent"] for r in confirmed_both]),
        "fastest_count_reduction_median_percent": median([r["count_reduction_percent"] for r in rows]),
        "alternatives_available": len(alternatives),
        "alternative_time_penalty_median_percent": median([a["time_penalty_vs_fastest_percent"] for a in alternatives]),
        "alternative_count_reduction_vs_fastest_median_percent": median([a["weighted_reduction_vs_fastest_percent"] for a in alternatives]),
        "alternative_count_reduction_vs_qwen_median_percent": median([a["weighted_reduction_vs_llm_percent"] for a in alternatives]),
        "either_candidate_measured_both_better": len(either_both),
    }
    output.mkdir(parents=True, exist_ok=True)
    (output / "figures").mkdir(exist_ok=True)
    sources = {"runtime_summary": runtime_path, "baseline_summary": baseline / "summary.json",
               "baseline_metadata": baseline / "run_meta.json"}
    provenance = {}
    for name, source in sources.items():
        raw = source.read_bytes()
        (output / (name + ".json")).write_bytes(raw)
        provenance[name] = {"path": str(source.resolve()), "sha256": hashlib.sha256(raw).hexdigest()}
    provenance["baseline_result_hashes"] = {
        str(p.relative_to(baseline)): hashlib.sha256(p.read_bytes()).hexdigest()
        for p in sorted((baseline / "problems").glob("*/result.json"))}
    for name, value in [("metrics", stats), ("per_problem", rows), ("provenance", provenance)]:
        (output / (name + ".json")).write_text(json.dumps(value, indent=2) + "\n")

    plt.rcParams.update({"font.family": "DejaVu Sans", "font.size": 11,
                         "axes.spines.top": False, "axes.spines.right": False,
                         "axes.titleweight": "bold", "figure.facecolor": "white",
                         "savefig.facecolor": "white", "svg.fonttype": "none"})
    figures = []

    def save(fig, name, title, caption):
        fig.tight_layout(pad=1.8)
        for extension in ("png", "svg"):
            fig.savefig(output / "figures" / (name + "." + extension), dpi=180)
        plt.close(fig)
        figures.append((name, title, caption))

    fig, ax = plt.subplots(figsize=(9, 4.5))
    values = [stats["baseline_statuses"].get(k, 0) for k in ("correct", "incorrect", "compile_error")]
    bars = ax.barh(["Passed available tests", "Failed correctness tests", "Compilation failed"], values,
                   color=[GREEN, RED, GREY])
    ax.invert_yaxis()
    ax.set_xlim(0, max(values) * 1.32)
    ax.bar_label(bars, labels=[f"{n} ({100*n/len(results):.1f}%)" for n in values], padding=8)
    ax.set_xlabel("Problems (one generated solution each)")
    ax.set_title("Qwen2.5-Coder-14B-Instruct: baseline outcomes")
    save(fig, "01_correctness", "Baseline correctness", "All 746 attempted problems. Passing the available suite is not proof of correctness on every valid input.")

    fig, ax = plt.subplots(figsize=(9, 4.8))
    ordered = sorted(gaps)
    ax.step(ordered, [100 * (i+1)/len(ordered) for i in range(len(ordered))], where="post", color=GREEN, linewidth=2)
    ax.axvline(0, color=GREY, linestyle=":")
    ax.axvline(median(gaps), color=BLUE, linestyle="--", label=f"Median: {median(gaps):.2f}%")
    ax.set(xlabel="Weighted static instruction reduction to minimum-count human (%)",
           ylabel="Cumulative share of passing problems (%)", ylim=(0, 102),
           title=f"Minimum-count human headroom ({len(correct)} passing problems)")
    ax.legend(loc="upper left")
    save(fig, "02_minimum_count_headroom", "Minimum-count human comparison", f"Reduction = 100 x (Qwen count - human count) / Qwen count. The median {median(gaps):.2f}% is the middle per-problem reduction across {len(correct)} passing problems: roughly half have smaller reductions and half larger. Negative values mean Qwen has fewer instructions. Humans here are selected by count, not runtime.")

    fig, ax = plt.subplots(figsize=(9, 4.5))
    labels = ["Human reliably faster", "Timing unclear", "Qwen reliably faster"]
    counts = [stats["timing_directions"].get(k, 0) for k in ("human_faster", "unclear", "llm_faster")]
    bars = ax.barh(labels, counts, color=[GREEN, GREY, RED])
    ax.invert_yaxis()
    ax.set_xlim(0, max(counts + [1]) * 1.25)
    ax.bar_label(bars, padding=6)
    ax.set(xlabel="Completed problems", title=f"Paired timing confirmation ({len(rows)} problems)")
    save(fig, "03_timing_confirmation", "Timing confirmation", "Fastest screened human versus Qwen, using 25 paired measurements. Direction reflects within-run bootstrap uncertainty, not a search-adjusted significance claim.")

    fig, ax = plt.subplots(figsize=(9, 5.5))
    shapes = {"human_faster": (GREEN, "o"), "unclear": (GREY, "x"), "llm_faster": (RED, "^")}
    for direction, (color, marker) in shapes.items():
        group = [r for r in rows if r["direction"] == direction]
        ax.scatter([r["time_reduction_percent"] for r in group],
                   [r["count_reduction_percent"] for r in group], color=color, marker=marker,
                   alpha=.75, s=28, label=direction.replace("_", " "))
    ax.axhline(0, color=GREY, linewidth=.8)
    ax.axvline(0, color=GREY, linewidth=.8)
    ax.set(xlabel="Screening wall-time reduction versus Qwen (%)",
           ylabel="Weighted instruction reduction versus Qwen (%)",
           title="Fastest humans: runtime and static-count tradeoffs")
    ax.legend(fontsize=9)
    save(fig, "04_runtime_count_tradeoff", "Runtime and instruction count", "Upper right: human lower in both screening runtime and count. Coordinates use screening times; marker styles show separate paired timing confirmation. Each point is one problem.")

    fig, axes = plt.subplots(1, 2, figsize=(11, 4.8))
    for ax, field, title in [(axes[0], "weighted_reduction_vs_fastest_percent", "Count reduction versus fastest human"),
                            (axes[1], "weighted_reduction_vs_llm_percent", "Count reduction versus Qwen")]:
        ax.scatter([a["time_penalty_vs_fastest_percent"] for a in alternatives],
                   [a[field] for a in alternatives], s=25, color=BLUE, alpha=.65)
        ax.axhline(0, color=GREY, linewidth=.8)
        ax.set(xlabel="Slowdown versus fastest human (%)", ylabel="Weighted instruction reduction (%)", title=title)
        ax.grid(alpha=.15)
    fig.suptitle(f"Closest lower-count alternatives ({len(alternatives)} problems)", weight="bold")
    save(fig, "05_near_fastest_alternatives", "Near-fastest alternatives", "First lower-count record-breaker after the fastest human, not the maximum possible count reduction. No arbitrary closeness cutoff was applied. Alternatives have not received paired confirmation.")

    fig, ax = plt.subplots(figsize=(9, 5))
    ax.scatter([r["generated_tokens"] for r in correct], [r["weighted_instruction_count"] for r in correct],
               color=BLUE, alpha=.5, s=23)
    ax.set_yscale("log")
    ax.set(xlabel="Generated output tokens", ylabel="Weighted static instruction count (log scale)",
           title="Output length and compiled instruction cost")
    save(fig, "06_tokens_and_static_cost", "Output tokens and compiled cost", "Passing Qwen solutions only. Descriptive association, not evidence that token count determines instruction count, compilation time, or inference latency.")

    report = f"""# Assembly-Aware Code Generation: Experiment Snapshot

## Scope
Model: Qwen/Qwen2.5-Coder-14B-Instruct, 4-bit NF4 inference. One generated solution per problem.
Weights: default 1, multiply 3, divide 10; static heuristics, not measured CPU cycles.
This report uses the locally available runtime snapshot: **{len(rows)} of {stats['runtime_selected']} problems**.
Only the supplied snapshot is included; no unfinished server results are inferred.

## Model Selection and Planned Training
We selected Qwen2.5-Coder-14B-Instruct for this baseline study to obtain a substantial number of solutions that pass the available tests, providing enough cases to assess optimisation headroom against human solutions. The 14B model is an evaluation baseline, not the planned RL training model.
Earlier trials included the CodeNet-tuned Qwen7B adapter, official Qwen2.5-Coder-32B-Instruct and NVIDIA OpenCodeReasoning-Nemotron-14B, plus assembly-aware and correctness-only prompting. The 7B trials showed limited passing coverage; 14B was retained for the full study. The other trials were small or incomplete, so this is not a controlled claim that 14B outperforms every alternative. See [the model-selection record](../../MODEL_SELECTION.md) for all trials and evidence provenance.
We plan to train a **Qwen2.5-Coder-1.5B model** using GRPO-based reinforcement learning. The 14B results motivate the optimisation study but do not establish the 1.5B model's correctness or headroom; its own baseline before RL must be evaluated separately before measuring RL improvements.

## Baseline: All {len(results)} Problems
Median means the middle value after sorting the per-problem percentages, not a percentage calculated from pooled instruction totals.

- Passed available tests: **{len(correct)} ({stats['baseline_pass_percent']:.2f}%)**.
- Test failures: **{stats['baseline_statuses'].get('incorrect', 0)}**; compilation failures: **{stats['baseline_statuses'].get('compile_error', 0)}**.
- Minimum-count human lower than Qwen: **{stats['minimum_count_human_lower']} / {len(correct)}**.
- Median weighted count reduction to the minimum-count human: **{median(gaps):.2f}%**; mean: **{statistics.mean(gaps):.2f}%**.
  Across the {len(correct)} passing problems, the middle reduction corresponds to a minimum-count human using about {100-median(gaps):.2f} weighted instructions for every 100 used by Qwen.

## Runtime Search: {len(rows)} Completed Problems
- Human candidates evaluated: **{stats['human_candidates_evaluated']:,}**.
- Paired direction: **{stats['timing_directions']}**.
- Fastest human reliably faster and lower-count: **{len(confirmed_both)} / {len(rows)} ({100*len(confirmed_both)/len(rows):.2f}%)**.
- Within those {len(confirmed_both)} problems, median weighted count reduction versus Qwen: **{stats['confirmed_both_count_reduction_median_percent']:.2f}%**.
  Among these {len(confirmed_both)} confirmed faster-and-lower-count cases, the middle reduction corresponds to the fastest human using about {100-stats['confirmed_both_count_reduction_median_percent']:.2f} weighted instructions per 100 Qwen instructions.
- Fastest-human count reduction median across all {len(rows)} problems: **{stats['fastest_count_reduction_median_percent']:.2f}%** (different denominator).
  Across all {len(rows)} completed problems, including cases where humans do not win on both measures, the middle reduction corresponds to about {100-stats['fastest_count_reduction_median_percent']:.2f} human weighted instructions per 100 Qwen instructions.

## Near-Fastest Alternatives
- Alternatives available: **{len(alternatives)} problems**.
- Median slowdown versus fastest human: **{stats['alternative_time_penalty_median_percent']:.2f}%**.
  Across the {len(alternatives)} problems with an alternative, the middle slowdown corresponds to the alternative taking about {100+stats['alternative_time_penalty_median_percent']:.2f} ms for every 100 ms taken by the fastest human.
- Median count reduction versus fastest human: **{stats['alternative_count_reduction_vs_fastest_median_percent']:.2f}%**.
  Across those {len(alternatives)} problems, the middle reduction corresponds to the alternative using about {100-stats['alternative_count_reduction_vs_fastest_median_percent']:.2f} weighted instructions per 100 used by the fastest human.
- Median count reduction versus Qwen: **{stats['alternative_count_reduction_vs_qwen_median_percent']:.2f}%**.
  Across those same {len(alternatives)} problems, the middle reduction corresponds to the alternative using about {100-stats['alternative_count_reduction_vs_qwen_median_percent']:.2f} weighted instructions per 100 used by Qwen.
- Fastest human or its first lower-count alternative measured better on both axes: **{len(either_both)} / {len(rows)}**. This is a screening observation, not paired confirmation of alternatives.
- These are separate medians, not a single representative solution achieving all three values.

## Interpretation and Limitations
The snapshot provides evidence of weighted-static-instruction headroom relative to observed human solutions, often alongside lower measured runtime. It does not establish achievable RL gains.
Runtime results use only each problem's original native input. Small inputs can be dominated by process startup, harness overhead, I/O and scheduling; results do not establish speed across all valid inputs.
Humans are the fastest observed among eligible candidates, not a global optimum. Selecting among many noisy timings can favor measurement outliers. Paired checks address within-run uncertainty only.
The earlier correctness suites contain generated tests with known validity concerns on some problems. Treat pass rates as observed suite outcomes, not definitive model correctness or clean RL rewards.
No GRPO training or token-penalty experiment has been completed in this report. The 7B local pilot has only 10 cases and is not a controlled full-dataset model comparison; repair proposals are not evaluated improvements.
Static instruction count is not dynamic executed instructions, binary size, energy, or runtime. Compilation time has not been measured here.
This runtime snapshot is a partial processing-order subset, not a random estimate of all 313 passing problems.

## Reproduction
Run `python3 create_experiment_report.py --runtime-summary PATH --output OUTPUT_DIR` after installing matplotlib.
No model downloads or GPU are needed. Input snapshots and SHA-256 hashes are preserved alongside the figures.
"""
    for name, title, caption in figures:
        report += f"\n## {title}\n![{title}](figures/{name}.png)\n\n{caption}\n"
    (output / "SUMMARY.md").write_text(report)
    # A static gallery is usable offline and has no server or external dependencies.
    gallery = "\n".join(f'<section><h2>{html.escape(title)}</h2><img src="figures/{name}.png" alt="{html.escape(title)}"><p>{html.escape(caption)}</p></section>'
                        for name, title, caption in figures)
    page = f'''<!doctype html><html lang="en"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Assembly-aware generation: experiment snapshot</title><style>
body{{font:16px/1.6 system-ui,sans-serif;color:#20252a;background:#fff;margin:0}}main{{max-width:1100px;margin:auto;padding:32px 24px}}h1{{font-size:30px}}h2{{font-size:21px}}section{{border-top:1px solid #dce1e5;padding:24px 0}}img{{display:block;width:100%;height:auto}}p{{max-width:85ch}}a{{color:#17688f}}
</style><main><h1>Assembly-Aware Code Generation</h1><p>Experiment snapshot: {len(results)} baseline problems; {len(rows)} / {stats['runtime_selected']} runtime searches completed.</p>
<p><strong>{len(correct)} passed available tests. {len(confirmed_both)} completed problems have a reliably faster, lower-count fastest human.</strong></p>
<h2>Model selection and planned training</h2><p>Qwen2.5-Coder-14B-Instruct was selected to obtain enough test-passing solutions for optimisation-headroom testing. It is the evaluation baseline; planned GRPO training will use Qwen2.5-Coder-1.5B. The 1.5B model will need its own baseline evaluation; these 14B results are not measurements of the smaller model.</p>
<p>Earlier trials included the CodeNet-tuned Qwen7B adapter, official Qwen32B and NVIDIA OpenCodeReasoning-Nemotron-14B, with assembly-aware and correctness-only prompts explored during the earlier work. We retained 14B for the full study after limited passing coverage in the 7B trials; the small or incomplete alternatives do not establish a controlled model ranking. See <a href="../../MODEL_SELECTION.md">all model trials and selection rationale</a>.</p>
<h2>Understanding the median percentages</h2><p>Each median is the middle of the sorted per-problem percentages, not a reduction calculated from pooled totals. The examples below express ratios, not literal instruction counts or measured 100 ms runtimes.</p>
<ul>
<li><strong>{median(gaps):.2f}% minimum-count reduction ({len(correct)} problems):</strong> the middle reduction is equivalent to about {100-median(gaps):.2f} human weighted instructions for every 100 Qwen instructions.</li>
<li><strong>{stats['confirmed_both_count_reduction_median_percent']:.2f}% confirmed faster-and-lower-count reduction ({len(confirmed_both)} problems):</strong> the middle reduction is equivalent to about {100-stats['confirmed_both_count_reduction_median_percent']:.2f} fastest-human weighted instructions per 100 Qwen instructions.</li>
<li><strong>{stats['fastest_count_reduction_median_percent']:.2f}% fastest-human reduction (all {len(rows)} completed problems):</strong> the middle reduction is equivalent to about {100-stats['fastest_count_reduction_median_percent']:.2f} human weighted instructions per 100 Qwen instructions, including cases without wins on both measures.</li>
<li><strong>{stats['alternative_time_penalty_median_percent']:.2f}% alternative slowdown ({len(alternatives)} problems):</strong> the middle slowdown is equivalent to about {100+stats['alternative_time_penalty_median_percent']:.2f} ms per 100 ms for the fastest human.</li>
<li><strong>{stats['alternative_count_reduction_vs_fastest_median_percent']:.2f}% alternative count reduction versus fastest human ({len(alternatives)} problems):</strong> the middle reduction is equivalent to about {100-stats['alternative_count_reduction_vs_fastest_median_percent']:.2f} alternative weighted instructions per 100 fastest-human instructions.</li>
<li><strong>{stats['alternative_count_reduction_vs_qwen_median_percent']:.2f}% alternative count reduction versus Qwen ({len(alternatives)} problems):</strong> the middle reduction is equivalent to about {100-stats['alternative_count_reduction_vs_qwen_median_percent']:.2f} alternative weighted instructions per 100 Qwen instructions.</li>
</ul><p>These medians summarise separate measurements; they need not describe the same problem or solution.</p>
<p>Native-input runtime comparison only. Alternatives are screening results, not separately confirmed. Only completed problems in the supplied snapshot are included.</p>
<p><a href="SUMMARY.md">Detailed summary and limitations</a> | <a href="metrics.json">All metrics</a></p>{gallery}</main></html>'''
    (output / "report.html").write_text(page)
    print(json.dumps(stats, indent=2))
    print(f"Report: {(output / 'report.html').resolve()}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--baseline", type=Path, default=Path("data/qwen14b_baseline"))
    parser.add_argument("--runtime-summary", type=Path, required=True)
    parser.add_argument("--output", type=Path, default=Path("reports/experiment_snapshot"))
    args = parser.parse_args()
    build(args.baseline, args.runtime_summary, args.output)
