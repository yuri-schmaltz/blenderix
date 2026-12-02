#!/usr/bin/env python3
"""Collect undefined symbols from a GNU ld log.

The linker prints one line per referencing object file and the matching
"undefined reference to `symbol'" on a following line, so the two have to be
joined before the residue can be attributed to a source file.

Usage:
    collect_undefined_symbols.py <link.log> [--output <file>]

Writes a TSV file with one "<object file>\\t<symbol>" pair per line.
"""

from __future__ import annotations

import argparse
import os
import re
import sys

OBJECT_RE = re.compile(r"^/.*?/([^/]+\.o)\b")
REFERENCE_RE = re.compile(r"undefined reference to [`'](?P<symbol>[^`']+)'")


def collect(log_lines: list[str]) -> list[tuple[str, str]]:
    """Return the (object file, symbol) pairs referenced by the linker log."""
    pairs: set[tuple[str, str]] = set()
    current_object = ""
    for line in log_lines:
        object_match = OBJECT_RE.match(line)
        if object_match:
            current_object = object_match.group(1)
            continue
        reference_match = REFERENCE_RE.search(line)
        if reference_match and current_object:
            pairs.add((current_object, reference_match.group("symbol")))
    return sorted(pairs)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("log", help="path to the linker log")
    parser.add_argument("--output", help="write the TSV pairs here (default: stdout)")
    args = parser.parse_args()

    with open(args.log, encoding="utf-8", errors="replace") as handle:
        lines = handle.readlines()

    pairs = sorted(set(collect(lines)))
    output = "".join(f"{obj}\t{symbol}\n" for obj, symbol in pairs)
    if args.output:
        os.makedirs(os.path.dirname(args.output) or ".", exist_ok=True)
        with open(args.output, "w", encoding="utf-8") as handle:
            handle.write(output)
    else:
        sys.stdout.write(output)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
