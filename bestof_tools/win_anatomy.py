"""Anatomy of the strong wins: where the saved instructions come from, and what changed in the source.

For each run and arm, take each problem's leanest strong win (same pick as portability_report.py) and its seed.
1. Assembly: compile both with x86 g++ -O3 (training flags) and split the instruction counts into classes
   (calls, branches, moves, stack, compare/test, lea, add/sub/logic, multiply, divide, SIMD, other). Reports the
   total saving per class, summed over wins, and the share of all saved instructions each class accounts for.
2. Source: regex features of seed vs model program (I/O style, containers, integer types, loops, divisions,
   lines). Reports, per feature, how many wins add it, remove it, and the mean change in its count.
Static only. Usage: python bestof_tools/win_anatomy.py RUN [RUN ...] [--arm best_of_8] [--out FILE]
"""
import argparse
import json
import os
import re
import statistics
import subprocess
import sys
import tempfile
from collections import Counter
from multiprocessing import Pool
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from portability_report import COMMON, LABEL, PREFIXES, X86_DIV, X86_MUL, best_wins, replace_endl  # noqa: E402

CLASSES = ["call", "branch", "move", "stack", "compare", "lea", "alu", "multiply", "divide", "simd", "other"]


def classify(m):
    if X86_MUL.fullmatch(m):
        return "multiply"
    if X86_DIV.fullmatch(m):
        return "divide"
    if m.startswith("call") or m.startswith("ret") or m in {"leave", "jmpq"}:
        return "call"
    if m.startswith("j"):
        return "branch"
    if m.startswith("push") or m.startswith("pop"):
        return "stack"
    if m.startswith(("cmp", "test", "set", "cmov")):
        return "compare"
    if m.startswith("lea"):
        return "lea"
    if m.startswith(("mov", "cvt", "cqto", "cltq", "cltd", "cqo", "cdq", "xchg")):
        return "move"
    if m.startswith(("v", "p", "punpck")) or m.endswith(("ps", "pd", "ss", "sd")):
        return "simd"
    if m.startswith(("add", "sub", "inc", "dec", "neg", "and", "or", "xor", "not", "sh", "sa", "ro", "sbb", "adc",
                     "bt", "bs", "tzcnt", "lzcnt", "popcnt")):
        return "alu"
    return "other"


def asm_classes(job):
    source, model = job
    with tempfile.TemporaryDirectory(prefix="anat-") as tmp:
        if model:
            cleaned, edits = replace_endl(Path(source).read_text())
            if edits:
                source = str(Path(tmp) / "solution.cpp")
                Path(source).write_text(cleaned)
        out = Path(tmp) / "a.s"
        run = subprocess.run(["g++", *COMMON, "-O3", "-S", source, "-o", str(out)], capture_output=True, timeout=120)
        if run.returncode:
            return job, None
        counts = Counter()
        for line in out.read_text(errors="replace").splitlines():
            line = line.split("#", 1)[0]
            while (match := LABEL.match(line)):
                line = line[match.end():]
            line = line.strip()
            if not line or line.startswith("."):
                continue
            parts = line.lower().split()
            while parts and parts[0] in PREFIXES:
                parts.pop(0)
            if parts:
                counts[classify(parts[0])] += 1
        return job, dict(counts)


def strip_comments(text):
    text = re.sub(r"/\*.*?\*/", " ", text, flags=re.S)
    text = re.sub(r"//[^\n]*", " ", text)
    return re.sub(r'"(?:\\.|[^"\\])*"', '""', text)


FEATURES = {
    "fast_io (scanf/printf/getchar/fread)": r"\b(?:scanf|printf|getchar(?:_unlocked)?|putchar(?:_unlocked)?|fread|fwrite|puts)\s*\(",
    "iostream (cin/cout)": r"\b(?:cin|cout)\b",
    "sync_with_stdio / cin.tie": r"sync_with_stdio|\.tie\s*\(",
    "endl": r"\bendl\b",
    "vector": r"\bvector\s*<",
    "string": r"\bstring\b",
    "map / unordered_map": r"\b(?:unordered_)?map\s*<",
    "set / unordered_set": r"\b(?:unordered_|multi)?set\s*<",
    "queue / deque / stack / priority_queue": r"\b(?:queue|deque|stack|priority_queue)\s*<",
    "sort / stable_sort": r"\b(?:sort|stable_sort)\s*\(",
    "long long": r"\blong\s+long\b",
    "double / float": r"\b(?:double|float)\b",
    "loops (for/while)": r"\b(?:for|while)\s*\(",
    "division or modulo operator": r"[^/*]\s*[/%]\s*[^/*=]",
    "pow / sqrt / math calls": r"\b(?:pow|sqrt|log|exp|ceil|floor)\s*\(",
    "user functions": r"^\s*[\w:<>,\s\*&]+\s+\**\w+\s*\([^;{]*\)\s*\{",
    "static / global arrays": r"^\s*(?:static\s+)?(?:int|long long|long|char|bool|double)\s+\w+\s*\[",
}


def features(path, model):
    text = Path(path).read_text(errors="replace")
    if model:
        text = replace_endl(text)[0]
    text = strip_comments(text)
    row = {name: len(re.findall(rx, text, flags=re.M)) for name, rx in FEATURES.items()}
    row["lines of code"] = sum(1 for line in text.splitlines() if line.strip())
    return row


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("runs", type=Path, nargs="+")
    parser.add_argument("--arm", default="best_of_8", choices=["greedy", "best_of_8"])
    parser.add_argument("--out", type=Path)
    args = parser.parse_args()
    picks = {run.name: {pid: v for (arm, pid), v in best_wins(run).items() if arm == args.arm} for run in args.runs}
    jobs = sorted({(v[0], True) for p in picks.values() for v in p.values()}
                  | {(v[1], False) for p in picks.values() for v in p.values()})
    with Pool(max(1, len(os.sched_getaffinity(0)))) as pool:
        asm = dict(pool.imap_unordered(asm_classes, jobs, chunksize=4))
    report = {"arm": args.arm, "runs": {}}
    for run, chosen in picks.items():
        saved, seeds_total, used = Counter(), Counter(), 0
        feat = {name: {"added": 0, "removed": 0, "deltas": []} for name in [*FEATURES, "lines of code"]}
        for model, seed, _, _ in chosen.values():
            a, b = asm.get((model, True)), asm.get((seed, False))
            if a is None or b is None:
                continue
            used += 1
            for c in CLASSES:
                saved[c] += b.get(c, 0) - a.get(c, 0)
                seeds_total[c] += b.get(c, 0)
            fm, fs = features(model, True), features(seed, False)
            for name, cell in feat.items():
                cell["deltas"].append(fm[name] - fs[name])
                cell["added"] += fs[name] == 0 and fm[name] > 0
                cell["removed"] += fs[name] > 0 and fm[name] == 0
        total_saved = sum(saved.values())
        report["runs"][run] = {
            "wins_analysed": used,
            "instructions_saved_total": total_saved,
            "saved_by_class": {c: saved[c] for c in CLASSES},
            "share_of_saving_percent": {c: round(100 * saved[c] / total_saved, 1) if total_saved else None
                                        for c in CLASSES},
            "class_cut_percent_of_seed": {c: round(100 * saved[c] / seeds_total[c], 1) if seeds_total[c] else None
                                          for c in CLASSES},
            "source_features": {name: {"wins_adding": cell["added"], "wins_removing": cell["removed"],
                                       "mean_change": round(statistics.mean(cell["deltas"]), 2) if cell["deltas"]
                                       else None,
                                       "median_change": statistics.median(cell["deltas"]) if cell["deltas"] else None}
                                for name, cell in feat.items()},
        }
    text = json.dumps(report, indent=1)
    if args.out:
        args.out.write_text(text + "\n")
    runs = list(report["runs"])
    print(f"Arm: {args.arm}. Wins analysed: " + ", ".join(f"{r} {report['runs'][r]['wins_analysed']}" for r in runs))
    print("\nShare of saved instructions by class (%), and cut of that class vs seed (%):")
    print(f"{'class':10s} " + " ".join(f"{r[:22]:>24s}" for r in runs))
    for c in CLASSES:
        print(f"{c:10s} " + " ".join(f"{str(report['runs'][r]['share_of_saving_percent'][c]) + ' / ' + str(report['runs'][r]['class_cut_percent_of_seed'][c]):>24s}" for r in runs))
    print("\nSource changes (wins adding / removing / mean change in count):")
    print(f"{'feature':40s} " + " ".join(f"{r[:22]:>24s}" for r in runs))
    for name in [*FEATURES, "lines of code"]:
        cells = []
        for r in runs:
            f = report["runs"][r]["source_features"][name]
            cells.append(f"{f['wins_adding']}/{f['wins_removing']}/{f['mean_change']:+}")
        print(f"{name[:40]:40s} " + " ".join(f"{c:>24s}" for c in cells))


if __name__ == "__main__":
    main()
