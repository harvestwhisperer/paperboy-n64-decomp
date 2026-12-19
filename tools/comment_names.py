#!/usr/bin/env python3
"""Update placeholder names in comments: `func_<vram>` / `D_<vram>` whose atlas row has a name now.

    tools/comment_names.py [--apply]

`atlas.py rename` follows the journal, so a comment that cites a placeholder the symbol no longer had
when the comment was written keeps it. This looks the address up in the atlas (us column) and writes
the name as the C++ does: `Class::method`, `Class's constructor/destructor/vtable`, or the plain name.
Only comments in src/ and include/ change. Prints each change; without --apply, only prints.
"""
from __future__ import annotations

import csv
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
COMMENT = re.compile(r'"(?:[^"\\\n]|\\.)*"|//[^\n]*|/\*.*?\*/', re.S)
TOKEN = re.compile(r"\b(?:func|D|jtbl)_([0-9A-F]{8})\b")


def spelled(name: str) -> str:
    """An atlas linker name as the C++ spells it."""
    m = re.match(r"_vt\.(\d+)(\w+)$", name)
    if m:
        return f"{m[2]}'s vtable"
    m = re.match(r"_\._(\d+)(\w+)$", name)
    if m:
        return f"{m[2]}'s destructor"
    m = re.match(r"(\w*?)__(\d+)(\w+)", name)
    if m and len(m[3]) >= int(m[2]):
        cls = m[3][:int(m[2])]
        return f"{cls}::{m[1]}" if m[1] else f"{cls}'s constructor"
    return re.sub(r"__F\w*$", "", name)


def main() -> int:
    apply = "--apply" in sys.argv
    at = {}
    for r in csv.DictReader(open(ROOT / "atlas/symbols.csv")):
        if r["us"] and not TOKEN.fullmatch(r["name"]):
            at[r["us"].upper()] = spelled(r["name"])
    n = 0
    for d in ("src", "include"):
        for p in sorted((ROOT / d).rglob("*")):
            if p.suffix not in (".cpp", ".c", ".h"):
                continue
            text = p.read_text()

            def comment(m):
                if m[0][0] == '"':
                    return m[0]

                def tok(t):
                    nonlocal n
                    new = at.get(t[1])
                    if not new:
                        return t[0]
                    n += 1
                    print(f"{p.relative_to(ROOT)}: {t[0]} -> {new}")
                    return new
                return TOKEN.sub(tok, m[0])
            new = COMMENT.sub(comment, text)
            if new != text and apply:
                p.write_text(new)
    print(f"{n} reference(s)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
