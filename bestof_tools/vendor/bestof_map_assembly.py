# Frozen copy of rewrite_assisted_full_tools/map_assembly.py (commit 69c0496), shipped because the NYU copy predates compile_candidates.
"""Build before-only assembly excerpts with an audited GCC source map."""

import argparse
import re
import shlex
import subprocess
import tempfile
from collections import Counter
from pathlib import Path

from grpo_reference_preflight import load, save, sha
from step1c_weighted_asm import FLAGS, LABEL

LOCAL_LABEL = re.compile(r"(?<![\w.$])\.L[\w.$]+")
LOOP_OR_MEMORY = re.compile(r"vectoriz|alias|dependen|inlin|unroll|loop", re.I)


def instructions(assembly, source):
    files, rows, labels = set(), [], []
    location = None
    for raw in assembly.splitlines():
        line = raw.split("#", 1)[0].strip()
        if re.match(r"^\.file\s+\d+\s", line):
            fields = shlex.split(line)
            if any(Path(name).name == source.name for name in fields[2:4]):
                files.add(int(fields[1]))
        if re.match(r"^\.loc\s+\d+\s+\d+\b", line):
            _, file_id, number, *_ = line.split()
            location = int(number) if int(file_id) in files else None
        elif line.startswith((".section", ".cfi_endproc", ".text", ".data")):
            location = None
        while (label := LABEL.match(line)) is not None:
            labels.append(label[0].strip())
            line = line[label.end():].strip()
        if not line or line.startswith("."):
            if line and not line.startswith((".loc ", ".cfi_", ".p2align")):
                labels.clear()
            continue
        rows.append((line, location, labels))
        labels = []
    return rows


def signatures(rows):
    return [LOCAL_LABEL.sub(".L", " ".join(line.split())) for line, _, _ in rows]


def candidates(source, raw_assembly, mapped_assembly, remarks, widths=(64, 32, 16)):
    raw = instructions(raw_assembly, source)
    mapped = instructions(mapped_assembly, source)
    if not raw or signatures(raw) != signatures(mapped):
        return []
    sites = Counter(location for _, location, _ in mapped if location)
    evidence = set()
    for line in remarks.splitlines():
        match = re.match(r"^(.+?):(\d+):\d+: missed: (.+)$", line)
        if match and Path(match[1]).name == source.name and LOOP_OR_MEMORY.search(match[3]):
            evidence.add(int(match[2]))
    anchors = []
    for location in sorted(sites, key=lambda line: (line not in evidence, -sites[line], line)):
        if all(abs(location - other) > 8 for other in anchors):
            anchors.append(location)
        if len(anchors) == 3:
            break
    if not anchors:
        return []
    starts = {}
    for i, (_, location, _) in enumerate(mapped):
        if location in anchors:
            starts.setdefault(location, i)
    variants = []
    for width in widths:
        emitted, excerpts, covered = set(), [], set()
        for location in anchors:
            anchor = starts[location]
            start = max(0, anchor - width // 4)
            end = min(len(raw), start + width)
            positions = [i for i in range(start, end) if i not in emitted]
            if not positions:
                continue
            emitted.update(positions)
            lines = [f"# Excerpt near original C++ line {location}"]
            for i in positions:
                before, _, labels = raw[i]
                lines.extend(labels)
                lines.append(f"\t{before}")
                if mapped[i][1]:
                    covered.add(mapped[i][1])
            excerpts.append("\n".join(lines))
        variants.append({"width": width, "assembly": "\n# End of excerpt\n\n".join(excerpts),
                         "mapped_source_lines": sorted(covered), "instructions_shown": len(emitted)})
    return variants


def compile_candidates(source, original):
    with tempfile.TemporaryDirectory(prefix="asm-excerpt-") as tmp:
        mapped, remarks = Path(tmp) / "mapped.s", Path(tmp) / "remarks.txt"
        subprocess.run(["g++", *FLAGS, "-g", f"-fopt-info-missed={remarks}", "-S",
                        str(source), "-o", str(mapped)], timeout=120, check=True)
        return candidates(source, original, mapped.read_text(),
                          remarks.read_text() if remarks.is_file() else "")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("project", "review", "preflight", "output"):
        parser.add_argument("--" + name, type=Path, required=True)
    args = parser.parse_args()
    expected = load(args.project / "grpo_inputs/data/dataset_audit_nyu/audit_metadata.json")["compiler"]
    compiler = subprocess.check_output(["g++", "--version"], text=True).splitlines()[0]
    target = subprocess.check_output(["g++", "-dumpmachine"], text=True).strip()
    if (compiler, target) != (expected["version"], expected["target"]):
        raise ValueError("Use the audited NYU host compiler")
    manifest_path = args.review / "pair_manifest.json"
    manifest = load(manifest_path)
    preflight = load(args.preflight)
    if preflight["review_manifest_sha256"] != sha(manifest_path):
        raise ValueError("Preflight belongs to another dataset")
    results = {}
    for pid in sorted(preflight["over_budget"]):
        folder = args.review / "pairs" / pid
        source, original = folder / "before.cpp", folder / "before.s"
        source_hash, assembly_hash = sha(source), sha(original)
        if source_hash != manifest["pairs"][pid]["before_sha256"]:
            raise ValueError(f"Source changed: {pid}")
        variants = compile_candidates(source, original.read_text())
        results[pid] = {"before_sha256": source_hash, "before_asm_sha256": assembly_hash,
                        "variants": variants}
        print(f"{pid}: {'mapped' if variants else 'no verified excerpt mapping'}", flush=True)
    save(args.output, {"manifest_sha256": sha(manifest_path), "pairs": results})
    print(f"Saved {args.output}", flush=True)


if __name__ == "__main__":
    main()
