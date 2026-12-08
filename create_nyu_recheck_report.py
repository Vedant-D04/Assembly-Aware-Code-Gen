#!/usr/bin/env python3
"""Build a plain-language HTML/Markdown report from the NYU 14B recheck.

Python standard library only. No GPU, model, dataset or plotting install needed.
"""

import argparse
import csv
import hashlib
import html
import json
import math
import statistics
from pathlib import Path


def esc(value):
    return html.escape(str(value), quote=True)


def median(values):
    return statistics.median(values) if values else None


def percent(value):
    return "Not available" if value is None else f"{value:.2f}%"


def prepare(data):
    rows = data["problems"]
    seen = set()
    passed = []
    for row in rows:
        pid = row["problem_id"]
        if pid in seen:
            raise ValueError(f"Duplicate problem: {pid}")
        seen.add(pid)
        if row["status"] != "both_passed_sample":
            continue
        values = [row[k] for k in ("human_time_ms", "qwen_time_ms", "human_weighted_count", "qwen_weighted_count")]
        if any(isinstance(v, bool) or not isinstance(v, (int, float)) or not math.isfinite(v) or v <= 0 for v in values):
            raise ValueError(f"Invalid timing/count for {pid}")
        h, q, hc, qc = values
        passed.append({"problem_id": pid, "human_submission_id": row.get("human_submission_id", "Not recorded"),
                       "human_time_ms": h, "qwen_time_ms": q,
                       "human_weighted_count": hc, "qwen_weighted_count": qc,
                       "time_reduction_percent": 100 * (q - h) / q,
                       "instruction_reduction_percent": 100 * (qc - hc) / qc,
                       "human_faster": h < q, "human_fewer_instructions": hc < qc})
    selected = data["selected"]
    if selected < len(rows):
        raise ValueError("Selected count is smaller than attempted count")
    metrics = {"selected": selected, "attempted": len(rows), "remaining": selected - len(rows),
               "both_passed_sample": len(passed), "other_attempts": len(rows) - len(passed),
               "human_measured_faster": sum(r["human_faster"] for r in passed),
               "human_fewer_instructions": sum(r["human_fewer_instructions"] for r in passed),
               "human_better_both": sum(r["human_faster"] and r["human_fewer_instructions"] for r in passed),
               "median_time_reduction_percent": median([r["time_reduction_percent"] for r in passed]),
               "median_instruction_reduction_percent": median([r["instruction_reduction_percent"] for r in passed]),
               "reference_scope": data.get("reference_scope", "Not recorded"),
               "timing_scope": data.get("timing_scope", "Not recorded")}
    return passed, metrics


def bar_chart(title, entries, caption):
    """Horizontal bars: category labels and explicit problem counts; no cumulative axes."""
    width, left, right, row_height = 920, 290, 100, 48
    height = 100 + len(entries) * row_height
    maximum = max([n for _, n, _ in entries] + [1])
    parts = [f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {width} {height}" role="img" aria-label="{esc(title)}">',
             '<rect width="100%" height="100%" fill="white"/>',
             f'<text x="20" y="30" font-size="20" font-weight="bold">{esc(title)}</text>']
    for i, (label, count, color) in enumerate(entries):
        y = 55 + i * row_height
        length = count / maximum * (width - left - right)
        parts.extend([f'<text x="{left - 15}" y="{y + 21}" text-anchor="end" font-size="15">{esc(label)}</text>',
                      f'<rect x="{left}" y="{y}" width="{length:.2f}" height="30" rx="4" fill="{color}"/>',
                      f'<text x="{left + length + 10:.2f}" y="{y + 21}" font-size="15">{count}</text>'])
    parts.append(f'<text x="{left}" y="{height - 12}" font-size="14">Bar length = number of problems (each problem counted once)</text></svg>')
    return "\n".join(parts), caption


def distribution(values):
    bins = [0] * 6
    for v in values:
        position = 0 if v < 0 else 1 if v == 0 else 2 if v < 25 else 3 if v < 50 else 4 if v < 75 else 5
        bins[position] += 1
    labels = ["Human uses more / takes longer", "Exactly equal", "Above 0%, below 25% less", "25% to below 50% less", "50% to below 75% less", "75% to 100% less"]
    return [(label, n, "#ba4d53" if i == 0 else "#718096" if i == 1 else "#177c69") for i, (label, n) in enumerate(zip(labels, bins))]


def build(source, output):
    raw = source.read_bytes()
    data = json.loads(raw)
    rows, m = prepare(data)
    if not rows:
        raise ValueError("No passing comparisons to report")
    output.mkdir(parents=True, exist_ok=False)
    figures = output / "figures"
    figures.mkdir()
    n = len(rows)
    def share(k):
        return f"{m[k]}/{n} ({100 * m[k] / n:.1f}%)"
    summaries = [
        ("Human measured faster", share("human_measured_faster")),
        ("Human used fewer weighted instructions", share("human_fewer_instructions")),
        ("Human had both advantages", share("human_better_both")),
        ("Median weighted instruction reduction", percent(m["median_instruction_reduction_percent"])),
        ("Median measured runtime reduction", percent(m["median_time_reduction_percent"]))]
    count_gaps = [r["instruction_reduction_percent"] for r in rows]
    time_gaps = [r["time_reduction_percent"] for r in rows]
    outcome_entries = [
        ("Human faster + fewer instructions", m["human_better_both"], "#177c69"),
        ("Human faster only", sum(r["human_faster"] and not r["human_fewer_instructions"] for r in rows), "#2877b5"),
        ("Human fewer instructions only", sum(not r["human_faster"] and r["human_fewer_instructions"] for r in rows), "#9467bd"),
        ("Neither strict advantage", sum(not r["human_faster"] and not r["human_fewer_instructions"] for r in rows), "#718096")]
    charts = [
        ("01_outcomes", *bar_chart("Which advantages did the human reference have?", outcome_entries,
                                  "Each passing pair belongs to one category. 'Only' includes equality on the other measure. Neither does not necessarily mean Qwen won both.")),
        ("02_instruction_reductions", *bar_chart("How much lower was the human weighted count?", distribution(count_gaps),
                                               "Compare human and Qwen on each problem. Positive reductions mean fewer weighted instructions for the human. The first bar means Qwen used fewer.")),
        ("03_time_reductions", *bar_chart("How much less time did the human take?", distribution(time_gaps),
                                        "Compare median execution times on the same original input. Positive reductions mean less measured time for the human. Small differences can be timing noise."))]
    for name, svg, _ in charts:
        (figures / (name + ".svg")).write_text(svg)
    interpretation = (
        f"On {share('human_better_both')} of the passing comparisons, the human reference had both lower measured runtime "
        "and lower weighted instruction count than the saved Qwen14B solution. This demonstrates observed headroom on these inputs; "
        "it does not yet show that a trained 1.5B model can achieve the same improvement.")
    medians = (
        f"The median instruction reduction was {percent(m['median_instruction_reduction_percent'])}. "
        "This describes the middle problem after sorting all passing comparisons by instruction reduction, including cases where the human used more. "
        f"The median runtime reduction was {percent(m['median_time_reduction_percent'])}: the middle result after sorting by measured time reduction. "
        "The two medians are calculated separately and may describe different problems. These are per-problem reductions relative to Qwen, not reductions in the combined totals.")
    limitations = [
        f"This report covers {m['attempted']} of {m['selected']} selected pairs; {m['remaining']} remain. Both passed the original sample in {n} pairs. Other attempted outcomes: {m['other_attempts']}.",
        "The cohort consists of saved, historically passing Qwen14B solutions, not all 746 attempted model solutions. It cannot establish an overall model correctness rate.",
        "Use the recorded reference scope below: Jackal-selected fastest references were recompiled and timed on NYU; they were not selected by a new fastest-human search on NYU.",
        "Exactly one original sample per problem was used. Extra generated tests were excluded. Passing that sample does not prove correctness for all valid inputs.",
        "Both programs were compiled afresh with the same flags and weights. Weighted static instruction count uses default=1, multiply=3, divide=10; these weights are heuristic costs, not CPU cycles or counts of instructions actually executed.",
        "Runtime is end-to-end wall time on the original input, including process startup and benchmark overhead. Small inputs can make these costs prominent. Faster means a lower measured median; no statistical speedup confirmation was performed by this runner.",
        "Do not compare these runtime numbers directly with Jackal times. The 14B model is the stronger reference for the headroom study; the intended model for training is Qwen2.5-Coder-1.5B-Instruct. No RL improvement is claimed here."]
    provenance = {"source": str(source.resolve()), "source_sha256": hashlib.sha256(raw).hexdigest(),
                  "report_script_sha256": hashlib.sha256(Path(__file__).read_bytes()).hexdigest(),
                  "reference_scope": m["reference_scope"], "timing_scope": m["timing_scope"]}
    (output / "source_summary.json").write_bytes(raw)
    (output / "metrics.json").write_text(json.dumps(m, indent=2) + "\n")
    (output / "provenance.json").write_text(json.dumps(provenance, indent=2) + "\n")
    with (output / "comparison.csv").open("w", newline="") as handle:
        writer = csv.DictWriter(handle, fieldnames=list(rows[0]))
        writer.writeheader()
        writer.writerows(rows)
    md = ["# NYU: saved Qwen14B versus human references", "", interpretation, "", "| Result | Value |", "|---|---:|"]
    md += [f"| {label} | {value} |" for label, value in summaries]
    md += ["", "## What the medians mean", "", medians, "", "## How to read the charts", "",
           "Every bar shows a number of problems. These are not cumulative charts. Longer bars mean more problems in that category.", ""]
    for name, _, caption in charts:
        md += [f"![{name}](figures/{name}.svg)", "", caption, ""]
    md += ["## Scope and limits", ""] + ["- " + line for line in limitations]
    md += ["", f"Recorded reference scope: `{m['reference_scope']}`.", "", f"Source SHA256: `{provenance['source_sha256']}`."]
    (output / "SUMMARY.md").write_text("\n".join(md) + "\n")
    header = ["Problem", "Human submission", "Human time (ms)", "Qwen time (ms)", "Human weighted count", "Qwen weighted count", "Human time reduction (%)", "Human count reduction (%)"]
    table = "".join("<tr>" + "".join(f"<td>{esc(v)}</td>" for v in [r["problem_id"], r["human_submission_id"],
                     f"{r['human_time_ms']:.4f}", f"{r['qwen_time_ms']:.4f}", f"{r['human_weighted_count']:g}", f"{r['qwen_weighted_count']:g}",
                     f"{r['time_reduction_percent']:.2f}", f"{r['instruction_reduction_percent']:.2f}"]) + "</tr>" for r in rows)
    body = f"<h1>Qwen14B versus human references on NYU</h1><p>{esc(interpretation)}</p>"
    body += '<table><thead><tr><th>Result</th><th>Value</th></tr></thead><tbody>' + "".join(f"<tr><td>{esc(k)}</td><td><strong>{esc(v)}</strong></td></tr>" for k, v in summaries) + "</tbody></table>"
    body += f"<h2>What the median results tell us</h2><p>{esc(medians)}</p>"
    body += "<h2>Simple charts</h2><p>Bar length shows how many problems are in a category. Each problem is counted once per chart.</p>"
    for _, svg, caption in charts:
        body += f"<figure>{svg}<figcaption>{esc(caption)}</figcaption></figure>"
    body += "<h2>What this experiment can and cannot show</h2><ul>" + "".join(f"<li>{esc(line)}</li>" for line in limitations) + "</ul>"
    body += f"<p>Recorded human reference: <code>{esc(m['reference_scope'])}</code></p>"
    body += '<h2>Results for each problem</h2><p>Positive reduction = human better on that measure. Negative reduction = Qwen better. Zero = equal.</p><div class="scroll"><table><thead><tr>' + "".join(f"<th>{esc(v)}</th>" for v in header) + "</tr></thead><tbody>" + table + "</tbody></table></div>"
    body += f"<h2>Reproducibility</h2><p>Source summary SHA256: <code>{provenance['source_sha256']}</code>. The source snapshot, CSV, metrics and provenance are saved beside this report.</p>"
    css = "body{font:17px/1.6 system-ui,sans-serif;color:#203044;max-width:1080px;margin:40px auto;padding:0 22px}h1,h2{line-height:1.25}h2{margin-top:42px}table{border-collapse:collapse;width:100%;font-size:15px}th,td{padding:10px;text-align:left;border-bottom:1px solid #dce3e9}th{background:#edf3f7}figure{margin:30px 0;border:1px solid #dce3e9;padding:16px;border-radius:12px}svg{width:100%;font-family:system-ui,sans-serif}figcaption{color:#4b5d6d;font-size:15px}.scroll{overflow:auto}li{margin:12px 0}code{overflow-wrap:anywhere;font-size:13px}"
    (output / "report.html").write_text('<!doctype html><html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>NYU Qwen14B comparison</title><style>' + css + "</style></head><body>" + body + "</body></html>\n")
    return m


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--input", type=Path, required=True, help="NYU reproduction summary.json")
    parser.add_argument("--output", type=Path, default=Path("reports/nyu_14b_recheck"), help="New directory; refuses overwrite")
    args = parser.parse_args()
    try:
        m = build(args.input, args.output)
    except (OSError, ValueError, KeyError, TypeError) as exc:
        parser.exit(1, f"ERROR: {exc}\n")
    print(f"Reported {m['both_passed_sample']} passing comparisons; remaining: {m['remaining']}")
    print(f"HTML: {(args.output / 'report.html').resolve()}")
    print(f"Markdown: {(args.output / 'SUMMARY.md').resolve()}")
    print("Also saved 3 SVG charts, comparison.csv, metrics.json, provenance.json and source_summary.json")


if __name__ == "__main__":
    main()
