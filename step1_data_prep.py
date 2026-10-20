#!/usr/bin/env python3
"""
Step 1: Project CodeNet -> data/data_prep_index.jsonl

Per problem it: cleans the HTML statement, picks accepted C++ human solutions,
validates them on the native sample, fuzzes 19 consensus tests (4 public + 15
private), and records the best/median baseline (static asm count + Qwen tokens).

It also enforces the derived blacklist files, rejects decimal-output problems,
and builds a C++-comment prompt for Base-model completion.

Usage:
  pip install transformers
  python step1_data_prep.py                      # defaults: ~/Desktop/efficient_ai_project
  python step1_data_prep.py --workers 8 --target 1000 --pool-size 1500
Re-running resumes from data/data_prep_index.partial.jsonl.

IMPORTANT: asm counts must come from the same toolchain as training (GCC 12, x86-64).
The script refuses to run on clang/arm64 unless --allow-any-toolchain is given.
"""
import argparse, csv, json, os, random, re, resource, statistics, string, subprocess
import sys, tempfile
from html.parser import HTMLParser
from multiprocessing import Pool
from pathlib import Path

# ----------------------------------------------------------------- config
PUB_FUZZ, PRIV = 4, 15                 # + native sample = 5 public tests
N_MUT = PUB_FUZZ + PRIV                # 19 consensus mutations per problem
MIN_TOK, MAX_TOK = 50, 350             # strictly between, on Qwen tokens
MAX_CAND, MIN_SOLS = 8, 3              # solutions compiled / minimum validated
MAX_ATTEMPTS = 400                     # mutation attempts per problem
CXXFLAGS = ["-std=c++17", "-O3", "-fno-asynchronous-unwind-tables"]
TOKENIZER_NAME = "Qwen/Qwen2.5-Coder-1.5B"

# ----------------------------------------------------------------- HTML -> text
VOID = {"br", "img", "hr", "input", "meta", "link", "area", "base", "col", "embed",
        "source", "track", "wbr"}
BLOCK = {"p", "div", "h1", "h2", "h3", "h4", "h5", "li", "pre", "tr", "section",
         "ul", "ol", "table"}


class Extract(HTMLParser):
    """Strips tags; drops <script>/<style>/<head> and AtCoder's lang-ja blocks."""
    def __init__(self):
        super().__init__(convert_charrefs=True)
        self.out, self.stack, self.skip = [], [], 0

    def handle_starttag(self, tag, attrs):
        if tag in VOID:
            if tag == "br" and not self.skip:
                self.out.append("\n")
            return
        cls = dict(attrs).get("class") or ""
        skip = tag in ("script", "style", "head", "title") or "lang-ja" in cls
        self.stack.append((tag, skip))
        if skip:
            self.skip += 1
        elif tag in BLOCK:
            self.out.append("\n")

    def handle_endtag(self, tag):
        for i in range(len(self.stack) - 1, -1, -1):
            if self.stack[i][0] == tag:
                while len(self.stack) > i:
                    _, s = self.stack.pop()
                    if s:
                        self.skip -= 1
                if tag in BLOCK and not self.skip:
                    self.out.append("\n")
                return

    def handle_data(self, d):
        if not self.skip:
            self.out.append(d)


def html_to_text(raw):
    p = Extract()
    p.feed(raw)
    text = "".join(p.out).replace("\r", "")
    text = "\n".join(l.rstrip() for l in text.split("\n"))
    return re.sub(r"\n{3,}", "\n\n", text).strip()


def is_english(text):
    return len(text) > 40 and sum(ord(c) > 127 for c in text) / len(text) < 0.02


# ----------------------------------------------------------------- asm counting
LABEL = re.compile(r"^\s*[A-Za-z_.$][\w.$@]*:\s*")


def count_instructions(asm):
    """Count real machine instructions; skip directives, labels, comments."""
    n = 0
    for line in asm.splitlines():
        line = line.split("#", 1)[0]
        while True:
            m = LABEL.match(line)
            if not m:
                break
            line = line[m.end():]
        line = line.strip()
        if line and line[0] != ".":
            n += 1
    return n


# ----------------------------------------------------------------- toolchain / sandbox
def check_toolchain(allow_any):
    try:
        ver = subprocess.run(["g++", "--version"], capture_output=True, text=True).stdout
        mach = subprocess.run(["g++", "-dumpmachine"], capture_output=True, text=True).stdout.strip()
    except FileNotFoundError:
        sys.exit("g++ not found.")
    low = ver.lower()
    is_gcc = "clang" not in low and "apple" not in low and "g++" in low
    if not allow_any and not (is_gcc and mach.startswith("x86_64")):
        sys.exit(f"Toolchain mismatch: '{ver.splitlines()[0]}' / {mach}.\n"
                 "Baseline asm counts must come from GCC on x86-64 (same as training). "
                 "Run on the HPC or in a linux/amd64 gcc:12 container, or pass "
                 "--allow-any-toolchain (counts then won't match the training reward).")
    return {"version": ver.splitlines()[0], "machine": mach}


def _limiter(mem_kb, cpu_s):
    def f():
        try:
            resource.setrlimit(resource.RLIMIT_CPU, (cpu_s, cpu_s))
            if sys.platform.startswith("linux"):
                resource.setrlimit(resource.RLIMIT_AS, (mem_kb * 1024, mem_kb * 1024))
        except Exception:
            pass
    return f


def run_bin(binp, text, timeout, mem_kb, cwd):
    try:
        p = subprocess.run([str(binp)], input=text.encode(), capture_output=True,
                           timeout=timeout, cwd=cwd,
                           preexec_fn=_limiter(mem_kb, int(timeout) + 1))
    except (subprocess.TimeoutExpired, OSError):
        return None
    if p.returncode != 0 or len(p.stdout) > 1_000_000:
        return None
    return p.stdout.decode(errors="replace")


def norm(s):
    return "\n".join(l.rstrip() for l in s.strip().splitlines())


def compile_one(src, work, name):
    asm, exe = work / f"{name}.s", work / name
    try:
        r = subprocess.run(["g++", *CXXFLAGS, "-S", str(src), "-o", str(asm)],
                           capture_output=True, timeout=40)
        if r.returncode:
            return None
        n_asm = count_instructions(asm.read_text(errors="replace"))
        r = subprocess.run(["g++", str(asm), "-o", str(exe)], capture_output=True, timeout=40)
        if r.returncode:
            return None
    except subprocess.TimeoutExpired:
        return None
    return n_asm, exe


# ----------------------------------------------------------------- input mutation
INT = re.compile(r"^-?\d+$")


def mut_token(t, col, rng):
    if INT.match(t):
        v = int(t)
        if v == 0 and rng.random() < 0.8:
            return t
        lo, hi = min(col), max(col)          # stay inside the observed range
        if v > 0 and rng.random() < 0.25:
            lo = 1
        return str(rng.randint(lo, hi))
    out = []
    for c in t:                               # same-class character swaps
        if rng.random() < 0.5:
            if c in string.ascii_lowercase:
                c = rng.choice(string.ascii_lowercase)
            elif c in string.ascii_uppercase:
                c = rng.choice(string.ascii_uppercase)
            elif c.isdigit():
                c = rng.choice(string.digits)
        out.append(c)
    return "".join(out)


def mutate(text, rng):
    split = [re.split(r"(\s+)", l) for l in text.split("\n")]
    toks = [[i for i in range(0, len(p), 2) if p[i]] for p in split]
    colvals = {}
    for p, ts in zip(split, toks):
        for k, i in enumerate(ts):
            if INT.match(p[i]):
                colvals.setdefault(k, []).append(int(p[i]))
    total = sum(len(t) for t in toks)
    frozen = None                             # leading count line (n, t, ...) stays fixed
    for li, ts in enumerate(toks):
        if ts:
            if len(ts) == 1 and INT.match(split[li][ts[0]]) and 1 <= int(split[li][ts[0]]) <= total - 1:
                frozen = li
            break
    for li, (p, ts) in enumerate(zip(split, toks)):
        if li == frozen:
            continue
        for k, i in enumerate(ts):
            if rng.random() >= 0.3:
                p[i] = mut_token(p[i], colvals.get(k, [int(p[i])] if INT.match(p[i]) else []), rng)
    return "\n".join("".join(p) for p in split)


def gen_tests(native, exes, rng, tlim, mem_kb, work):
    seen, good = {native.strip()}, []
    for _ in range(MAX_ATTEMPTS):
        cand = mutate(native, rng)
        if cand.strip() in seen:
            continue
        seen.add(cand.strip())
        ref, ok = None, True
        for e in exes:
            o = run_bin(e, cand, tlim, mem_kb, work)
            if o is None or not norm(o) or (ref is not None and norm(o) != ref):
                ok = False
                break
            ref = norm(o) if ref is None else ref
        if ok:
            good.append((cand, ref + "\n"))
            if len(good) == N_MUT:
                return good
    return None


# ----------------------------------------------------------------- per-problem worker
G = {}


def load_tokenizer():
    from transformers import AutoTokenizer
    return AutoTokenizer.from_pretrained(TOKENIZER_NAME)


def init_worker(cfg):
    os.environ["TOKENIZERS_PARALLELISM"] = "false"
    G.update(cfg)
    G["tok"] = load_tokenizer()


def n_tokens(text):
    return len(G["tok"](text, add_special_tokens=False)["input_ids"])


def build_prompt(problem_name: str, problem_statement: str) -> str:
    """
    Prompt format for the Base completion model.

    The problem statement is embedded entirely inside native C++ comments
    so the model can continue the prompt directly with source code.
    """
    statement_lines = "\n// ".join(problem_statement.splitlines())

    return f"""// System Directive: Write a complete, hyper-efficient C++17 solution for the task below.
// Hardware Optimization Target: Minimize assembly instruction count (OpCode density) under GCC -O3.
// Output Rules: Return ONLY valid, executable C++ source code text inside markdown blocks.

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

// Problem Title: {problem_name}
// Problem Statement:
// {statement_lines}

// Implement your optimized C++17 solution below:
"""


def process_problem(job):
    pid, pool_idx = job

    # Enforce the derived blacklist before doing any work on the problem.
    if pid in G["excluded_problems"]:
        return {"ok": False, "problem_id": pid, "reason": "blacklisted_unverified"}

    cn, derived, root = Path(G["codenet"]), Path(G["derived"]), Path(G["root"])
    rej = lambda why: {"ok": False, "problem_id": pid, "reason": why}
    rng = random.Random(f"{G['seed']}-{pid}")
    pl = G["problems"][pid]

    rows = []
    with open(cn / "metadata" / f"{pid}.csv", newline="", errors="replace") as f:
        for r in csv.DictReader(f):
            if r["status"] == "Accepted" and r["language"] == "C++":
                p = cn / "data" / pid / "C++" / f"{r['submission_id']}.{r['filename_ext'] or 'cpp'}"
                if p.exists() and int(r["code_size"] or 0) < 20000:
                    rows.append((r, p))
    rng.shuffle(rows)
    cands = []
    for r, p in rows[:200]:
        src = p.read_text(errors="replace")
        cands.append({"sid": r["submission_id"], "path": p, "tok": n_tokens(src),
                      "cpu": int(r["cpu_time"] or 10**9), "size": int(r["code_size"] or 10**9)})
    inw = [c for c in cands if MIN_TOK < c["tok"] < MAX_TOK]
    out = [c for c in cands if not (MIN_TOK < c["tok"] < MAX_TOK)]
    chosen = (inw[:6] + out)[:MAX_CAND] if len(inw) < MAX_CAND else inw[:MAX_CAND]
    if not inw:
        return rej("no_candidate_in_token_window")

    ddir = derived / pid
    native_in = (ddir / "input.txt").read_text(errors="replace")
    native_out = norm((ddir / "output.txt").read_text(errors="replace"))

    # Reject problems whose expected output contains decimal values.
    # The exact-match normalization below is intended for discrete outputs.
    if re.search(r"\d*\.\d+", native_out):
        return rej("floating_point_output")

    tlim = min(max(pl["time_limit"] / 1000, 1.0), 5.0)
    mem_kb = min(max(pl["memory_limit"], 262144), 2_000_000)

    with tempfile.TemporaryDirectory() as td:
        work = Path(td)
        valid = []
        for i, c in enumerate(chosen):
            res = compile_one(c["path"], work, f"s{i}")
            if not res:
                continue
            o = run_bin(res[1], native_in, tlim, mem_kb, work)
            if o is not None and norm(o) == native_out:
                c["asm"], c["exe"] = res
                valid.append(c)
        if len(valid) < MIN_SOLS:
            return rej(f"too_few_validated({len(valid)})")
        base_pool = [c for c in valid if MIN_TOK < c["tok"] < MAX_TOK]
        if not base_pool:
            return rej("no_validated_solution_in_token_window")
        tests = gen_tests(native_in, [c["exe"] for c in valid], rng, tlim, mem_kb, work)
        if tests is None:
            return rej("fuzz_failed")

    for k, (inp, outp) in enumerate(tests):
        tag = f"pub_{k + 1}" if k < PUB_FUZZ else f"priv_{k - PUB_FUZZ + 1}"
        (ddir / f"fuzzed_{tag}.txt").write_text(inp)
        (ddir / f"fuzzed_{tag}.out").write_text(outp)
    rel = lambda p: os.path.relpath(p, root)
    pair = lambda tag: {"input_path": rel(ddir / f"fuzzed_{tag}.txt"),
                        "output_path": rel(ddir / f"fuzzed_{tag}.out")}
    best = min(base_pool, key=lambda c: (c["asm"], c["cpu"], c["size"]))
    return {"ok": True, "pool_index": pool_idx, "record": {
        "problem_id": pid,
        "prompt_text": build_prompt(
            pl.get("name", pid),
            G["desc"][pid],
        ),
        "public_tests": [{"input_path": rel(ddir / "input.txt"), "output_path": rel(ddir / "output.txt")}]
                        + [pair(f"pub_{i}") for i in range(1, PUB_FUZZ + 1)],
        "private_tests": [pair(f"priv_{i}") for i in range(1, PRIV + 1)],
        "best_baseline_asm_count": best["asm"],
        "best_baseline_token_count": best["tok"],
        "median_baseline_asm_count": statistics.median_low([c["asm"] for c in base_pool]),
        "median_baseline_token_count": statistics.median_low([c["tok"] for c in base_pool]),
        "baseline_submission_id": best["sid"],
        "time_limit": pl["time_limit"], "memory_limit": pl["memory_limit"],
        "n_validated_solutions": len(valid), "n_baseline_pool": len(base_pool),
    }}


# ----------------------------------------------------------------- scan (cheap prefilter)
def find_derived(cn):
    for rel in ("derived/input_output/data", "derived/data"):
        if (cn / rel).is_dir():
            return cn / rel
    for d in (cn / "derived").rglob("data"):
        if d.is_dir() and any(x.name.startswith("p0") for x in d.iterdir()):
            return d
    sys.exit("Could not find the derived input/output 'data' folder; pass --derived-dir.")


def read_excluded(cn):
    ex = set()
    for name in ("no_solutions.txt", "unverified_accepted_solutions.txt"):
        for f in (cn / "derived").rglob(name):
            ex |= set(re.findall(r"p\d{5}", f.read_text(errors="replace")))
    return ex


def scan(cn, derived, seed):
    problems, desc, pool = {}, {}, []
    with open(cn / "metadata" / "problem_list.csv", newline="", errors="replace") as f:
        for r in csv.DictReader(f):
            problems[r["id"]] = {
                "name": r.get("name", r.get("problem_name", r["id"])),
                "time_limit": int(r["time_limit"] or 1000),
                "memory_limit": int(r["memory_limit"] or 262144),
            }
    for pid in sorted(problems):
        h, d = cn / "problem_descriptions" / f"{pid}.html", derived / pid
        m = cn / "metadata" / f"{pid}.csv"
        if not (h.exists() and (d / "input.txt").exists() and (d / "output.txt").exists() and m.exists()):
            continue
        if re.search(r"\d*\.\d+", (d / "output.txt").read_text(errors="replace")):
            continue                                  # floating-point output
        text = html_to_text(h.read_text(errors="replace"))
        if not is_english(text):
            continue
        desc[pid] = text
        pool.append(pid)
    random.Random(seed).shuffle(pool)
    return problems, desc, pool


# ----------------------------------------------------------------- main
def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--root", default=str(Path("~/Desktop/efficient_ai_project").expanduser()))
    ap.add_argument("--codenet", default=None, help="default: <root>/Project_CodeNet")
    ap.add_argument("--derived-dir", default=None)
    ap.add_argument("--target", type=int, default=1000)
    ap.add_argument("--eval-size", type=int, default=100)
    ap.add_argument("--pool-size", type=int, default=1500)
    ap.add_argument("--seed", type=int, default=0)
    ap.add_argument("--workers", type=int, default=max(1, (os.cpu_count() or 2) - 1))
    ap.add_argument("--allow-any-toolchain", action="store_true")
    a = ap.parse_args()

    root = Path(a.root).expanduser()
    cn = Path(a.codenet).expanduser() if a.codenet else root / "Project_CodeNet"
    derived = Path(a.derived_dir).expanduser() if a.derived_dir else find_derived(cn)
    tool = check_toolchain(a.allow_any_toolchain)
    out = root / "data"
    out.mkdir(parents=True, exist_ok=True)
    partial, rejects = out / "data_prep_index.partial.jsonl", out / "data_prep_rejects.jsonl"

    # Load both CodeNet reject blacklists from the derived tree.
    # Every discovered problem ID is enforced again inside process_problem.
    excluded_problems = read_excluded(cn)
    print(
        f"CodeNet: {cn}\n"
        f"derived: {derived}\n"
        f"toolchain: {tool}\n"
        f"blacklisted problems: {len(excluded_problems)}"
    )

    problems, desc, pool = scan(cn, derived, a.seed)
    pool = pool[:a.pool_size]
    print(f"{len(pool)} problems passed the cheap filters (pool size cap {a.pool_size})")
    (out / "data_prep_meta.json").write_text(json.dumps(
        {"args": vars(a), "toolchain": tool, "flags": CXXFLAGS, "tokenizer": TOKENIZER_NAME,
         "token_window": [MIN_TOK, MAX_TOK], "tests": {"public": PUB_FUZZ + 1, "private": PRIV}}, indent=2))

    done, successes = set(), {}
    if partial.exists():
        for line in partial.read_text().splitlines():
            r = json.loads(line)
            done.add(r["record"]["problem_id"]); successes[r["record"]["problem_id"]] = r
    if rejects.exists():
        done |= {json.loads(l)["problem_id"] for l in rejects.read_text().splitlines()}
    todo = [(p, i) for i, p in enumerate(pool) if p not in done]
    print(f"resuming with {len(successes)} successes; {len(todo)} problems to process")

    cfg = {
        "codenet": str(cn),
        "derived": str(derived),
        "root": str(root),
        "seed": a.seed,
        "problems": problems,
        "desc": desc,
        "excluded_problems": excluded_problems,
    }
    if len(successes) < a.target and todo:
        with Pool(a.workers, initializer=init_worker, initargs=(cfg,)) as pp, \
                open(partial, "a") as fp, open(rejects, "a") as fr:
            for n, res in enumerate(pp.imap_unordered(process_problem, todo), 1):
                if res["ok"]:
                    fp.write(json.dumps(res) + "\n"); fp.flush()
                    successes[res["record"]["problem_id"]] = res
                else:
                    fr.write(json.dumps(res) + "\n"); fr.flush()
                if n % 10 == 0:
                    print(f"  processed {n}/{len(todo)}  successes {len(successes)}/{a.target}")
                if len(successes) >= a.target:
                    pp.terminate()
                    break

    if len(successes) < a.target:
        sys.exit(f"Only {len(successes)} problems succeeded (< {a.target}). "
                 f"Re-run with a larger --pool-size to continue (resume is automatic).")

    chosen = sorted(successes.values(), key=lambda r: r["pool_index"])[:a.target]
    ids = [r["record"]["problem_id"] for r in chosen]
    random.Random(a.seed).shuffle(ids)
    eval_ids = set(ids[:a.eval_size])
    with open(out / "data_prep_index.jsonl", "w") as f:
        for r in chosen:
            rec = dict(r["record"])
            rec["split"] = "eval" if rec["problem_id"] in eval_ids else "train"
            f.write(json.dumps(rec, ensure_ascii=False) + "\n")

    recs = [r["record"] for r in chosen]
    lx = [math_log(r["best_baseline_asm_count"]) for r in recs]
    ly = [math_log(r["best_baseline_token_count"]) for r in recs]
    corr = statistics.correlation(lx, ly) if len(recs) > 2 else float("nan")
    print(f"\nWrote {len(recs)} problems ({len(recs) - len(eval_ids)} train / {len(eval_ids)} eval) "
          f"to {out / 'data_prep_index.jsonl'}")
    print(f"corr(log best asm count, log best token count) = {corr:.3f}")


def math_log(x):
    import math
    return math.log(max(x, 1))


if __name__ == "__main__":
    main()
