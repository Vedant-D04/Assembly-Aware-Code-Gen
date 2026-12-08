#!/usr/bin/env python3
"""Stronger correctness tests from agreeing accepted human solutions.

Three phases, standard library only (host Python 3.9+, no GPU):

select   On the Mac. Pick up to K accepted CodeNet C++ submissions per training and
         validation problem (never evaluation) and pack them with a manifest.
build    On an NYU CPU node, outside Singularity. Compile those humans, keep the ones
         that pass every original example, mutate the original example inputs, and keep
         a mutated input only when at least --min-agree humans all run cleanly and print
         the same output. That shared output becomes the expected output.
rescore  On an NYU CPU node. Run saved candidate programs on the original examples plus
         the kept tests and report which original-example passes fail the new tests.

Agreement between independent accepted solutions is the oracle. Inputs that break a
problem's constraints usually make humans disagree, crash or time out, so they are
dropped. Problems with several valid answers (special judges) produce no agreement and
therefore no generated tests; they are reported, not guessed.
"""

import argparse
import hashlib
import json
import math
import multiprocessing
import os
import random
import re
import resource
import shutil
import signal
import subprocess
import sys
import tempfile
import time
import zipfile
from collections import Counter
from pathlib import Path

PROTOCOL = "human_agreement_v1"
COMPILE = ["g++", "-std=c++17", "-O3"]
OUTPUT_CAP = 1_000_000
MAX_RUN_SECONDS = 2.0
SPLITS = ("training", "validation")


# ---------------------------------------------------------------------------
# Shared helpers


def sha(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def text_sha(text):
    return hashlib.sha256(text.encode()).hexdigest()


def load(path):
    return json.loads(Path(path).read_text())


def save(path, value):
    path = Path(path)
    temp = path.with_name(path.name + ".tmp")
    temp.write_text(json.dumps(value, indent=2, sort_keys=True) + "\n")
    temp.replace(path)


def normalise(text):
    return "\n".join(line.rstrip() for line in text.strip().splitlines())


FLOATISH = re.compile(r"^[+-]?(?:\d+\.\d*|\.\d+|\d+(?:\.\d*)?[eE][+-]?\d+)$")


def same_output(a, b, tolerance=1e-6):
    """Exact after whitespace normalisation, else token-wise with float tolerance."""
    a, b = normalise(a), normalise(b)
    if a == b:
        return True
    ta, tb = a.split(), b.split()
    if len(ta) != len(tb):
        return False
    for x, y in zip(ta, tb):
        if x == y:
            continue
        if not (FLOATISH.match(x) or FLOATISH.match(y)):
            return False
        try:
            fx, fy = float(x), float(y)
        except ValueError:
            return False
        if not (math.isfinite(fx) and math.isfinite(fy)):
            return False
        if abs(fx - fy) > tolerance * max(1.0, abs(fx), abs(fy)):
            return False
    return True


def compile_program(source, binary):
    try:
        proc = subprocess.run([*COMPILE, str(source), "-o", str(binary)],
                              capture_output=True, text=True, timeout=120)
    except subprocess.TimeoutExpired:
        return {"status": "compile_timeout"}
    if proc.returncode:
        return {"status": "compile_error", "error": proc.stderr[-1500:]}
    return {"status": "compiled"}


def run_program(binary, input_text, work, timeout, memory_mb):
    """Run once with CPU, memory and output limits. Returns (status, stdout)."""
    def limits():
        cpu = max(1, math.ceil(timeout))
        resource.setrlimit(resource.RLIMIT_CPU, (cpu, cpu + 1))
        resource.setrlimit(resource.RLIMIT_AS, (memory_mb * 1024 ** 2,) * 2)
        resource.setrlimit(resource.RLIMIT_FSIZE, (OUTPUT_CAP, OUTPUT_CAP))
        resource.setrlimit(resource.RLIMIT_CORE, (0, 0))

    stdin_path, stdout_path = work / "stdin.txt", work / "stdout.txt"
    stdin_path.write_text(input_text)
    with stdin_path.open("rb") as stdin, stdout_path.open("wb") as stdout:
        proc = subprocess.Popen([str(binary)], stdin=stdin, stdout=stdout, stderr=subprocess.DEVNULL,
                                cwd=work, preexec_fn=limits, start_new_session=True)
        try:
            proc.wait(timeout=timeout + 0.5)
        except subprocess.TimeoutExpired:
            os.killpg(proc.pid, signal.SIGKILL)
            proc.wait()
            return "timeout", ""
    if proc.returncode:
        return "runtime_error", ""
    output = stdout_path.read_text(errors="replace")
    if len(output) >= OUTPUT_CAP:
        return "output_limit", ""
    return "ok", output


def problem_limits(row):
    timeout = min(MAX_RUN_SECONDS, float(row.get("time_limit") or 2000) / 1000)
    memory_mb = max(256, math.ceil(float(row.get("memory_limit") or 262144) / 1024))
    return timeout, memory_mb


def safe_join(root, relative):
    path = Path(relative)
    if path.is_absolute() or ".." in path.parts:
        raise ValueError(f"Unsafe relative path: {relative}")
    resolved = (Path(root) / path).resolve()
    resolved.relative_to(Path(root).resolve())
    return resolved


def problem_id_from(path):
    for part in reversed(Path(path).parts):
        if re.fullmatch(r"p\d{5}", part):
            return part
        match = re.fullmatch(r"(p\d{5})\.cpp", part)
        if match:
            return match.group(1)
    return None


# ---------------------------------------------------------------------------
# select (Mac)


def read_split_ids(splits_dir):
    ids = {}
    for split in ("training", "validation", "evaluation"):
        path = Path(splits_dir) / f"{split}_ids.txt"
        ids[split] = set(path.read_text().split())
    if ids["training"] & ids["validation"] or ids["training"] & ids["evaluation"] \
            or ids["validation"] & ids["evaluation"]:
        raise ValueError("Split ID lists overlap")
    return ids


def select(args):
    ids = read_split_ids(args.splits_dir)
    wanted = {pid: split for split in SPLITS for pid in ids[split]}
    pools = {pid: [] for pid in wanted}
    with open(args.manifest) as handle:
        for line in handle:
            if not line.strip():
                continue
            row = json.loads(line)
            pid = row["problem_id"]
            if pid in pools and int(row.get("code_size") or 0) <= args.max_code_size \
                    and "/C++/" in row["source_path"]:
                pools[pid].append(row)
    output = Path(args.output)
    if output.exists():
        raise SystemExit(f"Refusing to overwrite {output}")
    manifest = {"protocol": PROTOCOL, "seed": args.seed, "per_problem": args.per_problem,
                "max_code_size": args.max_code_size, "accepted_manifest_sha256": sha(args.manifest),
                "evaluation_split_excluded": True, "problems": {}}
    missing = []
    with zipfile.ZipFile(output, "w", zipfile.ZIP_DEFLATED) as archive:
        for pid in sorted(pools):
            rows = sorted(pools[pid], key=lambda r: r["submission_id"])
            random.Random(f"{args.seed}:{pid}").shuffle(rows)
            chosen = []
            for row in rows:
                source = safe_join(args.codenet_root, row["source_path"])
                if not source.is_file():
                    continue
                data = source.read_bytes()
                arcname = f"difftest_humans/Project_CodeNet/data/{pid}/C++/{row['submission_id']}.cpp"
                archive.writestr(arcname, data)
                chosen.append({"submission_id": row["submission_id"],
                               "sha256": hashlib.sha256(data).hexdigest(), "code_size": len(data)})
                if len(chosen) == args.per_problem:
                    break
            if len(chosen) < 3:
                missing.append(pid)
            manifest["problems"][pid] = {"split": wanted[pid], "humans": chosen}
        archive.writestr("difftest_humans/humans.json", json.dumps(manifest, indent=2, sort_keys=True) + "\n")
    counts = Counter(len(p["humans"]) for p in manifest["problems"].values())
    print(f"Packed {sum(k * v for k, v in counts.items())} sources for {len(pools)} problems into {output}")
    print(f"Humans per problem: {dict(sorted(counts.items()))}; fewer than 3: {len(missing)}")
    print(f"SHA-256 {sha(output)}")


# ---------------------------------------------------------------------------
# Input mutation

INTEGER = re.compile(r"^-?\d+$")
DECIMAL = re.compile(r"^-?\d+\.\d+$")


def structural_values(lines, i):
    """Integer values on line i that probably describe input shape: how many lines follow,
    or how many tokens or characters the next line has."""
    values = {len(lines) - i - 1}
    if i + 1 < len(lines):
        values.add(len(lines[i + 1].split()))
        values.add(len(lines[i + 1].strip()))
    return values


PIECE = re.compile(r"-?\d+\.\d+|-?\d+|[A-Za-z]+|[^\sA-Za-z0-9]+")


def pieces_of(line):
    """Split a line into numbers, letter runs and symbol runs, in order."""
    return PIECE.findall(line)


def position_ranges(examples):
    """Observed integer range per (line, piece index) across the examples."""
    ranges = {}
    for text in examples:
        for i, line in enumerate(text.splitlines()):
            for j, piece in enumerate(pieces_of(line)):
                if INTEGER.match(piece) and len(piece) < 19:
                    value = int(piece)
                    lo, hi = ranges.get((i, j), (value, value))
                    ranges[(i, j)] = (min(lo, value), max(hi, value))
    return ranges


def mutate_integer(value, rng, observed, small=False):
    lo, hi = observed if observed else (min(value, 0), max(value, 1))
    if small:
        floor = (1 if lo >= 1 else 0) if value >= 0 else lo
        return rng.randint(floor, floor + 12)
    choice = rng.random()
    if choice < 0.3:
        new = value + rng.choice((-1, 1))
    elif choice < 0.55:
        new = value + rng.randint(-10, 10)
    elif choice < 0.8:
        new = rng.randint(min(lo, value), max(hi, value, lo + 1))
    elif choice < 0.9:
        new = rng.choice((0, 1, lo, hi))
    else:
        new = value * 2 if value else 2
    if value >= 0 and lo >= 0:
        new = max(new, 1 if lo >= 1 else 0)  # stay above the smallest value the examples use
    return new


def mutate_word(token, rng, alphabet):
    chars = list(token)
    if len(chars) > 1 and rng.random() < 0.3:
        a, b = rng.sample(range(len(chars)), 2)
        chars[a], chars[b] = chars[b], chars[a]
        return "".join(chars)
    for k, ch in enumerate(chars):
        if rng.random() < 0.3:
            pool = [c for c in alphabet if (c.isdigit(), c.isalpha() and c.islower(), c.isalpha() and c.isupper())
                    == (ch.isdigit(), ch.isalpha() and ch.islower(), ch.isalpha() and ch.isupper())]
            if pool:
                chars[k] = rng.choice(pool)
    return "".join(chars)


def mutate_piece(piece, rng, observed, protected, alphabet, small=False):
    if INTEGER.match(piece) and len(piece) < 19:
        value = int(piece)
        return piece if value in protected else str(mutate_integer(value, rng, observed, small))
    if DECIMAL.match(piece):
        places = len(piece.split(".")[1])
        value = float(piece) * rng.choice((0.5, 0.9, 1.1, 2.0)) + rng.choice((-1, 0, 1))
        if not piece.startswith("-"):
            value = max(value, 0.0)
        return f"{value:.{places}f}"
    if piece.isalpha():
        return mutate_word(piece, rng, alphabet)
    if len(piece) >= 2 and len(set(piece)) >= 2:
        return mutate_word(piece, rng, alphabet)  # grid-like symbol runs such as "#..#"
    return piece  # separators stay


def mutate(text, rng, ranges, alphabet):
    lines = text.splitlines()
    keep_first_line = len(lines) > 1 and rng.random() < 0.5
    rate = rng.choice((0.15, 0.35, 0.7, 1.0))
    small = rng.random() < 0.3  # boundary mode: mutated integers become small values
    out_lines = []
    for i, line in enumerate(lines):
        if keep_first_line and i == 0:
            out_lines.append(line)
            continue
        rebuilt, position, column = [], 0, 0
        for match in PIECE.finditer(line):
            rebuilt.append(line[position:match.start()])
            piece = match.group(0)
            if rng.random() < rate:
                piece = mutate_piece(piece, rng, ranges.get((i, column)), structural_values(lines, i), alphabet, small)
            rebuilt.append(piece)
            position = match.end()
            column += 1
        rebuilt.append(line[position:])
        out_lines.append("".join(rebuilt))
    return "\n".join(out_lines) + "\n"


def candidate_inputs(examples, count, rng):
    ranges = position_ranges(examples)
    alphabet = sorted({c for text in examples for c in text if not c.isspace()})
    seen = {normalise(text) for text in examples}
    result = []
    attempts = 0
    while len(result) < count and attempts < count * 20:
        attempts += 1
        text = mutate(rng.choice(examples), rng, ranges, alphabet)
        key = normalise(text)
        if key and key not in seen:
            seen.add(key)
            result.append(text)
    return result


# ---------------------------------------------------------------------------
# build (NYU CPU)


def load_index(dataset_root):
    path = Path(dataset_root) / "data/dataset_audit_nyu/original_sample_index.jsonl"
    rows = [json.loads(line) for line in path.read_text().splitlines() if line.strip()]
    return {row["problem_id"]: row for row in rows}


def original_cases(pid, row, dataset_root, suite, suite_root):
    """Audited original examples when the suite has them, else the native sample."""
    if suite is not None:
        entry = suite["problems"].get(pid)
        if entry is None or entry.get("status") != "ready":
            return None, "suite_not_ready"
        cases = []
        for case in entry["cases"]:
            input_path = safe_join(suite_root, case["input_path"])
            output_path = safe_join(suite_root, case["output_path"])
            if sha(input_path) != case["input_sha256"] or sha(output_path) != case["output_sha256"]:
                raise ValueError(f"Original example changed after audit: {pid}")
            cases.append({"name": f"original-{case['number']}", "input": input_path.read_text(),
                          "output": output_path.read_text()})
        return cases, "audited_suite"
    try:
        from original_example_suite import extract_examples
        examples = extract_examples(row["problem_statement"])
        return [{"name": f"original-{e['number']}", "input": e["input"], "output": e["output"]}
                for e in examples], "statement_extraction_unaudited"
    except (ImportError, ValueError):
        native = row["original_sample"]
        return [{"name": "original-1",
                 "input": safe_join(dataset_root, native["input_path"]).read_text(),
                 "output": safe_join(dataset_root, native["output_path"]).read_text()}], "native_sample_only"


SETTINGS = {}


def init_worker(settings):
    SETTINGS.update(settings)


def build_one(pid):
    settings = SETTINGS
    out_dir = Path(settings["output"]) / "problems" / pid
    result_path = out_dir / "result.json"
    if result_path.is_file():
        return load(result_path)
    started = time.time()
    humans_root = Path(settings["humans"])
    row = settings["index"][pid]
    timeout, memory_mb = problem_limits(row)
    suite = settings["suite"]
    cases, case_source = original_cases(pid, row, settings["dataset_root"], suite, settings["suite_root"])
    record = {"problem_id": pid, "split": settings["humans_manifest"][pid]["split"],
              "case_source": case_source, "timeout_s": timeout, "memory_mb": memory_mb}
    if cases is None:
        record.update(status=case_source, tests=[])
        return finish(out_dir, result_path, record, started)
    with tempfile.TemporaryDirectory(prefix=f"difftest-{pid}-") as tmp:
        work = Path(tmp)
        binaries, humans = [], []
        for human in settings["humans_manifest"][pid]["humans"]:
            sid = human["submission_id"]
            source = safe_join(humans_root, f"Project_CodeNet/data/{pid}/C++/{sid}.cpp")
            entry = {"submission_id": sid}
            if sha(source) != human["sha256"]:
                raise ValueError(f"Human source changed: {pid}/{sid}")
            binary = work / sid
            compiled = compile_program(source, binary)
            entry["compile"] = compiled["status"]
            if compiled["status"] == "compiled":
                failures = []
                for case in cases:
                    status, output = run_program(binary, case["input"], work, timeout, memory_mb)
                    if status != "ok" or not same_output(output, case["output"]):
                        failures.append(case["name"])
                entry["original_failures"] = failures
                if not failures:
                    binaries.append(binary)
            humans.append(entry)
        record["humans"] = humans
        record["agreeing_humans"] = len(binaries)
        if len(binaries) < settings["min_agree"]:
            record.update(status="insufficient_humans", tests=[])
            return finish(out_dir, result_path, record, started)
        rng = random.Random(f"{settings['seed']}:{pid}")
        inputs = candidate_inputs([c["input"] for c in cases], settings["mutations"], rng)
        rejected = Counter()
        tests = []
        out_dir.mkdir(parents=True, exist_ok=True)
        for number, text in enumerate(inputs, 1):
            outputs, verdict = [], None
            for binary in binaries:
                status, output = run_program(binary, text, work, timeout, memory_mb)
                if status != "ok":
                    verdict = f"human_{status}"
                    break
                if outputs and not same_output(outputs[0], output):
                    verdict = "humans_disagree"
                    break
                outputs.append(output)
            if verdict is None and not normalise(outputs[0]):
                verdict = "empty_output"
            if verdict:
                rejected[verdict] += 1
                continue
            name = f"generated-{number:03d}"
            (out_dir / f"{name}.in").write_text(text)
            (out_dir / f"{name}.out").write_text(outputs[0])
            tests.append({"name": name, "input_path": f"problems/{pid}/{name}.in",
                          "output_path": f"problems/{pid}/{name}.out",
                          "input_sha256": text_sha(text), "output_sha256": text_sha(outputs[0])})
        for case in cases:
            (out_dir / f"{case['name']}.in").write_text(case["input"])
            (out_dir / f"{case['name']}.out").write_text(case["output"])
        record["originals"] = [{"name": c["name"], "input_path": f"problems/{pid}/{c['name']}.in",
                                "output_path": f"problems/{pid}/{c['name']}.out"} for c in cases]
        record["tests"] = tests
        record["candidate_inputs"] = len(inputs)
        record["rejected"] = dict(rejected)
        record["status"] = "ready" if tests else "no_agreed_inputs"
    return finish(out_dir, result_path, record, started)


def finish(out_dir, result_path, record, started):
    out_dir.mkdir(parents=True, exist_ok=True)
    record["seconds"] = round(time.time() - started, 1)
    save(result_path, record)
    return record


def build(args):
    humans_root = Path(args.humans).resolve()
    humans_file = humans_root / "humans.json"
    humans_manifest = load(humans_file)
    if humans_manifest.get("protocol") != PROTOCOL:
        raise SystemExit("Unexpected humans manifest")
    index = load_index(args.dataset_root)
    suite, suite_root = None, None
    if args.example_suite:
        suite = load(args.example_suite)
        if suite.get("protocol") != "all_original_examples_v2" or not suite.get("human_checks_complete"):
            raise SystemExit("Need the completed all_original_examples_v2 suite")
        suite_root = Path(args.example_suite).resolve().parent
    pids = sorted(p for p, v in humans_manifest["problems"].items() if v["split"] in SPLITS)
    if args.problems:
        subset = set(args.problems.split(","))
        pids = [p for p in pids if p in subset]
    if args.limit:
        pids = pids[:args.limit]
    output = Path(args.output).resolve()
    (output / "problems").mkdir(parents=True, exist_ok=True)
    compiler = subprocess.run(["g++", "--version"], capture_output=True, text=True, check=True).stdout.splitlines()[0]
    config = {"protocol": PROTOCOL, "compiler": compiler, "compile_flags": COMPILE[1:],
              "mutations_per_problem": args.mutations, "min_agree": args.min_agree, "seed": args.seed,
              "humans_manifest_sha256": sha(humans_file), "example_suite": str(args.example_suite or ""),
              "example_suite_sha256": sha(args.example_suite) if args.example_suite else None,
              "output_comparison": "whitespace-normalised, float tokens within 1e-6 relative",
              "max_run_seconds": MAX_RUN_SECONDS}
    config_path = output / "config.json"
    if config_path.is_file() and load(config_path) != config:
        raise SystemExit("Output directory holds a build with different settings; use a new --output")
    save(config_path, config)
    settings = {"output": str(output), "humans": str(humans_root), "index": index, "suite": suite,
                "suite_root": suite_root, "dataset_root": str(Path(args.dataset_root).resolve()),
                "humans_manifest": humans_manifest["problems"], "min_agree": args.min_agree,
                "mutations": args.mutations, "seed": args.seed}
    print(f"Building tests for {len(pids)} problems with {args.workers} workers -> {output}", flush=True)
    records = {}
    with multiprocessing.Pool(args.workers, initializer=init_worker, initargs=(settings,)) as pool:
        for done, record in enumerate(pool.imap_unordered(build_one, pids), 1):
            records[record["problem_id"]] = record
            if done % 25 == 0 or done == len(pids):
                print(f"[{done}/{len(pids)}] last {record['problem_id']}: {record['status']}, "
                      f"{len(record.get('tests', []))} tests", flush=True)
    summarise_build(output, config, records)


def summarise_build(output, config, records):
    statuses = Counter(r["status"] for r in records.values())
    by_split = {}
    for split in SPLITS:
        rows = [r for r in records.values() if r["split"] == split]
        counts = sorted(len(r.get("tests", [])) for r in rows if r["status"] == "ready")
        by_split[split] = {"problems": len(rows), "ready": len(counts),
                           "median_tests": counts[len(counts) // 2] if counts else 0}
    rejected = Counter()
    for r in records.values():
        rejected.update(r.get("rejected", {}))
    manifest = {**config, "status_counts": dict(statuses), "by_split": by_split,
                "rejected_inputs": dict(rejected),
                "problems": {pid: {k: r.get(k) for k in ("split", "status", "case_source", "agreeing_humans",
                                                          "originals", "tests", "timeout_s", "memory_mb")}
                             for pid, r in sorted(records.items())}}
    save(output / "manifest.json", manifest)
    print(json.dumps({"status_counts": dict(statuses), "by_split": by_split,
                      "rejected_inputs": dict(rejected)}, indent=2), flush=True)
    print(f"Saved {output / 'manifest.json'}", flush=True)


# ---------------------------------------------------------------------------
# rescore (NYU CPU)


def check_program(source, entry, tests_root, work, skip=frozenset()):
    """Run one program on the originals and the generated tests, leaving out tests named in skip."""
    binary = work / "candidate"
    if binary.exists():
        binary.unlink()
    compiled = compile_program(source, binary)
    if compiled["status"] != "compiled":
        return {"status": compiled["status"]}
    timeout, memory_mb = entry["timeout_s"], entry["memory_mb"]
    generated = [case for case in entry["tests"] if case["name"] not in skip]
    result = {"status": "compiled", "original_total": len(entry["originals"]), "original_passed": 0,
              "generated_total": len(generated), "generated_passed": 0,
              "generated_excluded": len(entry["tests"]) - len(generated),
              "first_failure": None, "failed_tests": []}
    for kind, cases in (("original", entry["originals"]), ("generated", generated)):
        for case in cases:
            text = safe_join(tests_root, case["input_path"]).read_text()
            expected = safe_join(tests_root, case["output_path"]).read_text()
            status, output = run_program(binary, text, work, timeout, memory_mb)
            if status == "ok" and same_output(output, expected):
                result[f"{kind}_passed"] += 1
                continue
            result["failed_tests"].append(case["name"])
            if result["first_failure"] is None:
                result["first_failure"] = {"test": case["name"], "status": status,
                                           "input_excerpt": text[:400], "expected_excerpt": expected[:400],
                                           "actual_excerpt": output[:400]}
    result["passes_originals"] = result["original_passed"] == result["original_total"]
    result["passes_generated"] = result["generated_passed"] == result["generated_total"]
    return result


def prior_status(prior, pid, source):
    """Earlier verdict for this candidate from reward_calibration.json or greedy_comparison.json."""
    table = prior.get("problems")
    if not isinstance(table, dict):
        table = prior.get("greedy_results")
    if not isinstance(table, dict):
        return None
    attempts = table.get(pid)
    draw = re.search(r"sample-(\d+)", str(source))
    if isinstance(attempts, list) and draw and int(draw.group(1)) <= len(attempts):
        return attempts[int(draw.group(1)) - 1].get("status")
    if isinstance(attempts, dict):
        return attempts.get("status")
    return None


def rescore(args):
    tests_root = Path(args.tests).resolve()
    manifest = load(tests_root / "manifest.json")
    root = Path(args.candidates).resolve()
    seeds_dir = Path(args.seeds).resolve() if args.seeds else None
    # Seeds run first: a generated test the problem's own seed fails is left out for that
    # problem's candidates, because a rewrite is judged against the program it rewrites.
    seed_sources = sorted(seeds_dir.glob("p*.cpp")) if seeds_dir else []
    candidate_sources = sorted(p for p in root.glob(args.glob) if p.is_file())
    prior = load(args.prior) if args.prior else None
    rows, skipped, seed_failures = [], Counter(), {}
    with tempfile.TemporaryDirectory(prefix="difftest-rescore-") as tmp:
        work = Path(tmp)
        for role, sources in (("seed", seed_sources), ("candidate", candidate_sources)):
            for source in sources:
                pid = problem_id_from(source.relative_to(root) if root in source.parents else source.name)
                entry = manifest["problems"].get(pid) if pid else None
                if entry is None or entry["status"] != "ready":
                    skipped[entry["status"] if entry else "no_tests_for_problem"] += 1
                    continue
                if role == "candidate" and seeds_dir and pid not in seed_failures:
                    skipped["no_seed_for_problem"] += 1
                    continue
                skip = frozenset()
                if role == "candidate" and not args.keep_seed_failures:
                    skip = frozenset(seed_failures.get(pid, ()))
                result = check_program(source, entry, tests_root, work, skip)
                result.update(problem_id=pid, path=str(source), role=role)
                if role == "seed":
                    seed_failures[pid] = [t for t in result.get("failed_tests", []) if t.startswith("generated-")]
                if prior and role == "candidate":
                    result["prior_status"] = prior_status(prior, pid, source)
                rows.append(result)
                print(f"{pid} {role} {source.name}: originals "
                      f"{result.get('original_passed', 0)}/{result.get('original_total', 0)}, generated "
                      f"{result.get('generated_passed', 0)}/{result.get('generated_total', 0)}"
                      f" (excluded {result.get('generated_excluded', 0)})", flush=True)
    candidates = [r for r in rows if r["role"] == "candidate"]
    seeds = [r for r in rows if r["role"] == "seed"]
    summary = {
        "candidates_checked": len(candidates),
        "compiled": sum(r["status"] == "compiled" for r in candidates),
        "pass_originals": sum(r.get("passes_originals", False) for r in candidates),
        "pass_originals_and_generated": sum(r.get("passes_originals", False) and r.get("passes_generated", False)
                                            for r in candidates),
        "false_passes_original_only": sum(r.get("passes_originals", False) and not r.get("passes_generated", False)
                                          for r in candidates),
        "prior_verified_wins": sum(r.get("prior_status") == "verified_improvement" for r in candidates),
        "prior_verified_wins_failing_generated": sorted(
            r["path"] for r in candidates
            if r.get("prior_status") == "verified_improvement" and not r.get("passes_generated", False)),
        "seeds_checked": len(seeds),
        "seeds_failing_generated": {r["problem_id"]: len(r.get("failed_tests", [])) for r in seeds
                                    if not r.get("passes_generated", False)},
        "generated_tests_excluded_for_candidates": sum(r.get("generated_excluded", 0) for r in candidates),
        "skipped": dict(skipped),
    }
    report = {"tests_manifest_sha256": sha(tests_root / "manifest.json"), "candidates_root": str(root),
              "glob": args.glob, "summary": summary, "results": rows}
    save(args.output, report)
    print(json.dumps(summary, indent=2), flush=True)
    print(f"Saved {args.output}", flush=True)


# ---------------------------------------------------------------------------


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest="phase", required=True)

    p = sub.add_parser("select", help="Mac: pack extra accepted human solutions")
    p.add_argument("--manifest", required=True, help="data/accepted_manifest.jsonl")
    p.add_argument("--codenet-root", required=True, help="Folder that source_path entries are relative to")
    p.add_argument("--splits-dir", required=True, help="Folder with training/validation/evaluation_ids.txt")
    p.add_argument("--per-problem", type=int, default=6)
    p.add_argument("--max-code-size", type=int, default=20000)
    p.add_argument("--seed", type=int, default=42)
    p.add_argument("--output", required=True)

    p = sub.add_parser("build", help="NYU CPU: generate tests that agreeing humans certify")
    p.add_argument("--humans", required=True, help="Extracted difftest_humans folder")
    p.add_argument("--dataset-root", required=True, help="grpo_inputs")
    p.add_argument("--example-suite", help="original-examples-v2/manifest.json (recommended)")
    p.add_argument("--output", required=True)
    p.add_argument("--mutations", type=int, default=150)
    p.add_argument("--min-agree", type=int, default=3)
    p.add_argument("--seed", type=int, default=42)
    p.add_argument("--workers", type=int, default=max(1, (os.cpu_count() or 2) - 1))
    p.add_argument("--problems", help="Comma-separated subset")
    p.add_argument("--limit", type=int, default=0)

    p = sub.add_parser("rescore", help="NYU CPU: rerun saved programs on the stronger tests")
    p.add_argument("--tests", required=True, help="Build output folder")
    p.add_argument("--candidates", required=True, help="Folder holding saved candidate programs")
    p.add_argument("--glob", default="**/solution.cpp", help="Pattern under --candidates; the path must name pXXXXX")
    p.add_argument("--seeds", help="Optional folder of pXXXXX.cpp seeds to check as a sanity control")
    p.add_argument("--keep-seed-failures", action="store_true",
                   help="Keep generated tests that the seed itself fails (default: leave them out for that problem)")
    p.add_argument("--prior", help="Optional earlier verdicts, e.g. reward_calibration.json or a greedy result map")
    p.add_argument("--output", required=True)

    args = parser.parse_args()
    {"select": select, "build": build, "rescore": rescore}[args.phase](args)


if __name__ == "__main__":
    main()
