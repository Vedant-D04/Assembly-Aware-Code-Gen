#!/usr/bin/env python3
"""Large-input tests with executed-instruction counts, to catch wins that only hold on small inputs.

The weighted static count rewards code that is short, not code that does little work, and the
differential tests use inputs close to the statement examples. A rewrite that is O(n^2) where the
human is O(n) can pass both. This tool adds near-maximum-size inputs and measures executed
(dynamic) instructions on them.

prepare    Host. Collect the problems of the given best-of runs and write one generator prompt each.
generate   GPU, inside the vLLM image. GPT-OSS-120B writes a Python input generator per problem,
           called as `python3 gen.py SCALE SEED` (SCALE in (0, 1] of the maximum sizes).
build      Host CPU. Run each generator at several scales and seeds. Keep an input only when at
           least --min-agree accepted humans (those that pass every original example in the
           human-agreement build) run cleanly and print the same output. Agreement is the oracle,
           as in difftest; a generator that breaks a constraint usually makes humans disagree or fail.
rescore    Host CPU. For every verified win of each run, run the win and its reference (the run's
           seed) on the large tests: correctness, CPU time, and executed instructions. A win whose
           cost relative to the reference grows with input size is flagged as a complexity
           regression.

Executed instructions come from `perf stat -e instructions:u` when the kernel allows it, else from
valgrind callgrind (exact and deterministic, but about 50x slower), else are not recorded and user
CPU time is the only cost measure. The counter in use is written to every output.
"""

import argparse
import hashlib
import json
import math
import multiprocessing
import os
import re
import resource
import shutil
import signal
import statistics
import subprocess
import sys
import tempfile
import time
from collections import Counter
from pathlib import Path

PROJECT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(PROJECT / "difftest_tools"))
from difftest import compile_program, load_index, normalise, same_output, safe_join  # noqa: E402

PROTOCOL = "scaletest_v1"
MODEL = "openai/gpt-oss-120b"
CAP = 8192
SCALES = [0.25, 1.0]
SEEDS = [1, 2]
OUTPUT_CAP = 64 * 1024 ** 2
GENERATOR_SECONDS = 20
HUMAN_SECONDS = 10.0
CANDIDATE_CAP_SECONDS = 20.0
COUNT_SECONDS = 600
GROWTH_FLAG = 2.0

PROMPT = """You write test-input generators for competitive programming problems.

Read the problem statement below, including its input format and constraints. Write a Python 3 program, standard
library only, that prints exactly one valid input for this problem to standard output. It is run as

    python3 gen.py SCALE SEED

where SCALE is a float in (0, 1] and SEED is an integer to pass to random.seed.

- Set every size parameter (number of elements, string length, number of queries, grid dimensions, number of test
  cases, value ranges that drive loop counts) to about SCALE times its maximum allowed value, and never below its
  minimum. At SCALE = 1 the input must be as large as the constraints allow.
- Draw the remaining values at random within their constraints.
- The input must satisfy every constraint and guarantee in the statement (distinct values, sorted order, connected
  graphs, an answer existing, sums of sizes across test cases, and so on) and follow the input format exactly.
- Keep the output under 30 MB and the run time under 10 seconds.

Reply with only the program, in one ```python code block.

Problem statement:
"""


def sha(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def text_sha(text):
    return hashlib.sha256(text.encode()).hexdigest()


def load(path):
    return json.loads(Path(path).read_text())


def save(path, value):
    path = Path(path)
    tmp = path.with_suffix(path.suffix + ".tmp")
    tmp.write_text(json.dumps(value, indent=2) + "\n")
    tmp.replace(path)


# ---------------------------------------------------------------------------
# Running programs


def _limits(cpu_seconds, memory_mb):
    def apply():
        cpu = max(1, math.ceil(cpu_seconds))
        resource.setrlimit(resource.RLIMIT_CPU, (cpu, cpu + 1))
        if memory_mb:
            resource.setrlimit(resource.RLIMIT_AS, (memory_mb * 1024 ** 2,) * 2)
        resource.setrlimit(resource.RLIMIT_FSIZE, (OUTPUT_CAP, OUTPUT_CAP))
        resource.setrlimit(resource.RLIMIT_CORE, (0, 0))
    return apply


def run(command, stdin_path, work, seconds, memory_mb, stderr=False):
    """Run with limits. Returns dict(status, wall, user CPU seconds, stderr text, path of stdout)."""
    out_path = work / f"out-{os.getpid()}-{time.monotonic_ns()}.txt"
    err_path = out_path.with_suffix(".err")
    started = time.perf_counter()
    killed = False
    with open(stdin_path, "rb") as stdin, out_path.open("wb") as stdout, err_path.open("wb") as err:
        proc = subprocess.Popen(command, stdin=stdin, stdout=stdout, stderr=err if stderr else subprocess.DEVNULL,
                                cwd=work, preexec_fn=_limits(seconds, memory_mb), start_new_session=True)
        deadline = started + seconds + 1.0
        while True:
            pid, status, usage = os.wait4(proc.pid, os.WNOHANG)
            if pid:
                break
            if time.perf_counter() > deadline:
                try:
                    os.killpg(proc.pid, signal.SIGKILL)
                except ProcessLookupError:
                    pass
                _, status, usage = os.wait4(proc.pid, 0)
                killed = True
                break
            time.sleep(0.002)
        proc.returncode = status
    result = {"wall": round(time.perf_counter() - started, 4), "cpu": round(usage.ru_utime + usage.ru_stime, 4),
              "path": out_path, "stderr": err_path.read_text(errors="replace")[-4000:] if stderr else ""}
    err_path.unlink(missing_ok=True)
    signalled = os.WTERMSIG(status) if os.WIFSIGNALED(status) else None
    if killed or signalled in (signal.SIGXCPU, signal.SIGKILL):
        result["status"] = "timeout"
    elif signalled == signal.SIGXFSZ:
        result["status"] = "output_limit"
    elif signalled is not None or os.WEXITSTATUS(status):
        result["status"] = "runtime_error"
    else:
        result["status"] = "ok"
    return result


def read_output(result):
    path = result.pop("path")
    text = path.read_text(errors="replace") if result["status"] == "ok" else ""
    path.unlink(missing_ok=True)
    return text


# ---------------------------------------------------------------------------
# Executed-instruction counters


def detect_counter(preference, work):
    work = Path(work)
    probe = work / "probe.in"
    probe.write_text("")
    order = ["perf", "valgrind"] if preference == "auto" else [preference]
    for name in order:
        if name == "none":
            return "none"
        if shutil.which(name) is None:
            continue
        value = count_instructions(name, ["/bin/true"], probe, work, 30)
        if value:
            return name
    if preference not in ("auto", "none"):
        raise SystemExit(f"Counter {preference} is not usable here")
    return "none"


def count_instructions(counter, command, stdin_path, work, seconds):
    """Executed user-space instructions, or None."""
    if counter == "perf":
        stat = work / f"perf-{os.getpid()}-{time.monotonic_ns()}.txt"
        wrapped = ["perf", "stat", "-x", ",", "-e", "instructions:u", "-o", str(stat), "--", *command]
        result = run(wrapped, stdin_path, work, seconds, None)
        read_output(result)
        value = None
        if result["status"] == "ok" and stat.exists():
            for line in stat.read_text().splitlines():
                fields = line.split(",")
                if len(fields) > 2 and "instructions" in fields[2] and fields[0].strip().isdigit():
                    value = int(fields[0])
        stat.unlink(missing_ok=True)
        return value
    if counter == "valgrind":
        wrapped = ["valgrind", "--tool=callgrind", "--callgrind-out-file=/dev/null", *command]
        result = run(wrapped, stdin_path, work, seconds, None, stderr=True)
        read_output(result)
        if result["status"] != "ok":
            return None
        match = re.search(r"Collected\s*:\s*(\d+)", result["stderr"])
        return int(match.group(1)) if match else None
    return None


# ---------------------------------------------------------------------------
# prepare (host)


def run_problems(run_dir):
    if (Path(run_dir) / "refine.json").exists():  # a refine round (bestof_tools/refine.py)
        return sorted(load(Path(run_dir) / "refine.json")["seed_count"])
    return sorted(load(Path(run_dir) / "plan.json")["problems"])


def seed_dir(run_dir):
    refine = Path(run_dir) / "refine.json"
    return (Path(load(refine)["seed_run"]) if refine.exists() else Path(run_dir)) / "seeds"


def prepare(args):
    index = load_index(args.dataset_root)
    out = Path(args.out).resolve()
    (out / "prompts").mkdir(parents=True, exist_ok=True)
    pids = sorted({pid for run_dir in args.runs for pid in run_problems(run_dir)})
    if args.problems:
        pids = [p for p in pids if p in set(args.problems.split(","))]
    for pid in pids:
        (out / "prompts" / f"{pid}.txt").write_text(PROMPT + index[pid]["problem_statement"].strip() + "\n")
    config = {"protocol": PROTOCOL, "model": MODEL, "scales": SCALES, "seeds": SEEDS, "min_agree": args.min_agree,
              "problems": pids, "runs": [str(Path(r).resolve()) for r in args.runs]}
    path = out / "config.json"
    if path.exists() and load(path) != config:
        raise SystemExit("Output folder holds a different scaletest; use a new --out")
    save(path, config)
    print(f"Prepared {len(pids)} generator prompts in {out}", flush=True)


# ---------------------------------------------------------------------------
# generate (GPU, vLLM image)


def extract_program(text):
    blocks = re.findall(r"```(?:python|py)?\s*\n(.*?)```", text, flags=re.S)
    if not blocks:
        raise ValueError("no python code block")
    program = max(blocks, key=len).strip() + "\n"
    compile(program, "gen.py", "exec")
    return program


def generate(args):
    import vllm
    from openai_harmony import HarmonyEncodingName, Role, load_harmony_encoding
    from transformers import AutoTokenizer

    out = Path(args.out).resolve()
    config = load(out / "config.json")
    gens = out / "generators"
    gens.mkdir(exist_ok=True)
    tokenizer = AutoTokenizer.from_pretrained(MODEL)
    todo, prompts = [], []
    for pid in config["problems"]:
        if (gens / pid / "result.json").exists():
            continue
        text = (out / "prompts" / f"{pid}.txt").read_text()
        tokens = tokenizer.apply_chat_template([{"role": "user", "content": text}], tokenize=True,
                                               return_dict=False, add_generation_prompt=True,
                                               reasoning_effort="medium")
        todo.append(pid)
        prompts.append(tokens)
    if not todo:
        print("All generators exist", flush=True)
        return
    encoding = load_harmony_encoding(HarmonyEncodingName.HARMONY_GPT_OSS)
    stops = encoding.stop_tokens_for_assistant_actions()
    engine = vllm.LLM(model=MODEL, quantization="mxfp4", tensor_parallel_size=args.tensor_parallel,
                      gpu_memory_utilization=0.92, max_model_len=max(map(len, prompts)) + CAP,
                      max_num_seqs=args.batch, enable_chunked_prefill=True, generation_config="vllm")
    for attempt, seed in enumerate(args.attempt_seeds):
        pending = [(pid, tokens) for pid, tokens in zip(todo, prompts) if not (gens / pid / "result.json").exists()]
        if not pending:
            break
        params = vllm.SamplingParams(temperature=0.3 if attempt else 0.0, max_tokens=CAP, seed=seed,
                                     stop_token_ids=stops)
        started = time.perf_counter()
        outputs = engine.generate([{"prompt_token_ids": t} for _, t in pending], params, use_tqdm=False)
        for (pid, _), result in zip(pending, outputs):
            candidate = result.outputs[0]
            folder = gens / pid
            folder.mkdir(exist_ok=True)
            record = {"problem_id": pid, "attempt": attempt, "seed": seed, "finish_reason": candidate.finish_reason}
            try:
                if candidate.finish_reason != "stop":
                    raise ValueError(f"finish_reason={candidate.finish_reason}")
                ids = list(candidate.token_ids)
                if ids and ids[-1] in stops:
                    ids.pop()
                messages = encoding.parse_messages_from_completion_tokens(ids, Role.ASSISTANT)
                final = "\n".join(b.text for m in messages if m.channel == "final" for b in m.content)
                program = extract_program(final)
                (folder / "gen.py").write_text(program)
                record.update(status="written", gen_sha256=text_sha(program))
                save(folder / "result.json", record)
            except Exception as error:  # noqa: BLE001 - any parse failure means retry with the next seed
                record.update(status="failed", reason=str(error)[:500])
                save(folder / f"attempt-{attempt}.json", record)
        written = sum((gens / pid / "result.json").exists() for pid, _ in pending)
        print(f"Attempt {attempt} (seed {seed}): {written}/{len(pending)} generators written "
              f"in {time.perf_counter() - started:.0f}s", flush=True)
    for pid in todo:
        if not (gens / pid / "result.json").exists():
            (gens / pid).mkdir(exist_ok=True)
            save(gens / pid / "result.json", {"problem_id": pid, "status": "failed"})


# ---------------------------------------------------------------------------
# build (host CPU)


SETTINGS = {}


def init_worker(settings):
    SETTINGS.update(settings)


def agreeing_humans(pid):
    """Accepted humans that compiled and passed every original example in the difftest build."""
    result = Path(SETTINGS["difftest"]) / "problems" / pid / "result.json"
    if not result.exists():
        return []
    record = load(result)
    return [h["submission_id"] for h in record.get("humans", [])
            if h.get("compile") == "compiled" and not h.get("original_failures")]


def build_one(pid):
    out = Path(SETTINGS["out"])
    folder = out / "tests" / pid
    result_path = folder / "result.json"
    if result_path.exists():
        return load(result_path)
    folder.mkdir(parents=True, exist_ok=True)
    started = time.time()
    record = {"problem_id": pid, "tests": [], "rejected": Counter()}
    gen_record = out / "generators" / pid / "result.json"
    if not gen_record.exists() or load(gen_record).get("status") != "written":
        record.update(status="no_generator")
        return finish(result_path, record, started)
    generator = out / "generators" / pid / "gen.py"
    humans = agreeing_humans(pid)
    if len(humans) < SETTINGS["min_agree"]:
        record.update(status="insufficient_humans", humans=len(humans))
        return finish(result_path, record, started)
    with tempfile.TemporaryDirectory(prefix=f"scale-{pid}-") as tmp:
        work = Path(tmp)
        binaries = []
        for sid in humans:
            source = safe_join(SETTINGS["humans"], f"Project_CodeNet/data/{pid}/C++/{sid}.cpp")
            binary = work / f"h-{sid}"
            if compile_program(source, binary)["status"] == "compiled":
                binaries.append((sid, binary))
        record["humans"] = [sid for sid, _ in binaries]
        if len(binaries) < SETTINGS["min_agree"]:
            record.update(status="insufficient_humans")
            return finish(result_path, record, started)
        seen = set()
        empty = work / "empty.in"
        empty.write_text("")
        for scale in SETTINGS["scales"]:
            for seed in SETTINGS["seeds"]:
                gen = run([sys.executable, "-I", str(generator), str(scale), str(seed)], empty, work,
                          GENERATOR_SECONDS, 4096)
                text = read_output(gen)
                if gen["status"] != "ok" or not text.strip():
                    record["rejected"][f"generator_{gen['status'] if gen['status'] != 'ok' else 'empty'}"] += 1
                    continue
                digest = text_sha(text)
                if digest in seen:
                    record["rejected"]["duplicate"] += 1
                    continue
                seen.add(digest)
                stdin = work / "case.in"
                stdin.write_text(text)
                outputs, times, verdict = [], {}, None
                for sid, binary in binaries:
                    result = run([str(binary)], stdin, work, HUMAN_SECONDS, 2048)
                    output = read_output(result)
                    if result["status"] != "ok":
                        verdict = verdict or f"human_{result['status']}"
                        continue
                    times[sid] = result["cpu"]
                    outputs.append(output)
                agreeing = [o for o in outputs if same_output(o, outputs[0])] if outputs else []
                if len(agreeing) < SETTINGS["min_agree"] or len(agreeing) != len(outputs):
                    record["rejected"][verdict or "humans_disagree"] += 1
                    continue
                if not normalise(outputs[0]):
                    record["rejected"]["empty_output"] += 1
                    continue
                name = f"large-s{scale:g}-r{seed}"
                (folder / f"{name}.in").write_text(text)
                (folder / f"{name}.out").write_text(outputs[0])
                record["tests"].append({"name": name, "scale": scale, "seed": seed, "input_bytes": len(text),
                                        "input_sha256": digest, "agreeing_humans": len(agreeing),
                                        "human_cpu_seconds": times})
    record["rejected"] = dict(record["rejected"])
    scales = {t["scale"] for t in record["tests"]}
    record["status"] = "ready" if len(scales) == len(SETTINGS["scales"]) else (
        "partial" if record["tests"] else "no_agreed_inputs")
    return finish(result_path, record, started)


def finish(path, record, started):
    record["seconds"] = round(time.time() - started, 1)
    if isinstance(record.get("rejected"), Counter):
        record["rejected"] = dict(record["rejected"])
    save(path, record)
    return record


def build(args):
    out = Path(args.out).resolve()
    config = load(out / "config.json")
    settings = {"out": str(out), "humans": str(Path(args.humans).resolve()), "difftest": str(args.difftest),
                "min_agree": config["min_agree"], "scales": config["scales"], "seeds": config["seeds"]}
    pids = config["problems"][args.shard::args.shards]
    print(f"Building large tests for {len(pids)} problems with {args.workers} workers", flush=True)
    with multiprocessing.Pool(args.workers, initializer=init_worker, initargs=(settings,)) as pool:
        for done, record in enumerate(pool.imap_unordered(build_one, pids), 1):
            print(f"[{done}/{len(pids)}] {record['problem_id']}: {record['status']}, {len(record['tests'])} tests",
                  flush=True)
    records = [load(out / "tests" / p / "result.json") for p in config["problems"]
               if (out / "tests" / p / "result.json").exists()]
    save(out / "build_summary.json", {"problems": len(config["problems"]), "built": len(records),
                                      "status": dict(Counter(r["status"] for r in records)),
                                      "tests": sum(len(r["tests"]) for r in records)})


# ---------------------------------------------------------------------------
# rescore (host CPU)


def measure(binary, tests, folder, work, counter, cap_seconds):
    """Run a binary on every large test. Returns per-test rows."""
    rows = []
    for test in tests:
        stdin = folder / f"{test['name']}.in"
        expected = (folder / f"{test['name']}.out").read_text(errors="replace")
        seconds = cap_seconds(test)
        result = run([str(binary)], stdin, work, seconds, 2048)
        output = read_output(result)
        row = {"name": test["name"], "scale": test["scale"], "status": result["status"], "cpu": result["cpu"],
               "seconds_allowed": round(seconds, 2)}
        if result["status"] == "ok":
            row["correct"] = same_output(output, expected)
            if row["correct"] and counter != "none":
                row["instructions"] = count_instructions(counter, [str(binary)], stdin, work, COUNT_SECONDS)
        rows.append(row)
    return rows


def cost(rows, scale, key):
    values = [r.get(key) for r in rows if r["scale"] == scale]
    if not values or any(v is None for v in values):
        return None
    return sum(values)


def compare(candidate, reference, scales, key):
    """Candidate cost over reference cost at each scale, and its growth from the smallest to the largest scale."""
    ratios = {}
    for scale in scales:
        c, r = cost(candidate, scale, key), cost(reference, scale, key)
        ratios[scale] = c / r if c is not None and r else None
    low, high = ratios.get(min(scales)), ratios.get(max(scales))
    growth = high / low if low and high else None
    return ratios, growth


def rescore_problem(job):
    run_dir, pid = Path(job["run"]), job["pid"]
    out = Path(SETTINGS["out"])
    target = Path(job["target"]) / f"{pid}.json"
    if target.exists():
        return load(target)
    built = out / "tests" / pid / "result.json"
    score_path = run_dir / "scores" / f"{pid}.json"
    record = {"problem_id": pid, "candidates": []}
    if not built.exists() or not score_path.exists():
        record["status"] = "missing_inputs"
        save(target, record)
        return record
    tests_record = load(built)
    folder = out / "tests" / pid
    scales = sorted({t["scale"] for t in tests_record["tests"]})
    if len(scales) < 2:
        record["status"] = f"tests_{tests_record['status']}"
        save(target, record)
        return record
    counter = SETTINGS["counter"]
    with tempfile.TemporaryDirectory(prefix=f"rescore-{pid}-") as tmp:
        work = Path(tmp)
        seed_bin = work / "seed"
        if compile_program(seed_dir(run_dir) / f"{pid}.cpp", seed_bin)["status"] != "compiled":
            record["status"] = "seed_compile_error"
            save(target, record)
            return record
        human_cap = {t["name"]: max(t["human_cpu_seconds"].values()) for t in tests_record["tests"]}
        reference = measure(seed_bin, tests_record["tests"], folder, work, counter,
                            lambda t: CANDIDATE_CAP_SECONDS)
        usable = [t for t, row in zip(tests_record["tests"], reference) if row["status"] == "ok" and row["correct"]]
        reference = [row for row in reference if row["status"] == "ok" and row["correct"]]
        record["reference"] = reference
        record["reference_failed_tests"] = sorted({t["name"] for t in tests_record["tests"]} - {t["name"] for t in usable})
        if len({t["scale"] for t in usable}) < 2:
            record["status"] = "reference_fails_large_tests"
            save(target, record)
            return record
        ref_cpu = {row["name"]: row["cpu"] for row in reference}

        def allowed(test):
            base = max(ref_cpu.get(test["name"]) or 0, human_cap.get(test["name"]) or 0, 0.05)
            return min(CANDIDATE_CAP_SECONDS, max(2.0, 10 * base))

        for cand in load(score_path)["candidates"]:
            if cand.get("status") != "verified_improvement" or not passes_strong(cand):
                continue
            arm, draw = cand.get("arm"), cand.get("draw")
            if "key" in cand:  # refine round
                arm, draw = "refine", cand["key"]
                source = run_dir / "cand" / pid / cand["key"] / "solution.cpp"
            else:
                source = run_dir / ("greedy" if arm == "greedy" else f"samples/{pid}/sample-{draw}")
                source = (source / pid / "solution.cpp") if arm == "greedy" else (source / "solution.cpp")
            binary = work / f"cand-{arm}-{draw}"
            row = {"arm": arm, "draw": draw, "static_reduction_percent": cand.get("count_reduction_percent"),
                   "passes_strong": passes_strong(cand)}
            if not source.exists() or compile_program(source, binary)["status"] != "compiled":
                row["verdict"] = "not_rebuilt"
                record["candidates"].append(row)
                continue
            rows = measure(binary, usable, folder, work, counter, allowed)
            row["tests"] = rows
            row["cpu_ratio"], row["cpu_growth"] = compare(rows, reference, scales, "cpu")
            if counter != "none":
                row["instruction_ratio"], row["instruction_growth"] = compare(rows, reference, scales,
                                                                              "instructions")
            row["verdict"] = verdict(rows, row, max(scales))
            record["candidates"].append(row)
    record["status"] = "scored"
    save(target, record)
    return record


def passes_strong(row):
    strong = row.get("strong") or {}
    scored = row.get("strong_scored_program", strong)
    return bool(row.get("passes_original_examples")) and bool(strong.get("passes_generated")) and \
        bool(scored.get("passes_generated"))


def verdict(rows, row, top):
    if any(r["status"] == "timeout" for r in rows if r["scale"] == top):
        return "complexity_regression"
    if any(r["status"] != "ok" for r in rows):
        return "fails_large_input"
    if not all(r.get("correct") for r in rows):
        return "wrong_on_large_input"
    growth = row.get("instruction_growth") or row.get("cpu_growth")
    if growth is not None and growth >= GROWTH_FLAG:
        return "complexity_regression"
    ratio = (row.get("instruction_ratio") or {}).get(top) or (row.get("cpu_ratio") or {}).get(top)
    if ratio is not None and ratio >= 1.0:
        return "not_cheaper_at_scale"
    return "survives"


def rescore(args):
    out = Path(args.out).resolve()
    with tempfile.TemporaryDirectory() as tmp:
        counter = detect_counter(args.counter, tmp)
    print(f"Executed-instruction counter: {counter}", flush=True)
    jobs = []
    for run_dir in args.runs:
        run_dir = Path(run_dir).resolve()
        target = out / "rescore" / run_dir.name
        target.mkdir(parents=True, exist_ok=True)
        save(target / "config.json", {"run": str(run_dir), "counter": counter, "growth_flag": GROWTH_FLAG,
                                      "protocol": PROTOCOL})
        for pid in run_problems(run_dir)[args.shard::args.shards]:
            jobs.append({"run": str(run_dir), "pid": pid, "target": str(target)})
    settings = {"out": str(out), "counter": counter}
    with multiprocessing.Pool(args.workers, initializer=init_worker, initargs=(settings,)) as pool:
        for done, record in enumerate(pool.imap_unordered(rescore_problem, jobs), 1):
            verdicts = Counter(c.get("verdict") for c in record["candidates"])
            print(f"[{done}/{len(jobs)}] {record['problem_id']}: {record['status']} {dict(verdicts)}", flush=True)


def summary(args):
    out = Path(args.out).resolve()
    report = {"protocol": PROTOCOL, "runs": {}}
    lines = []
    for run_dir in args.runs:
        name = Path(run_dir).name
        folder = out / "rescore" / name
        if not (folder / "config.json").exists():  # e.g. a later RL round that did not finish
            lines.append(f"{name}: not rescored")
            continue
        config = load(folder / "config.json")
        records = [load(p) for p in sorted(folder.glob("p*.json"))]
        wins = [c for r in records for c in r["candidates"]]
        strong = [c for c in wins if c.get("passes_strong")]
        tested = [c for c in strong if c.get("verdict") != "not_rebuilt" and "tests" in c]
        verdicts = Counter(c["verdict"] for c in tested)

        def best_of(arm_filter):
            by_pid = {}
            for r in records:
                rows = [c for c in r["candidates"] if c.get("passes_strong") and arm_filter(c)]
                if rows:
                    by_pid[r["problem_id"]] = rows
            surviving = [p for p, rows in by_pid.items() if any(c.get("verdict") == "survives" for c in rows)]
            return {"strong_wins_with_large_tests": len(by_pid), "surviving": len(surviving)}

        report["runs"][name] = {
            "counter": config["counter"],
            "problems": len(records),
            "problem_status": dict(Counter(r["status"] for r in records)),
            "strong_win_candidates": len(strong),
            "tested_on_large_inputs": len(tested),
            "verdicts": dict(verdicts),
            "greedy": best_of(lambda c: c["arm"] == "greedy"),
            "best_of_8": best_of(lambda c: c["arm"] != "greedy"),
            "median_instruction_ratio_at_max_scale": _median([
                (c.get("instruction_ratio") or {}).get(str(max(SCALES))) for c in tested]),  # JSON keys are strings
        }
        lines.append(f"{name}: {len(tested)} tested strong-win candidates, {dict(verdicts)}; best-of-8 problems "
                     f"{report['runs'][name]['best_of_8']}")
    save(out / "scaletest_summary.json", report)
    print("\n".join(lines))
    print(f"Saved {out / 'scaletest_summary.json'}")


def _median(values):
    values = [v for v in values if v is not None]
    return statistics.median(values) if values else None


# ---------------------------------------------------------------------------
# pool (host CPU): measure the DPO training pool, so pairs can be labelled by executed work


def pool_programs(pid):
    """Every strong-correct program dpo.py could put in a pair for this problem, keyed by text sha256.

    Mirrors dpo.build_pairs: best-of candidates, refine rounds, and checked human programs."""
    run = Path(SETTINGS["run"])
    out = {}

    def strong(row):
        st = row.get("strong") or {}
        scored = row.get("strong_scored_program", st)
        return bool(row.get("passes_original_examples")) and bool(st.get("passes_generated")) and \
            bool(scored.get("passes_generated"))

    def add(text, source, row):
        if strong(row):
            out.setdefault(text_sha(text), {"text": text, "from": source, "static_status": row.get("status"),
                                            "weighted_count": row.get("weighted_count")})

    score_path = run / "scores" / f"{pid}.json"
    if score_path.exists():
        for row in load(score_path)["candidates"]:
            arm, draw = row.get("arm"), row.get("draw")
            path = (run / "greedy" / pid / "solution.cpp") if arm == "greedy" else \
                (run / "samples" / pid / f"sample-{draw}" / "solution.cpp")
            if path.exists():
                add(path.read_text(), f"{arm}-{draw}", row)
    for refine_dir in SETTINGS["refine_dirs"]:
        refine_dir = Path(refine_dir)
        items = load(refine_dir / "refine.json")["items"].get(pid, [])
        scores = refine_dir / "scores" / f"{pid}.json"
        if not items or not scores.exists():
            continue
        for item, row in zip(items, load(scores)["candidates"]):
            path = refine_dir / "cand" / pid / item["key"] / "solution.cpp"
            if path.exists():
                add(path.read_text(), f"refine-{item['key']}", row)
    human_path = Path(SETTINGS["humans_dir"]) / f"{pid}.json"
    if human_path.exists():
        for row in load(human_path)["candidates"]:
            root = Path(SETTINGS["min_humans"] if row["kind"] == "lowest_count" else SETTINGS["diff_humans"])
            path = root / f"Project_CodeNet/data/{pid}/C++/{row['submission_id']}.cpp"
            if path.exists():
                add(path.read_text(errors="replace"), f"human-{row['kind']}-{row['submission_id']}", row)
    return out


def pool_problem(pid):
    out = Path(SETTINGS["out"])
    target = out / SETTINGS.get("pool_name", "pool") / f"{pid}.json"
    if target.exists():
        return load(target)
    run = Path(SETTINGS["run"])
    record = {"problem_id": pid, "programs": {}}
    built = out / "tests" / pid / "result.json"
    if not built.exists():
        record["status"] = "missing_tests"
        save(target, record)
        return record
    tests_record = load(built)
    folder = out / "tests" / pid
    scales = sorted({t["scale"] for t in tests_record["tests"]})
    if len(scales) < 2:
        record["status"] = f"tests_{tests_record['status']}"
        save(target, record)
        return record
    counter = SETTINGS["counter"]
    with tempfile.TemporaryDirectory(prefix=f"pool-{pid}-") as tmp:
        work = Path(tmp)
        seed_bin = work / "seed"
        if compile_program(run / "seeds" / f"{pid}.cpp", seed_bin)["status"] != "compiled":
            record["status"] = "seed_compile_error"
            save(target, record)
            return record
        human_cap = {t["name"]: max(t["human_cpu_seconds"].values()) for t in tests_record["tests"]}
        reference = measure(seed_bin, tests_record["tests"], folder, work, counter, lambda t: CANDIDATE_CAP_SECONDS)
        usable = [t for t, row in zip(tests_record["tests"], reference) if row["status"] == "ok" and row["correct"]]
        reference = [row for row in reference if row["status"] == "ok" and row["correct"]]
        record["reference"] = reference
        if len({t["scale"] for t in usable}) < 2:
            record["status"] = "reference_fails_large_tests"
            save(target, record)
            return record
        ref_cpu = {row["name"]: row["cpu"] for row in reference}

        def allowed(test):
            base = max(ref_cpu.get(test["name"]) or 0, human_cap.get(test["name"]) or 0, 0.05)
            return min(CANDIDATE_CAP_SECONDS, max(2.0, 10 * base))

        for number, (digest, program) in enumerate(sorted(pool_programs(pid).items())):
            source = work / f"p{number}.cpp"
            source.write_text(program.pop("text"))
            binary = work / f"p{number}"
            if compile_program(source, binary)["status"] != "compiled":
                program["verdict"] = "not_rebuilt"
                record["programs"][digest] = program
                continue
            rows = measure(binary, usable, folder, work, counter, allowed)
            program["tests"] = rows
            program["cpu_ratio"], program["cpu_growth"] = compare(rows, reference, scales, "cpu")
            if counter != "none":
                program["instruction_ratio"], program["instruction_growth"] = compare(rows, reference, scales,
                                                                                      "instructions")
            program["verdict"] = verdict(rows, program, max(scales))
            record["programs"][digest] = program
    record["status"] = "scored"
    record["top_scale"] = max(scales)
    save(target, record)
    return record


def pool(args):
    out = Path(args.out).resolve()
    if len(args.runs) != 1:
        raise SystemExit("pool takes exactly one --runs (the scored training best-of run)")
    run = Path(args.runs[0]).resolve()
    with tempfile.TemporaryDirectory() as tmp:
        counter = detect_counter(args.counter, tmp)
    print(f"Executed-instruction counter: {counter}", flush=True)
    name = args.pool_name
    (out / name).mkdir(parents=True, exist_ok=True)
    settings = {"out": str(out), "counter": counter, "run": str(run), "pool_name": name,
                "refine_dirs": [str(Path(d).resolve()) for d in args.refine_dirs],
                "humans_dir": str(args.humans_dir), "min_humans": str(args.min_humans),
                "diff_humans": str(args.diff_humans)}
    save(out / name / "config.json", {**settings, "protocol": PROTOCOL, "growth_flag": GROWTH_FLAG})
    pids = run_problems(run)[args.shard::args.shards]
    with multiprocessing.Pool(args.workers, initializer=init_worker, initargs=(settings,)) as workers:
        for done, record in enumerate(workers.imap_unordered(pool_problem, pids), 1):
            verdicts = Counter(p.get("verdict") for p in record["programs"].values())
            print(f"[{done}/{len(pids)}] {record['problem_id']}: {record['status']} {dict(verdicts)}", flush=True)
    records = [load(p) for p in sorted((out / name).glob("p*.json"))]
    programs = [p for r in records for p in r["programs"].values()]
    ratios = [(p.get("instruction_ratio") or {}).get(str(max(SCALES))) for p in programs]
    report = {"problems": len(records), "problem_status": dict(Counter(r["status"] for r in records)),
              "programs": len(programs), "verdicts": dict(Counter(p.get("verdict") for p in programs)),
              "real_cut_2pct": sum(1 for r in ratios if r is not None and r < 0.98),
              "problems_with_real_cut": sum(any(((p.get("instruction_ratio") or {}).get(str(max(SCALES))) or 9) < 0.98
                                                for p in r["programs"].values()) for r in records)}
    save(out / ("pool_summary.json" if name == "pool" else f"{name}_summary.json"), report)
    print(json.dumps(report, indent=1), flush=True)


# ---------------------------------------------------------------------------
# profile (host CPU): execution-profile feedback for a refine round (bestof_tools/refine.py --profile)

PROFILE_COMPILE = ["g++", "-std=c++17", "-O3", "-g"]


def line_costs(callgrind_out, source_name):
    """Executed instructions per line of the program's own source (inclusive of non-inlined calls), and the total."""
    costs, total, fl, fi = Counter(), 0, None, None
    for raw in open(callgrind_out, errors="replace"):
        line = raw.rstrip("\n")
        if line.startswith(("summary:", "totals:")):
            total = max(total, int(line.split()[1]))
        elif line.startswith("fl="):
            fl = fi = line[3:]
        elif line.startswith(("fi=", "fe=")):
            fi = line[3:]
        elif line.startswith("fn="):
            fi = fl
        elif line[:1].isdigit():
            parts = line.split()
            if len(parts) >= 2 and (fi or "").endswith(source_name):
                costs[int(parts[0])] += int(parts[1])
    return costs, total


def profile_note(text, rows, scales, hot, total, own, timed_out, wrong, seconds):
    top = max(scales)
    if wrong:
        return ("It prints a wrong answer on a large valid input (near the maximum sizes). Fix the behavior on "
                "large inputs first, then make it do less work.")
    if timed_out:
        return (f"On a large valid input (near the maximum sizes) it did not finish within {seconds:g} seconds, "
                "so its work grows too fast with the input size. Use a better algorithm or data structure.")
    low = sum(r.get("instructions") or 0 for r in rows if r["scale"] == min(scales))
    high = sum(r.get("instructions") or 0 for r in rows if r["scale"] == top)
    lines = text.splitlines()
    parts = [f"Execution profile on large valid inputs: at the maximum sizes it executed {high:,} machine "
             f"instructions; at a quarter of the maximum sizes it executed {low:,}"]
    if low:
        growth = high / low
        shape = (" (faster than the input grows: likely quadratic or worse)" if growth > 6 else
                 " (roughly linear)" if growth <= 5 else "")
        parts[0] += f", so its work grew {growth:.1f}x for 4x larger inputs{shape}."
    else:
        parts[0] += "."
    shown = [(n, c) for n, c in hot.most_common(5) if total and c / total >= 0.01]
    if shown:
        parts.append("Lines that execute the most instructions (including the non-inlined functions they call):")
        for number, cost in shown:
            code = lines[number - 1].strip() if 0 < number <= len(lines) else "?"
            parts.append(f"  line {number} ({100 * cost / total:.0f}%): {code[:160]}")
    if total:
        parts.append(f"{100 * (1 - own / total):.0f}% of the instructions run inside library code "
                     "(input/output, containers, sorting, startup) or inlined library templates.")
    return "\n".join(parts)


def profile_problem(pid):
    out = Path(SETTINGS["out"])
    run = Path(SETTINGS["run"])
    target = out / f"profile-{run.name}" / f"{pid}.json"
    if target.exists():
        return load(target)
    record = {"problem_id": pid, "items": []}
    built = out / "tests" / pid / "result.json"
    score_path = run / "scores" / f"{pid}.json"
    if not built.exists() or not score_path.exists():
        record["status"] = "missing_inputs"
        save(target, record)
        return record
    tests_record = load(built)
    folder = out / "tests" / pid
    scales = sorted({t["scale"] for t in tests_record["tests"]})
    if len(scales) < 2:
        record["status"] = f"tests_{tests_record['status']}"
        save(target, record)
        return record

    def strong(row):
        st = row.get("strong") or {}
        scored = row.get("strong_scored_program", st)
        return bool(row.get("passes_original_examples")) and bool(st.get("passes_generated")) and \
            bool(scored.get("passes_generated"))

    answers, seen = [], set()
    for row in load(score_path)["candidates"]:
        arm, draw = row.get("arm"), row.get("draw")
        path = (run / "greedy" / pid / "solution.cpp") if arm == "greedy" else \
            (run / "samples" / pid / f"sample-{draw}" / "solution.cpp")
        if not strong(row) or not path.exists():
            continue
        text = path.read_text()
        if text in seen:
            continue
        seen.add(text)
        win = row.get("status") == "verified_improvement"
        answers.append((0 if win else 1, row.get("weighted_count") or 0, str(path.parent), text))
    answers.sort()
    answers = answers[:SETTINGS["per_problem"]]
    if not answers:
        record["status"] = "no_correct_answer"
        save(target, record)
        return record
    counter = SETTINGS["counter"]
    with tempfile.TemporaryDirectory(prefix=f"profile-{pid}-") as tmp:
        work = Path(tmp)
        seed_bin = work / "seed"
        if compile_program(run / "seeds" / f"{pid}.cpp", seed_bin)["status"] != "compiled":
            record["status"] = "seed_compile_error"
            save(target, record)
            return record
        reference = measure(seed_bin, tests_record["tests"], folder, work, counter, lambda t: CANDIDATE_CAP_SECONDS)
        usable = [t for t, row in zip(tests_record["tests"], reference) if row["status"] == "ok" and row["correct"]]
        # One input per scale keeps feedback simple; the first seed at each scale.
        picked = {}
        for t in usable:
            picked.setdefault(t["scale"], t)
        usable = [picked[k] for k in sorted(picked)]
        if len(usable) < 2:
            record["status"] = "reference_fails_large_tests"
            save(target, record)
            return record
        ref_cpu = {row["name"]: row["cpu"] for row in reference}
        for number, (_, _, parent, text) in enumerate(answers):
            source = work / f"a{number}.cpp"
            source.write_text(text)
            binary, debug = work / f"a{number}", work / f"a{number}-g"
            if compile_program(source, binary)["status"] != "compiled":
                continue
            seconds = min(CANDIDATE_CAP_SECONDS, max(2.0, 10 * max(ref_cpu.get(t["name"]) or 0.05 for t in usable)))
            rows = measure(binary, usable, folder, work, counter, lambda t: seconds)
            timed_out = any(r["status"] == "timeout" for r in rows)
            wrong = any(r["status"] == "ok" and not r.get("correct") for r in rows)
            hot, total, own = Counter(), 0, 0
            if not timed_out and not wrong and counter == "valgrind":
                proc = subprocess.run([*PROFILE_COMPILE, str(source), "-o", str(debug)], capture_output=True,
                                      timeout=120)
                if proc.returncode == 0:
                    out_file = work / f"cg-{number}.out"
                    top_test = usable[-1]
                    with open(folder / f"{top_test['name']}.in", "rb") as stdin:
                        try:
                            subprocess.run(["valgrind", "--tool=callgrind", f"--callgrind-out-file={out_file}",
                                            "--compress-pos=no", "--compress-strings=no", str(debug)],
                                           stdin=stdin, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL,
                                           timeout=COUNT_SECONDS)
                        except subprocess.TimeoutExpired:
                            pass
                    if out_file.exists():
                        hot, total = line_costs(out_file, source.name)
                        own = sum(hot.values())
            note = profile_note(text, rows, scales, hot, total, min(own, total), timed_out, wrong, seconds)
            record["items"].append({"parent": parent, "text_sha256": text_sha(text), "note": note,
                                    "rows": rows, "hot_lines": hot.most_common(5), "total": total})
    record["status"] = "profiled"
    save(target, record)
    return record


def profile(args):
    out = Path(args.out).resolve()
    if len(args.runs) != 1:
        raise SystemExit("profile takes exactly one --runs (the scored best-of run to refine)")
    with tempfile.TemporaryDirectory() as tmp:
        counter = detect_counter(args.counter, tmp)
    run = Path(args.runs[0]).resolve()
    (out / f"profile-{run.name}").mkdir(parents=True, exist_ok=True)
    settings = {"out": str(out), "counter": counter, "run": str(run), "per_problem": args.per_problem}
    save(out / f"profile-{run.name}" / "config.json", {**settings, "protocol": PROTOCOL})
    pids = run_problems(run)[args.shard::args.shards]
    with multiprocessing.Pool(args.workers, initializer=init_worker, initargs=(settings,)) as workers:
        for done, record in enumerate(workers.imap_unordered(profile_problem, pids), 1):
            print(f"[{done}/{len(pids)}] {record['problem_id']}: {record['status']} {len(record['items'])} items",
                  flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("phase", choices=("prepare", "generate", "build", "rescore", "summary", "pool", "profile"))
    parser.add_argument("--out", required=True, type=Path)
    parser.add_argument("--runs", nargs="*", default=[], type=Path)
    parser.add_argument("--dataset-root", type=Path)
    parser.add_argument("--humans", type=Path, help="difftest_humans folder")
    parser.add_argument("--difftest", type=Path, help="human-agreement build folder")
    parser.add_argument("--problems", help="comma-separated subset")
    parser.add_argument("--min-agree", type=int, default=3)
    parser.add_argument("--counter", default="auto", choices=("auto", "perf", "valgrind", "none"))
    parser.add_argument("--workers", type=int, default=max(1, len(os.sched_getaffinity(0))))
    parser.add_argument("--tensor-parallel", type=int, default=2)
    parser.add_argument("--batch", type=int, default=32)
    parser.add_argument("--attempt-seeds", type=int, nargs="+", default=[42, 73, 101])
    parser.add_argument("--shard", type=int, default=0)
    parser.add_argument("--shards", type=int, default=1)
    parser.add_argument("--per-problem", type=int, default=4, help="profile: answers per problem")
    parser.add_argument("--refine-dirs", nargs="*", default=[], type=Path, help="pool: scored refine rounds")
    parser.add_argument("--humans-dir", type=Path, help="pool: dpo.py humans/ checks for the run's problems")
    parser.add_argument("--pool-name", default="pool", help="pool: output subfolder (one per measured run)")
    parser.add_argument("--min-humans", type=Path, help="pool: extracted dpo_humans folder")
    parser.add_argument("--diff-humans", type=Path, help="pool: extracted difftest_humans folder")
    args = parser.parse_args()
    {"prepare": prepare, "generate": generate, "build": build, "rescore": rescore, "summary": summary,
     "pool": pool, "profile": profile}[args.phase](args)


if __name__ == "__main__":
    main()
