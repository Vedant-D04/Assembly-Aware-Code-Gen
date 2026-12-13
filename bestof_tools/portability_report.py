"""Do the model's wins hold under other compilers, optimisation levels and architectures?

For each run and arm (greedy, best of 8), take each problem's best strong win (lowest weighted count among
verified_improvement candidates that pass the strong tests), and recompile it and the problem's seed under several
setups. A win is retained in a setup when the model program's weighted count is still below the seed's.
Nothing is executed: this is static assembly only, like the training reward. Setups whose compiler is missing are
skipped and reported. The first setup reproduces the training reward (x86 GCC -O3) as a sanity check.

Usage: python bestof_tools/portability_report.py RUN [RUN ...] [--setups gcc-O3,clang-O3,...] [--out FILE]
"""
import argparse
import json
import os
import re
import shutil
import statistics
import subprocess
import sys
import tempfile
from collections import Counter
from multiprocessing import Pool
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(1, str(Path(__file__).resolve().parent / "vendor"))
import bestof  # noqa: E402
from ablate_sampled_endl import replace_endl  # noqa: E402

COMMON = ["-std=c++17", "-fno-asynchronous-unwind-tables", "-w"]
SETUPS = {
    "gcc-O3": ("g++", ["-O3"], "x86"),
    "gcc-O2": ("g++", ["-O2"], "x86"),
    "gcc-Os": ("g++", ["-Os"], "x86"),
    "clang-O3": ("clang++", ["-O3"], "x86"),
    "clang-O2": ("clang++", ["-O2"], "x86"),
    "arm64-gcc-O3": ("aarch64-linux-gnu-g++", ["-O3"], "arm64"),
    "arm64-clang-O3": ("clang++", ["-O3", "--target=aarch64-linux-gnu"], "arm64"),
}
WEIGHTS = {"default": 1, "multiply": 3, "divide": 10}
LABEL = re.compile(r"^\s*(?:[A-Za-z_.$][\w.$@]*|\d+):\s*")
X86_MUL = re.compile(r"^(?:i?mul[bwlq]?|v?mul(?:ss|sd|ps|pd)|v?pmul\w*|f(?:i)?mul\w*)$")
X86_DIV = re.compile(r"^(?:i?div[bwlq]?|v?div(?:ss|sd|ps|pd)|f(?:i)?div\w*)$")
ARM_MUL = re.compile(r"^(?:mul|madd|msub|mneg|[su]mull|[su]mulh|[su]maddl|[su]msubl|[su]mnegl|fmul|fnmul|fmadd|fmsub"
                     r"|fnmadd|fnmsub|fmla|fmls)(?:\.\w+)?$")
ARM_DIV = re.compile(r"^(?:[su]div|fdiv)(?:\.\w+)?$")
PREFIXES = {"lock", "rep", "repe", "repz", "repne", "repnz", "notrack"}


def score(text, arch):
    """Instruction count and weighted count, same rules as the training reward, with ARM opcode classes."""
    counts = Counter()
    for line in text.splitlines():
        line = line.split("//", 1)[0] if arch == "arm64" else line.split("#", 1)[0]
        while True:
            match = LABEL.match(line)
            if not match:
                break
            line = line[match.end():]
        line = line.strip()
        if not line or line.startswith("."):
            continue
        parts = line.lower().split()
        while parts and parts[0] in PREFIXES:
            parts.pop(0)
        if parts:
            counts[parts[0]] += 1
    mul, div = (ARM_MUL, ARM_DIV) if arch == "arm64" else (X86_MUL, X86_DIV)
    weighted = sum(n * (WEIGHTS["multiply"] if mul.fullmatch(m) else WEIGHTS["divide"] if div.fullmatch(m)
                        else WEIGHTS["default"]) for m, n in counts.items())
    return sum(counts.values()), weighted


def compile_one(job):
    """job = (setup name, source path, is model program). Returns (job, (count, weighted) or None).
    Model programs get the same endl -> '\\n' cleanup the reward scored; seeds are compiled as saved."""
    name, source, model = job
    compiler, flags, arch = SETUPS[name]
    with tempfile.TemporaryDirectory(prefix="port-") as tmp:
        out = Path(tmp) / "a.s"
        if model:
            cleaned, edits = replace_endl(Path(source).read_text())
            if edits:
                source = str(Path(tmp) / "solution.cpp")
                Path(source).write_text(cleaned)
        try:
            run = subprocess.run([compiler, *COMMON, *flags, "-S", source, "-o", str(out)],
                                 capture_output=True, text=True, timeout=120)
        except subprocess.TimeoutExpired:
            return job, None
        if run.returncode or not out.exists():
            return job, None
        return job, score(out.read_text(errors="replace"), arch)


def available(names):
    keep, missing = [], []
    for name in names:
        compiler, flags, _ = SETUPS[name]
        ok = shutil.which(compiler) is not None
        if ok and "--target=aarch64-linux-gnu" in flags:
            # clang can target ARM only if an aarch64 C++ standard library is installed.
            probe = subprocess.run([compiler, *COMMON, *flags, "-S", "-x", "c++", "-", "-o", os.devnull],
                                   input="#include <bits/stdc++.h>\nint main(){}\n", capture_output=True, text=True)
            ok = probe.returncode == 0
        (keep if ok else missing).append(name)
    return keep, missing


def best_wins(run):
    """{(arm, pid): (model source, seed source, recorded weighted count, seed count)} for every strong win."""
    plan = bestof.load(run / "plan.json")
    picks = {}
    for pid in sorted(plan["problems"]):
        path = run / "scores" / f"{pid}.json"
        if not path.exists():
            continue
        record = bestof.load(path)
        seed = run / "seeds" / f"{pid}.cpp"
        for arm, rows in (("greedy", record["candidates"][:1]), ("best_of_8", record["candidates"][1:9])):
            wins = [r for r in rows if bestof.is_win(r) and bestof.passes_strong(r)]
            if not wins:
                continue
            win = min(wins, key=lambda r: r["weighted_count"])
            folder = (run / "greedy" / pid) if win.get("arm") == "greedy" else \
                (run / "samples" / pid / f"sample-{win['draw']}")
            source = folder / "solution.cpp"
            if source.exists() and seed.exists():
                picks[(arm, pid)] = (str(source), str(seed), win["weighted_count"], record["seed_count"])
    return picks


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("runs", type=Path, nargs="+")
    parser.add_argument("--setups", default=",".join(SETUPS))
    parser.add_argument("--out", type=Path)
    args = parser.parse_args()
    setups, missing = available([s.strip() for s in args.setups.split(",") if s.strip()])
    print(f"Setups: {setups}; skipped (compiler or ARM headers missing): {missing}", flush=True)
    picks = {run.name: best_wins(run) for run in args.runs}
    sources = sorted({(v[0], True) for run in picks.values() for v in run.values()}
                     | {(v[1], False) for run in picks.values() for v in run.values()})
    jobs = [(s, src, model) for s in setups for src, model in sources]
    workers = max(1, len(os.sched_getaffinity(0)))
    print(f"Compiling {len(sources)} programs x {len(setups)} setups = {len(jobs)} on {workers} cores", flush=True)
    with Pool(workers) as pool:
        result = dict(pool.imap_unordered(compile_one, jobs, chunksize=4))
    result = {(s, src): v for (s, src, _), v in result.items()}
    report = {"setups": setups, "skipped_setups": missing, "runs": {}}
    if "gcc-O3" in setups:
        # Sanity check: x86 GCC -O3 here must reproduce the counts the reward recorded.
        off = [(run, pid) for run, chosen in picks.items() for (_, pid), (m, b, wc, sc) in chosen.items()
               if result.get(("gcc-O3", m)) is None or result[("gcc-O3", m)][1] != wc
               or result.get(("gcc-O3", b)) is None or result[("gcc-O3", b)][1] != sc]
        report["gcc_O3_count_mismatches"] = len(off)
        print(f"Sanity check: {len(off)} wins where gcc-O3 here differs from the recorded counts", flush=True)
    for run, chosen in picks.items():
        for arm in ("greedy", "best_of_8"):
            items = {pid: v for (a, pid), v in chosen.items() if a == arm}
            row = {"wins": len(items)}
            for s in setups:
                kept, tied, lost, failed, cuts = 0, 0, 0, 0, []
                for model, seed, _, _ in items.values():
                    m, b = result.get((s, model)), result.get((s, seed))
                    if m is None or b is None:
                        failed += 1
                    elif m[1] < b[1]:
                        kept += 1
                        cuts.append(100.0 * (b[1] - m[1]) / b[1])
                    elif m[1] == b[1]:
                        tied += 1
                    else:
                        lost += 1
                row[s] = {"kept": kept, "tied": tied, "lost": lost, "compile_failed": failed,
                          "median_cut_percent_of_kept": round(statistics.median(cuts), 1) if cuts else None}
            report["runs"][f"{run}/{arm}"] = row
    text = json.dumps(report, indent=1)
    print(text)
    if args.out:
        args.out.write_text(text + "\n")
    print("\nWins kept (model lighter than seed) per setup:")
    print(f"{'run/arm':34s} {'wins':>5s} " + " ".join(f"{s:>15s}" for s in setups))
    for key, row in report["runs"].items():
        cells = " ".join(f"{row[s]['kept']:>9d} ({row[s]['compile_failed']}f)" for s in setups)
        print(f"{key:34s} {row['wins']:>5d} {cells}")


if __name__ == "__main__":
    main()
