#!/usr/bin/env python3
"""Rename class/struct members, using a compiler to find every access.

    tools/field_rename.py MAP.tsv [--dry-run] [-j N]

MAP.tsv lines: `Class<TAB>old<TAB>new[<TAB>why]` (`#` comments allowed). Field names like `unk14`
repeat across classes, so a text replace is unsafe. This renames the member in the class body
(include/, src/), then syntax-checks every C++ file that mentions the old name with the host's
GCC for MIPS (`mips-linux-gnu-g++ -fsyntax-only`, the build's preprocessor flags, every version,
with and without NON_MATCHING; the game code parses with no errors) and rewrites exactly the
tokens it reports (column-exact, also in headers and macro bodies):

    'class X' has no member named 'old'          x->old, x.old
    'old' was not declared in this scope         implicit this in a method of X or a subclass
    class 'X' does not have any field named 'old'   constructor initialiser lists
    'old' is not a member of 'X'                 X::old

Each error is resolved to the class that declares the name: the class it reports, or for an implicit
`this` the class of the enclosing function, then its bases. So one round renames every class's `old`;
only chains (a->b, b->c) go in separate rounds, in map order.

A row may also name a method: its declarations, definitions and calls are renamed the same way (for
a virtual one give a row per class that declares it). Then compile, and give the atlas rows the new
mangled names: `tools/atlas/sync_mangled.py "why" --map MAP.tsv --apply`. Placeholder `func_` methods
go through `tools/atlas/method_rename.py` instead. Comments are not updated. Prints what it could not fix; exit
status 1 if anything is left. Then build: `make all-versions` (field names never change code).
"""
from __future__ import annotations

import argparse
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
VERSIONS = ("VERSION_US", "VERSION_PAL")
CPPFLAGS = ("-x c++ -D_LANGUAGE_C_PLUS_PLUS -DF3DEX_GBI_2 -nostdinc -undef -D__GNUC__=2 "
            "-D__OPTIMIZE__ -Dmips -D__mips__ -D__mips -D_MIPS_SZINT=32 -D_MIPS_SZLONG=32 "
            "-D_MIPSEB -D__CHAR_UNSIGNED__ -DBUILD_VERSION=VERSION_J -Iinclude -I. "
            "-Iultralib/include").split()
CHECK = ["mips-linux-gnu-g++", "-fsyntax-only", "-w", "-fpermissive", "-fmax-errors=0",
         "-std=gnu++98", "-fdiagnostics-column-unit=byte", "-fno-diagnostics-show-caret"]
ERRS = [
    r"'(?:const )?(?:class |struct |union )?(?P<cls>[\w:]+)' has no member named '(?P<old>\w+)'",
    r"'(?P<old>\w+)' was not declared in this scope",
    r"class '(?P<cls>[\w:]+)' does not have any field named '(?P<old>\w+)'",
    r"'(?P<old>\w+)' is not a member of '(?P<cls>[\w:]+)'",
]
ERR = re.compile(r"^(?P<file>[^:\s]+):(?P<line>\d+):(?P<col>\d+): error: (?:" + "|".join(
    f"(?:{e})".replace("?P<cls>", f"?P<cls{i}>").replace("?P<old>", f"?P<old{i}>")
    for i, e in enumerate(ERRS)) + ")", re.M)


def mask_comments(text):
    """The text with comments and string literals blanked (same length)."""
    def blank(m):
        return re.sub(r"[^\n]", " ", m.group())
    return re.sub(r'//[^\n]*|/\*.*?\*/|"(?:[^"\\\n]|\\.)*"', blank, text, flags=re.S)


def find_body(text, cls):
    """(start, end) of the braces of `class|struct|union cls ... {`."""
    masked = mask_comments(text)
    for m in re.finditer(r"\b(?:class|struct|union)\s+%s\b[^;{()]*\{" % re.escape(cls), masked):
        depth, i = 0, m.end() - 1
        while i < len(masked):
            if masked[i] == "{":
                depth += 1
            elif masked[i] == "}":
                depth -= 1
                if depth == 0:
                    return m.end(), i
            i += 1
    return None


def sources():
    out = []
    for d in ("include", "src"):
        out += sorted((ROOT / d).rglob("*.h"))
    out += sorted((ROOT / "src").rglob("*.cpp"))
    return out


def class_files():
    """class -> the files that define it."""
    out = {}
    for p in sources():
        for m in re.finditer(r"\b(?:class|struct|union)\s+(\w+)\b[^;{()]*\{", mask_comments(p.read_text(encoding="latin1"))):
            out.setdefault(m[1], []).append(p)
    return out


def rename_decl(cls, old, new, dry, files):
    """Rename the member declaration of cls.old (depth-1 tokens of the body); the header path."""
    hits = []
    for p in dict.fromkeys(files.get(cls, [])):
        text = p.read_text(encoding="latin1")
        body = find_body(text, cls)
        if not body:
            continue
        s, e = body
        masked = mask_comments(text)
        depth = 0
        spans = []
        i = s
        for m in re.finditer(r"[{}]|\b%s\b" % re.escape(old), masked[s:e]):
            tok = m.group()
            if tok == "{":
                depth += 1
            elif tok == "}":
                depth -= 1
            elif depth == 0:
                spans.append(s + m.start())
        if spans:
            hits.append((p, text, spans))
    if len(hits) != 1:
        where = ", ".join(str(h[0].relative_to(ROOT)) for h in hits) or "nowhere"
        return None, f"{cls}::{old}: declared in {where}"
    p, text, spans = hits[0]
    if not dry:
        for pos in reversed(spans):
            text = text[:pos] + new + text[pos + len(old):]
        p.write_text(text, encoding="latin1")
    return p, None


def class_bases():
    """class -> its direct bases, over every header and source."""
    out = {}
    for p in sources():
        for m in re.finditer(r"\b(?:class|struct)\s+(\w+)\s*(?::\s*([^{;()]*))?\{", mask_comments(p.read_text(encoding="latin1"))):
            out.setdefault(m[1], []).extend(re.findall(r"\w+(?=\s*(?:,|$))", (m[2] or "").strip()))
    return out


def resolve(cls, old, renames, bases):
    """The new name of `old` seen from class `cls`: its own rename, else the nearest base's."""
    todo, seen = [cls], set()
    while todo:
        c = todo.pop(0)
        if c in seen:
            continue
        seen.add(c)
        if (c, old) in renames:
            return renames[c, old]
        todo += bases.get(c, [])
    return None


CONTEXT = re.compile(r"^[^\n]*?: (?:In [^\n]*'([^'\n]*)'|At global scope)[^\n]*$", re.M)


def check(path):
    """Errors of one file over every version (and NON_MATCHING setting, while any file has one)."""
    out = set()
    for v in VERSIONS:
        for nm in ([], ["-DNON_MATCHING"]) if "NON_MATCHING" in path.read_text(encoding="latin1") else ([],):
            r = subprocess.run(CHECK + CPPFLAGS + [f"-D{v}"] + nm + [str(path)], cwd=ROOT,
                               capture_output=True, text=True, env={**os.environ, "LC_ALL": "C"})
            contexts = [(m.start(), m[1] or "") for m in CONTEXT.finditer(r.stderr)]
            for m in ERR.finditer(r.stderr):
                i = next(i for i in range(len(ERRS)) if m.group(f"old{i}"))
                if i == 1:
                    fn = next((c for pos, c in reversed(contexts) if pos < m.start()), "")
                    q = re.search(r"(\w+)::~?\w+(?:<[^>]*>)?\(", fn)
                    cls = q[1] if q else ""
                else:
                    cls = m.group(f"cls{i}").split("::")[-1]
                out.add((m.group("file"), int(m.group("line")), int(m.group("col")), m.group(f"old{i}"), i == 1, cls))
    return out


def fix(errors, renames, shadowed, bases):
    """Rewrite the reported tokens; returns the errors it could not fix. An implicit member
    access (no `->`/`.`) becomes `this->new` in a file that already used `new` as a name before
    the rename (a parameter or local of that name would otherwise capture it)."""
    left = []
    by_file = {}
    for f, line, col, old, implicit, cls in errors:
        by_file.setdefault(f, []).append((line, col, old, implicit, cls))
    for f, items in by_file.items():
        p = ROOT / f if not Path(f).is_absolute() else Path(f)
        lines = p.read_text(encoding="latin1").split("\n")
        key = str((ROOT / f).resolve())
        done = set()
        for line, col, old, implicit, cls in sorted(set(items), key=lambda t: (t[0], -t[1])):
            if (line, col) in done:
                continue
            new = resolve(cls, old, renames, bases)
            if not new:
                left.append(f"{f}:{line}:{col}: {cls}::{old}")
                continue
            ln = lines[line - 1]
            c = col - 1
            if ln[c:c + len(old)] == old and not re.match(r"\w", ln[c + len(old):c + len(old) + 1] or " "):
                if implicit and new in shadowed.get(key, ()):
                    new = "this->" + new
                lines[line - 1] = ln[:c] + new + ln[c + len(old):]
                done.add((line, col))
            else:
                left.append(f"{f}:{line}:{col}: {old} (token not at the column)")
        p.write_text("\n".join(lines), encoding="latin1")
    return left


def affected(renames):
    """The .cpp files that mention an old name or include (through headers) a header that does."""
    pat = re.compile(r"\b(" + "|".join(map(re.escape, renames)) + r")\b")
    inc = re.compile(r'^\s*#\s*include\s+"([^"]+)"', re.M)
    files = sources()
    text = {p: p.read_text(encoding="latin1") for p in files}
    hit = {p for p in files if pat.search(text[p])}
    hit_names = set()
    changed = True
    while changed:
        changed = False
        hit_names = {str(p.relative_to(ROOT)) for p in hit} | {str(p.relative_to(ROOT / "include")) for p in hit if p.is_relative_to(ROOT / "include")}
        for p in files:
            if p not in hit and any(i in hit_names for i in inc.findall(text[p])):
                hit.add(p)
                changed = True
    return sorted(p for p in hit if p.suffix == ".cpp")


def rounds(rows):
    """Split the map where a row's new name is an old one (or the reverse) of the round so far."""
    out = [[]]
    for cls, old, new in rows:
        olds = {o for _, o, _ in out[-1]}
        news = {n for _, _, n in out[-1]}
        if new in olds or old in news:
            out.append([])
        out[-1].append((cls, old, new))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("map")
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("-j", "--jobs", type=int, default=4)
    a = ap.parse_args()
    rows = []
    for line in Path(a.map).read_text().splitlines():
        if not line.strip() or line.startswith("#"):
            continue
        f = line.split("\t")
        rows.append((f[0], f[1], f[2]))
    problems = []
    bases = class_bases()
    files = class_files()
    for rnd in rounds(rows):
        # names already in use per file, before this round's declarations change
        news = {new for _, _, new in rnd}
        shadowed = {}
        for p in sources():
            words = set(re.findall(r"\w+", mask_comments(p.read_text(encoding="latin1"))))
            shadowed[str(p.resolve())] = news & words
        renames = {}
        for cls, old, new in rnd:
            p, err = rename_decl(cls, old, new, a.dry_run, files)
            if err:
                problems.append(err)
                continue
            renames[cls, old] = new
            print(f"{cls}::{old} -> {new} ({p.relative_to(ROOT)})")
        if a.dry_run or not renames:
            continue
        olds = {o for _, o in renames}
        # definitions and qualified names
        qual = re.compile(r"\b(\w+)::(" + "|".join(map(re.escape, olds)) + r")\b")
        for p in sources():
            text = p.read_text(encoding="latin1")
            masked = mask_comments(text)
            for m in reversed([m for m in qual.finditer(masked) if (m[1], m[2]) in renames]):
                text = text[:m.start(2)] + renames[m[1], m[2]] + text[m.end(2):]
            if len(text) != len(masked) or text != p.read_text(encoding="latin1"):
                p.write_text(text, encoding="latin1")
        cpps = affected(olds)
        # GCC reports an undeclared name once per function, so a file may need many passes: only the
        # files that still had errors are checked again
        while cpps:
            with ThreadPoolExecutor(a.jobs) as ex:
                found = {p: {e for e in r if e[3] in olds} for p, r in zip(cpps, ex.map(check, cpps))}
            cpps = [p for p in cpps if found[p]]
            left = fix(set().union(*found.values()), renames, shadowed, bases) if cpps else []
            if left:
                problems += left
                break
    for p in problems:
        print("problem:", p)
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
