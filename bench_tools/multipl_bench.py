#!/usr/bin/env python3
"""Easier external benchmark: MultiPL-E HumanEval-C++ (161) and MBPP-C++ (397), base vs trained.

Correctness uses each problem's own MultiPL-E asserts. Efficiency uses large inputs: GPT-OSS-120B writes one stress
driver per problem (a main() that builds large inputs with a fixed seed, calls the function, and prints a checksum),
and the executed instructions spent inside the function are counted with valgrind callgrind.

prepare   Host. Write config.json: datasets and arms (NAME:ADAPTER:PROMPT; ADAPTER "none" is the base model,
          PROMPT is plain or efficient). Arms whose adapter does not exist yet are skipped and listed.
generate  GPU, vLLM image. For every arm: one greedy answer and 8 samples (temperature 0.7, top-p 0.95) per problem.
drivers   GPU, vLLM image. GPT-OSS-120B writes the stress drivers.
score     Host CPU. Per problem: build every distinct answer with the MultiPL-E tests and the driver in one binary;
          answers that pass the tests run the driver at SCALE 0.25 and 1.0. The large-input oracle is the output
          that most passing answers print (at least 2 distinct answers, and a strict majority). Answers that agree
          get their executed instructions at SCALE 1.0, counted only inside the target function (the driver calls
          it through a volatile pointer, so it is never inlined; input building is not counted).
summary   Host. Per arm: tests passed (greedy, any of 8), correct on large inputs, and, on problems where the arm
          and the reference arm are both correct on large inputs, the ratio of executed instructions to the
          reference's greedy answer (median, real wins < 0.98, >= 10% and >= 50% cuts, losses > 1.02).
"""

import argparse
import hashlib
import json
import multiprocessing
import os
import re
import shutil
import statistics
import subprocess
import sys
import tempfile
import time
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
PROJECT = HERE.parent
sys.path.insert(0, str(PROJECT / "scaletest_tools"))
sys.path.insert(0, str(PROJECT / "difftest_tools"))

PROTOCOL = "multipl_bench_v1"
DATASETS = ("humaneval-cpp", "mbpp-cpp")
QWEN = "Qwen/Qwen2.5-Coder-14B-Instruct"
QWEN_REVISION = "aedcc2d42b622764e023cf882b6652e646b95671"
TEACHER = "openai/gpt-oss-120b"
DRAWS = 8
TEMPERATURE = 0.7
TOP_P = 0.95
MAX_TOKENS = 2048
DRIVER_TOKENS = 8192
SCALES = [0.25, 1.0]
TEST_SECONDS = 10
DRIVER_SECONDS = 10
COUNT_SECONDS = 600
COMPILE = ["g++", "-std=c++17", "-O3"]

PLAIN = ("Complete the following C++17 function. Return the complete function, with any #include lines and helper "
         "functions it needs, in one cpp code block. Do not write a main function.\n\n")
EFFICIENT = ("Complete the following C++17 function. Write the most efficient correct implementation you can: it will "
             "be judged on how many instructions it executes on large inputs, and it must stay correct. Avoid "
             "unnecessary containers, copies and work. Return the complete function, with any #include lines and "
             "helper functions it needs, in one cpp code block. Do not write a main function.\n\n")
PROMPTS = {"plain": PLAIN, "efficient": EFFICIENT}

DRIVER_PROMPT = """You write stress-test drivers for C++ functions.

Below is a C++17 function signature with its description, followed by the example tests that call it. Write the rest
of a C++17 program: an `int main(int argc, char** argv)` (and any helpers you need) that is compiled after the
function's definition. Do not define or redeclare the function itself; call it by its name.

- Read SCALE = atof(argv[1]), a number in (0, 1].
- Build the inputs with std::mt19937_64 seeded with 12345, so that every run is identical.
- The inputs must satisfy everything the description and the examples imply (value ranges, signs, non-empty,
  sorted, distinct, valid formats, no overflow of the return type). When in doubt, stay close to the kind and the
  range of the example inputs.
- Make the work large: at SCALE = 1 a straightforward correct implementation should run for about 0.1 to 0.3
  seconds at -O3. Grow the input sizes (vector or string lengths, number of calls, or magnitudes when the cost depends
  on them) in proportion to SCALE. Keep memory under 512 MB.
- Fold every result into one 64-bit checksum (hash each element of containers, and the bits of floating point
  results rounded to 6 decimal places), so no call can be skipped. Print the checksum and the number of calls on one
  line, and nothing else.
- Use only the standard library; #include <bits/stdc++.h> is fine.

Reply with only the code, in one ```cpp code block.

Function:
```cpp
{prompt}
```

Example tests:
```cpp
{tests}
```
"""


def sha_text(text):
    return hashlib.sha256(text.encode()).hexdigest()


def load(path):
    return json.loads(Path(path).read_text())


def save(path, value):
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    tmp = path.with_suffix(path.suffix + ".tmp")
    tmp.write_text(json.dumps(value, indent=1))
    tmp.replace(path)


def problems():
    rows = {}
    for name in DATASETS:
        for row in load(HERE / "data" / f"{name}.json")["problems"]:
            target = re.search(r"auto candidate = (\w+);", row["tests"]).group(1)
            rows[row["name"]] = {**row, "dataset": name, "target": target}
    return rows


def arm_prompt(row, mode):
    return PROMPTS[mode] + "```cpp\n" + row["prompt"].rstrip() + "\n```\n"


# ---------------------------------------------------------------------------
# prepare


def prepare(args):
    out = Path(args.out).resolve()
    arms, skipped = [], []
    for spec in args.arms:
        name, adapter, mode = spec.split(":")
        if mode not in PROMPTS:
            raise SystemExit(f"Unknown prompt {mode} in {spec}")
        if adapter != "none" and not (Path(adapter) / "adapter_model.safetensors").exists():
            skipped.append(spec)
            continue
        arms.append({"name": name, "adapter": adapter, "prompt": mode})
    if not arms:
        raise SystemExit("No arm is ready")
    config_path = out / "config.json"
    config = {"protocol": PROTOCOL, "datasets": list(DATASETS), "arms": arms, "skipped_arms": skipped,
              "draws": DRAWS, "temperature": TEMPERATURE, "top_p": TOP_P, "max_tokens": MAX_TOKENS,
              "reference_arm": args.reference or arms[0]["name"], "scales": SCALES}
    if config_path.exists():
        old = load(config_path)
        known = {a["name"]: a for a in old["arms"]}
        for arm in arms:  # adding arms later is fine; changing one is not
            if arm["name"] in known and known[arm["name"]] != arm:
                raise SystemExit(f"Arm {arm['name']} changed; use a new output folder")
        config["arms"] = old["arms"] + [a for a in arms if a["name"] not in known]
    save(config_path, config)
    print(json.dumps(config, indent=1), flush=True)


# ---------------------------------------------------------------------------
# generate (Qwen, vLLM)


def sample_seed(pid, draw):
    return int(sha_text(f"{pid}:{draw}")[:8], 16)


def generate(args):
    import vllm
    from transformers import AutoTokenizer, GenerationConfig
    from vllm.lora.request import LoRARequest

    out = Path(args.out).resolve()
    config = load(out / "config.json")
    rows = problems()
    tokenizer = AutoTokenizer.from_pretrained(QWEN, revision=QWEN_REVISION)
    defaults = GenerationConfig.from_pretrained(QWEN, revision=QWEN_REVISION)
    repetition = float(getattr(defaults, "repetition_penalty", None) or 1.0)
    eos = defaults.eos_token_id
    stops = sorted(set(eos if isinstance(eos, list) else [eos]) - {None})
    engine = None
    for number, arm in enumerate(config["arms"], 1):
        folder = out / "gen" / arm["name"]
        todo = [pid for pid in sorted(rows) if not (folder / f"{pid}.json").exists()]
        if not todo:
            print(f"{arm['name']}: done", flush=True)
            continue
        if engine is None:
            engine = vllm.LLM(model=QWEN, revision=QWEN_REVISION, tokenizer_revision=QWEN_REVISION, dtype="bfloat16",
                              tensor_parallel_size=args.tensor_parallel, max_model_len=4096, seed=42,
                              gpu_memory_utilization=0.90, generation_config="vllm",
                              enable_lora=True, max_loras=1, max_lora_rank=8)
        lora = None if arm["adapter"] == "none" else LoRARequest(arm["name"], number, arm["adapter"])
        prompts, params, targets = [], [], []
        common = dict(max_tokens=MAX_TOKENS, repetition_penalty=repetition, stop_token_ids=stops)
        for pid in todo:
            chat = tokenizer.apply_chat_template([{"role": "user", "content": arm_prompt(rows[pid], arm["prompt"])}],
                                                 tokenize=False, add_generation_prompt=True)
            ids = tokenizer(chat, verbose=False)["input_ids"]
            prompts.append({"prompt_token_ids": ids})
            params.append(vllm.SamplingParams(temperature=0.0, **common))
            targets.append((pid, 0))
            for draw in range(1, DRAWS + 1):
                prompts.append({"prompt_token_ids": ids})
                params.append(vllm.SamplingParams(temperature=TEMPERATURE, top_p=TOP_P, top_k=-1,
                                                  seed=sample_seed(pid, draw), **common))
                targets.append((pid, draw))
        started = time.perf_counter()
        results = engine.generate(prompts, params, lora_request=lora, use_tqdm=False)
        answers = {}
        for (pid, draw), result in zip(targets, results):
            candidate = result.outputs[0]
            answers.setdefault(pid, []).append({"draw": draw, "text": candidate.text,
                                                "finish_reason": candidate.finish_reason,
                                                "tokens": len(candidate.token_ids)})
        for pid, items in answers.items():
            save(folder / f"{pid}.json", {"problem": pid, "arm": arm, "answers": items})
        print(f"{arm['name']}: {len(targets)} answers for {len(todo)} problems in "
              f"{time.perf_counter() - started:.0f}s", flush=True)


# ---------------------------------------------------------------------------
# drivers (GPT-OSS-120B, vLLM)


def extract_cpp(text):
    blocks = re.findall(r"```(?:cpp|c\+\+|cc|c)?[ \t]*\n(.*?)```", text, flags=re.S)
    if blocks:
        return max(blocks, key=len).strip() + "\n"
    return None


def drivers(args):
    import vllm
    from openai_harmony import HarmonyEncodingName, Role, load_harmony_encoding
    from transformers import AutoTokenizer

    out = Path(args.out).resolve()
    rows = problems()
    folder = out / "drivers"
    tokenizer = AutoTokenizer.from_pretrained(TEACHER)
    todo = [pid for pid in sorted(rows) if not (folder / pid / "result.json").exists()]
    if not todo:
        print("All drivers exist", flush=True)
        return
    prompts = {}
    for pid in todo:
        row = rows[pid]
        text = DRIVER_PROMPT.replace("{prompt}", row["prompt"].rstrip() + "\n    // ...\n}") \
                            .replace("{tests}", row["tests"].lstrip().lstrip("}").strip())
        prompts[pid] = tokenizer.apply_chat_template([{"role": "user", "content": text}], tokenize=True,
                                                     return_dict=False, add_generation_prompt=True,
                                                     reasoning_effort="medium")
    encoding = load_harmony_encoding(HarmonyEncodingName.HARMONY_GPT_OSS)
    stops = encoding.stop_tokens_for_assistant_actions()
    engine = vllm.LLM(model=TEACHER, quantization="mxfp4", tensor_parallel_size=args.tensor_parallel,
                      gpu_memory_utilization=0.92, max_model_len=max(map(len, prompts.values())) + DRIVER_TOKENS,
                      max_num_seqs=args.batch, enable_chunked_prefill=True, generation_config="vllm")
    for attempt, seed in enumerate((42, 73, 101)):
        pending = [pid for pid in todo if not (folder / pid / "result.json").exists()]
        if not pending:
            break
        params = vllm.SamplingParams(temperature=0.3 if attempt else 0.0, max_tokens=DRIVER_TOKENS, seed=seed,
                                     stop_token_ids=stops)
        results = engine.generate([{"prompt_token_ids": prompts[p]} for p in pending], params, use_tqdm=False)
        for pid, result in zip(pending, results):
            candidate = result.outputs[0]
            record = {"problem": pid, "attempt": attempt, "finish_reason": candidate.finish_reason}
            ids = list(candidate.token_ids)
            if ids and ids[-1] in stops:
                ids.pop()
            try:
                if candidate.finish_reason != "stop":
                    raise ValueError(candidate.finish_reason)
                messages = encoding.parse_messages_from_completion_tokens(ids, Role.ASSISTANT)
                final = "\n".join(b.text for m in messages if m.channel == "final" for b in m.content)
                code = extract_cpp(final)
                if not code or "main" not in code:
                    raise ValueError("no cpp block with main")
                (folder / pid).mkdir(parents=True, exist_ok=True)
                (folder / pid / "driver.cpp").write_text(code)
                save(folder / pid / "result.json", {**record, "status": "written"})
            except Exception as error:  # noqa: BLE001
                save(folder / pid / f"attempt-{attempt}.json", {**record, "status": "failed", "reason": str(error)[:300]})
        print(f"drivers attempt {attempt}: {sum((folder / p / 'result.json').exists() for p in pending)}/"
              f"{len(pending)} written", flush=True)
    for pid in todo:
        if not (folder / pid / "result.json").exists():
            save(folder / pid / "result.json", {"problem": pid, "status": "failed"})


# ---------------------------------------------------------------------------
# score (host CPU)


SETTINGS = {}


def init_worker(settings):
    SETTINGS.update(settings)


def solution_code(text, row):
    """The answer's code, or None. A bare function body (no definition of the target) is wrapped in the prompt."""
    code = extract_cpp(text)
    if code is None:
        return None
    if not re.search(r"\b" + re.escape(row["target"]) + r"\s*\(", code):
        return None
    defines = re.search(r"\b" + re.escape(row["target"]) + r"\s*\([^;{]*\)\s*(?:const\s*)?\{", code)
    if not defines:  # only a body or a call: complete the prompt's signature
        body = "\n".join(l for l in row["prompt"].splitlines() if not l.startswith("#include"))
        code = body + "\n" + code + "\n}\n"
    return code


def assemble(row, code, driver=None):
    """The tests program (driver None) or the driver program. Each keeps its own main(), whose implicit return 0
    matters: a renamed main that falls off its end is undefined behaviour at -O3."""
    includes = "\n".join(l for l in row["prompt"].splitlines() if l.startswith("#include"))
    parts = [includes, "#define main __model_main_unused", code, "#undef main"]
    if driver is None:
        tests = row["tests"].lstrip()
        parts.append(tests[1:] if tests.startswith("}") else tests)
    else:
        name = row["target"]
        # Called through a volatile pointer: never inlined, so callgrind can count inside the function only.
        parts += [f"static auto* volatile __target_fn = &{name};", f"#define {name} (*__target_fn)", driver]
    return "\n".join(parts) + "\n"


def build(source_text, work, name):
    source = work / f"{name}.cpp"
    source.write_text(source_text)
    binary = work / name
    try:
        proc = subprocess.run([*COMPILE, "-include", SETTINGS["pch_header"], str(source), "-o", str(binary)],
                              capture_output=True, text=True, timeout=120)
    except subprocess.TimeoutExpired:
        return None, "compile_timeout"
    if proc.returncode:
        return None, proc.stderr[-800:]
    return binary, None


def count_in_function(binary, scale, work, name):
    """Instructions executed inside the target (and what it calls), and in the whole run."""
    from scaletest import read_output, run
    stdin = work / "empty.in"
    stdin.touch()
    toggle = ["valgrind", "--tool=callgrind", "--callgrind-out-file=/dev/null", f"--toggle-collect={name}(*",
              str(binary), str(scale)]
    whole = ["valgrind", "--tool=callgrind", "--callgrind-out-file=/dev/null", str(binary), str(scale)]
    values = {}
    for key, command in (("function", toggle), ("whole", whole)):
        result = run(command, stdin, work, COUNT_SECONDS, None, stderr=True)
        read_output(result)
        match = re.search(r"Collected\s*:\s*(\d+)", result["stderr"]) if result["status"] == "ok" else None
        values[key] = int(match.group(1)) if match else None
    return values


def score_problem(pid):
    from scaletest import read_output, run
    out = Path(SETTINGS["out"])
    target = out / "scores" / f"{pid}.json"
    if target.exists():
        return load(target)
    row = SETTINGS["rows"][pid]
    driver_path = out / "drivers" / pid / "driver.cpp"
    driver = driver_path.read_text() if driver_path.exists() else None
    programs, answers = {}, []
    for arm in SETTINGS["arms"]:
        path = out / "gen" / arm["name"] / f"{pid}.json"
        if not path.exists():
            continue
        for item in load(path)["answers"]:
            code = solution_code(item["text"], row) if item["finish_reason"] == "stop" else None
            digest = sha_text(code) if code else None
            answers.append({"arm": arm["name"], "draw": item["draw"], "program": digest,
                            "status": "no_code" if code is None else None})
            if code:
                programs.setdefault(digest, {"code": code})
    record = {"problem": pid, "dataset": row["dataset"], "driver": "present" if driver else "missing"}
    with tempfile.TemporaryDirectory(prefix=f"mb-{pid}-") as tmp:
        work = Path(tmp)
        stdin = work / "empty.in"
        stdin.touch()
        for number, (digest, program) in enumerate(sorted(programs.items())):
            binary, error = build(assemble(row, program["code"]), work, f"t{number}")
            if binary is None:
                program["status"] = "compile_error"
                program["error"] = error
                continue
            result = run([str(binary)], stdin, work, TEST_SECONDS, 2048)
            read_output(result)
            program["status"] = "passes_tests" if result["status"] == "ok" else f"fails_tests_{result['status']}"
            if program["status"] != "passes_tests" or not driver:
                continue
            binary, error = build(assemble(row, program["code"], driver), work, f"d{number}")
            program["driver_built"] = binary is not None
            if binary is None:
                program["driver_error"] = error
                continue
            program["binary"] = str(binary)
            program["large"] = {}
            for scale in SCALES:
                result = run([str(binary), str(scale)], stdin, work, DRIVER_SECONDS, 2048)
                text = read_output(result)
                program["large"][str(scale)] = {"status": result["status"], "cpu": result["cpu"],
                                                "output": text.strip()[:200] if result["status"] == "ok" else None}
        passing = {d: p for d, p in programs.items() if p.get("status") == "passes_tests" and p.get("large")}
        oracle = {}
        for scale in SCALES:
            outputs = Counter(p["large"][str(scale)]["output"] for p in passing.values()
                              if p["large"][str(scale)]["status"] == "ok")
            ran = sum(outputs.values())
            if outputs:
                value, votes = outputs.most_common(1)[0]
                if votes >= 2 and votes * 2 > ran:
                    oracle[str(scale)] = value
        record["oracle"] = {"scales_with_oracle": sorted(oracle), "passing_with_driver": len(passing)}
        for digest, program in passing.items():
            large = program["large"]
            if len(oracle) < len(SCALES):
                program["large_verdict"] = "no_oracle"
            elif any(large[s]["status"] == "timeout" for s in oracle):
                program["large_verdict"] = "timeout"
            elif any(large[s]["status"] != "ok" for s in oracle):
                program["large_verdict"] = "fails_large_input"
            elif any(large[s]["output"] != oracle[s] for s in oracle):
                program["large_verdict"] = "wrong_on_large_input"
            else:
                program["large_verdict"] = "correct"
                if SETTINGS["counter"] == "valgrind":
                    program["instructions"] = count_in_function(Path(program["binary"]), max(SCALES), work,
                                                                row["target"])
        for program in programs.values():
            program.pop("binary", None)
            program.pop("code", None)
    record["programs"] = programs
    record["answers"] = answers
    save(target, record)
    return record


def score(args):
    out = Path(args.out).resolve()
    config = load(out / "config.json")
    rows = problems()
    if args.problems:
        rows = {p: rows[p] for p in args.problems.split(",")}
    counter = "valgrind" if shutil.which("valgrind") else "none"
    print(f"Counter: {counter}", flush=True)
    pch = out / "pch"
    if not (pch / "stdc++.h.gch").exists():  # precompiled <bits/stdc++.h>: g++ -O3 compiles 5-10x faster
        pch.mkdir(parents=True, exist_ok=True)
        header = subprocess.run(["g++", "-std=c++17", "-x", "c++", "-E", "-H", "-", "-o", "/dev/null"],
                                input="#include <bits/stdc++.h>\n", capture_output=True, text=True).stderr
        real = next(l.split(" ", 1)[1].strip() for l in header.splitlines() if l.startswith(". ")
                    and l.rstrip().endswith("stdc++.h"))
        shutil.copy(real, pch / "stdc++.h")
        subprocess.run([*COMPILE, "-x", "c++-header", str(pch / "stdc++.h"), "-o", str(pch / "stdc++.h.gch")],
                       check=True)
    settings = {"out": str(out), "rows": rows, "arms": config["arms"], "counter": counter,
                "pch_header": str(pch / "stdc++.h")}
    pids = sorted(rows)[args.shard::args.shards]
    with multiprocessing.Pool(args.workers, initializer=init_worker, initargs=(settings,)) as pool:
        for done, record in enumerate(pool.imap_unordered(score_problem, pids), 1):
            verdicts = Counter(p.get("large_verdict", p.get("status")) for p in record["programs"].values())
            print(f"[{done}/{len(pids)}] {record['problem']}: {dict(verdicts)}", flush=True)


# ---------------------------------------------------------------------------
# summary


def _instr(program):
    value = (program.get("instructions") or {}).get("function")
    return value if value else None


def summary(args):
    out = Path(args.out).resolve()
    config = load(out / "config.json")
    reference = args.reference or config["reference_arm"]
    records = [load(p) for p in sorted((out / "scores").glob("*.json"))]
    report = {"protocol": PROTOCOL, "reference_arm": reference, "problems_scored": len(records), "arms": {}}

    def arm_rows(record, name):
        rows = [a for a in record["answers"] if a["arm"] == name]
        return sorted(rows, key=lambda a: a["draw"])

    def status(record, answer):
        p = record["programs"].get(answer["program"]) if answer["program"] else None
        return p or {}

    lines = []
    for arm in config["arms"]:
        name = arm["name"]
        for dataset in (*DATASETS, "all"):
            subset = [r for r in records if dataset == "all" or r["dataset"] == dataset]
            stats = Counter()
            ratios = {"greedy": [], "best_of_8": []}
            for record in subset:
                rows = arm_rows(record, name)
                if not rows:
                    continue
                stats["problems"] += 1
                greedy = status(record, rows[0])
                samples = [status(record, a) for a in rows[1:]]
                stats["greedy_passes_tests"] += greedy.get("status") == "passes_tests"
                stats["any_of_8_passes_tests"] += any(s.get("status") == "passes_tests" for s in samples)
                stats["greedy_correct_large"] += greedy.get("large_verdict") == "correct"
                stats["problems_with_large_oracle"] += len(record.get("oracle", {}).get("scales_with_oracle", [])) \
                    == len(SCALES)
                ref_rows = arm_rows(record, reference)
                ref = status(record, ref_rows[0]) if ref_rows else {}
                ref_cost = _instr(ref) if ref.get("large_verdict") == "correct" else None
                if not ref_cost:
                    continue
                if greedy.get("large_verdict") == "correct" and _instr(greedy):
                    ratios["greedy"].append(_instr(greedy) / ref_cost)
                best = [_instr(s) for s in [greedy, *samples] if s.get("large_verdict") == "correct" and _instr(s)]
                if best:
                    ratios["best_of_8"].append(min(best) / ref_cost)
            entry = dict(stats)
            for key, values in ratios.items():
                entry[key + "_vs_reference_greedy"] = {
                    "compared": len(values),
                    "median_ratio": round(statistics.median(values), 4) if values else None,
                    "real_wins_lt_0.98": sum(v < 0.98 for v in values),
                    "cut_ge_10pct": sum(v <= 0.90 for v in values),
                    "cut_ge_50pct": sum(v <= 0.50 for v in values),
                    "losses_gt_1.02": sum(v > 1.02 for v in values),
                    "median_cut_among_real_wins_pct": round(100 * (1 - statistics.median([v for v in values if v < 0.98])), 1)
                    if any(v < 0.98 for v in values) else None,
                }
            report["arms"].setdefault(name, {})[dataset] = entry
            if dataset == "all":
                g, b = entry["greedy_vs_reference_greedy"], entry["best_of_8_vs_reference_greedy"]
                lines.append(f"{name:28s} pass@1 {entry.get('greedy_passes_tests', 0)}/{entry.get('problems', 0)}  "
                             f"any@8 {entry.get('any_of_8_passes_tests', 0)}  large-correct {entry.get('greedy_correct_large', 0)} | "
                             f"greedy vs {reference}: n={g['compared']} median {g['median_ratio']} real {g['real_wins_lt_0.98']} "
                             f">=50% {g['cut_ge_50pct']} losses {g['losses_gt_1.02']} | best-of-8: real {b['real_wins_lt_0.98']} "
                             f"median cut {b['median_cut_among_real_wins_pct']}%")
    save(out / "summary.json", report)
    print("\n".join(lines))
    print(f"Saved {out / 'summary.json'}")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("phase", choices=("prepare", "generate", "drivers", "score", "summary"))
    parser.add_argument("--out", required=True, type=Path)
    parser.add_argument("--arms", nargs="*", default=[], help="prepare: NAME:ADAPTER|none:plain|efficient")
    parser.add_argument("--reference", help="arm whose greedy answer is the efficiency reference")
    parser.add_argument("--tensor-parallel", type=int, default=2)
    parser.add_argument("--batch", type=int, default=64)
    parser.add_argument("--workers", type=int, default=max(1, len(os.sched_getaffinity(0))))
    parser.add_argument("--problems", help="score: comma-separated subset")
    parser.add_argument("--shard", type=int, default=0)
    parser.add_argument("--shards", type=int, default=1)
    args = parser.parse_args()
    {"prepare": prepare, "generate": generate, "drivers": drivers, "score": score, "summary": summary}[args.phase](args)


if __name__ == "__main__":
    main()
