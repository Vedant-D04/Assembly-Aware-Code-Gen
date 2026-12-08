"""Generate a bounded set of C++ patches through OpenRouter."""

import json
import os
import subprocess
import tempfile
import time
from itertools import count
from pathlib import Path

from grpo_reference_preflight import load, save, sha

MODEL = "openai/gpt-oss-120b:free"
REVISION = "openrouter_free_alias"
SETTINGS = {
    "model": MODEL,
    "reasoning": {"effort": "medium"},
    "max_completion_tokens": 6144,
    "temperature": 0.2,
    "provider": {"ignore": ["groq"], "require_parameters": True},
}


class RequestTooLarge(RuntimeError):
    pass


def complete(key, prompt, settings=SETTINGS, retry_floor=0):
    body = {**settings, "messages": [{"role": "user", "content": prompt}]}
    deadline = int(os.environ.get("OPENROUTER_GENERATION_DEADLINE_EPOCH", "0"))
    with tempfile.TemporaryDirectory(prefix="openrouter-rewrite-") as temp:
        payload, headers = Path(temp) / "body.json", Path(temp) / "headers"
        payload.write_text(json.dumps(body))
        command = ["curl", "--disable", "--silent", "--show-error", "--max-time", "240",
                   "--proto", "=https", "--header", "@-", "--data-binary", f"@{payload}",
                   "--dump-header", str(headers), "--write-out", "\n%{http_code}",
                   "https://openrouter.ai/api/v1/chat/completions"]
        for attempt in count() if deadline else range(4):
            if deadline and time.time() + 240 >= deadline:
                raise RuntimeError("Generation time budget reached; saved responses will be verified")
            response = subprocess.run(command, input=f"Authorization: Bearer {key}\nContent-Type: application/json\n",
                                      capture_output=True, text=True)
            if response.returncode:
                detail = response.stderr.strip().replace(key, "[redacted]")
                raise RuntimeError(f"OpenRouter curl request failed ({response.returncode}): {detail[:500]}")
            body_text, _, status = response.stdout.rpartition("\n")
            if status == "200":
                data = json.loads(body_text)
                if data.get("choices"):
                    return data
                error = data.get("error", {})
                detail = str(error.get("message", "Missing completion")).replace(key, "[redacted]")
                raise RuntimeError(f"OpenRouter completion failed: {detail[:500]}")
            if status == "413" or (status == "429" and "request too large" in body_text.lower()):
                raise RequestTooLarge(f"Request exceeds OpenRouter's per-request limit (HTTP {status})")
            try:
                detail = json.loads(body_text).get("error", {})
                message = str(detail.get("message", "")).replace(key, "[redacted]")
                code = detail.get("code") or detail.get("type", "")
            except (ValueError, AttributeError):
                code, message = "", body_text.strip() or "Empty response"
                message = message.replace(key, "[redacted]")
            if status != "429" or (not deadline and attempt == 3):
                raise RuntimeError(f"OpenRouter API HTTP {status} {code}: {message[:500]}")
            delays = [value.strip() for line in headers.read_text(errors="replace").splitlines()
                      for name, _, value in [line.partition(":")] if name.lower() == "retry-after"]
            try:
                delay = float(delays[-1]) if delays else 30
            except ValueError:
                delay = 30
            delay = max(1, delay, retry_floor)
            print(f"OpenRouter HTTP 429 {code}: {message[:500]}; retry delay {delay:g}s", flush=True)
            if deadline and time.time() + delay + 240 >= deadline:
                raise RuntimeError("OpenRouter retry falls outside this job's generation budget")
            if not deadline and delay > 120:
                raise RuntimeError("OpenRouter rate limit requires a later retry")
            print(f"OpenRouter rate limit. Retrying after {delay:g}s", flush=True)
            time.sleep(delay)


def generate_patches(prompts, transform, directory, scan_hash, variant, settings=SETTINGS):
    key = os.environ.get("OPENROUTER_API_KEY")
    if not key and prompts:
        raise ValueError("Set OPENROUTER_API_KEY before submitting")
    directory.mkdir(parents=True, exist_ok=True)
    ids = sorted(prompts)
    config = {"model": MODEL, "revision": REVISION, "provider_settings": settings,
              "revision_contexts_sha256": scan_hash, "revision_variant": variant, "validation_ids": ids}
    meta = directory / "run_meta.json"
    if meta.exists() and load(meta) != config:
        raise ValueError("OpenRouter generation configuration changed")
    save(meta, config)
    interval = int(os.environ.get("OPENROUTER_MIN_REQUEST_INTERVAL_S", "0"))
    if not 0 <= interval <= 120:
        raise ValueError("OPENROUTER_MIN_REQUEST_INTERVAL_S must be between 0 and 120")
    next_request = 0.0
    for number, candidate in enumerate(ids, 1):
        folder = directory / candidate
        folder.mkdir(exist_ok=True)
        metadata = folder / "generation.json"
        if metadata.exists():
            continue
        prompt = prompts[candidate]
        (folder / "prompt.txt").write_text(prompt)
        delay = next_request - time.monotonic()
        if delay > 0:
            print(f"Pacing OpenRouter requests. Waiting {delay:.0f}s", flush=True)
            time.sleep(delay)
        try:
            response = complete(key, prompt, settings, retry_floor=interval)
        except RequestTooLarge as exc:
            save(metadata, {"status": "request_too_large", "input_tokens": 0,
                            "generated_tokens": 0, "error": str(exc)})
            print(f"[{number}/{len(ids)}] {candidate}: request_too_large", flush=True)
            continue
        finally:
            next_request = time.monotonic() + interval
        choice = response["choices"][0]
        text = choice["message"].get("content") or ""
        (folder / "raw_response.txt").write_text(text)
        usage = response["usage"]
        result = {"status": "response_truncated" if choice["finish_reason"] == "length" else "invalid_output",
                  "input_tokens": usage["prompt_tokens"], "generated_tokens": usage["completion_tokens"],
                  "finish_reason": choice["finish_reason"], "response_model": response["model"],
                  "response_provider": response.get("provider"),
                  "response_id": response["id"], "usage": usage}
        if choice["finish_reason"] == "stop":
            try:
                source_text = transform(candidate, text)
            except ValueError as exc:
                result["error"] = str(exc)
            else:
                if source_text is None:
                    result["status"] = "no_patch"
                else:
                    source = folder / "solution.cpp"
                    source.write_text(source_text)
                    result.update(status="generated", source_sha256=sha(source))
        save(metadata, result)
        print(f"[{number}/{len(ids)}] {candidate}: {result['status']}", flush=True)
