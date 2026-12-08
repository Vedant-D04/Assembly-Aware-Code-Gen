"""Keep assembly instructions intact while compacting large read-only byte tables."""

import re
from itertools import groupby

RODATA_SECTION = re.compile(
    r'\s*\.section\s+"?\.rodata(?:\.[\w.$-]+)?"?(?:\s*,\s*"[aMS]*"(?:\s*,.*)?)?\s*'
)
SECTION_CHANGE = re.compile(
    r'\s*\.(?:section|pushsection|popsection|previous|text|data|bss|subsection|struct)\b'
)
INTEGER = r'[+-]?(?:0[xX][0-9a-fA-F]+|[0-9]+)'
BYTE_DIRECTIVE = re.compile(rf'\s*\.byte\s+{INTEGER}(?:\s*,\s*{INTEGER})*\s*')
MIN_TABLE_BYTES = 256


def readonly_byte_counts(lines):
    readonly = False
    for line in lines:
        if SECTION_CHANGE.match(line):
            # Treat implicit section restoration and unfamiliar flags as unknown.
            readonly = bool(RODATA_SECTION.fullmatch(line))
        if readonly and BYTE_DIRECTIVE.fullmatch(line):
            yield 1 + line.count(",")
        else:
            yield 0


def compact_readonly_byte_tables(assembly):
    lines = assembly.splitlines(keepends=True)
    output, tables = [], []
    entries = zip(lines, readonly_byte_counts(lines))
    for is_data, group in groupby(entries, key=lambda entry: entry[1] > 0):
        if not is_data:
            output.extend(line for line, _ in group)
            continue
        table = list(group)
        size = sum(count for _, count in table)
        if size < MIN_TABLE_BYTES:
            output.extend(line for line, _ in table)
            continue
        output.append(f"\t# .rodata table payload omitted: {size} literal bytes.\n")
        tables.append({"byte_directives": len(table), "literal_bytes": size})
    return "".join(output), tables
