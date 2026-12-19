#!/usr/bin/env python3
"""Write the source file of every `c`/`cpp` TU as INCLUDE_ASM / INCLUDE_RODATA stubs, shared by all
versions (`<tu>.c` for C, `<tu>.cpp` for the game's C++).

    tools/gen_c.py            create missing files and rewrite files that are still pure stubs
    tools/gen_c.py --check    report files that disagree with the atlas and the split asm

Needs `make split` for every version (it reads asm/<ver>/nonmatchings/). For a new TU, splat files
the asm under matchings/ until the source file exists: run gen_c, split again, then gen_c once more.

A TU's functions come from atlas/symbols.csv (`tu` column), in ROM order. Splat migrates each
function's .rodata into the function's asm file; .rodata it cannot migrate (shared by several
functions, or unreferenced) is a file of its own in the TU's nonmatchings folder and gets an
INCLUDE_RODATA stub, placed by address among the functions' migrated .rodata (the C object's
.rodata is emitted in include order; see version_items). Items missing from some versions are wrapped in
`#if defined(VERSION_...)`. A file that holds anything besides stubs (real C) is never rewritten;
--check then only verifies that every function and .rodata symbol is still covered. A file with
no INCLUDE_ASM/INCLUDE_RODATA left is complete and skipped (the ROM match checks it).
"""
from __future__ import annotations

import argparse
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools/atlas"))
import atlas  # noqa: E402

MACRO = {"us": "VERSION_US", "pal": "VERSION_PAL"}
STUB_LINE = re.compile(r'^\s*(#include "common.h"|INCLUDE_(ASM|RODATA)\("[^"]+", [\w.$]+\);|#if .*|#endif|)\s*$')
ADDR = re.compile(r"/\* [0-9A-F]+ ([0-9A-F]{8}) ")


def c_tus() -> dict[str, str]:
    """TU -> source file extension, for TUs that are `c`/`cpp` subsegments in at least one config."""
    out: dict[str, str] = {}
    for ver in atlas.VERSIONS:
        for ln in (ROOT / "config" / ver / f"splat.{ver}.yaml").read_text().splitlines():
            m = re.match(r"\s*- \[0x[0-9A-Fa-f]+, (c|cpp), ([^\]]+)\]", ln)
            if m and out.setdefault(m[2], m[1]) != m[1]:
                sys.exit(f"{m[2]}: `c` in one config, `cpp` in another")
    return out


def rodata_of(path: Path) -> int | None:
    """Address of the first .rodata item in an asm file (None if it has none)."""
    in_ro = False
    for ln in path.read_text(errors="replace").splitlines():
        if ln.startswith(".section"):
            in_ro = ln.split()[1].startswith(".rodata")
        elif in_ro and (m := ADDR.search(ln)):
            return int(m[1], 16)
    return None


def asm_dir(tu: str, ver: str) -> Path | None:
    for sub in ("nonmatchings", "matchings"):  # matchings/: the source file did not exist at split time
        if (d := ROOT / "asm" / ver / sub / tu).is_dir():
            return d
    return None


def items_of(tu: str, vfuncs: dict[str, list[str]]) -> tuple[list[tuple[str, str]], dict]:
    """The include sequence [(kind, name)] shared by every version, and the versions of each item.

    Functions go in ROM order (merged across versions). A loose .rodata file may go anywhere
    between the last function whose migrated .rodata lies below it and the first whose .rodata
    lies above it, in every version that has it (the object's .rodata is emitted in include
    order; splat migrates some labels in one version and not in another). It goes before its
    first user in that range, else at the range's start, and never before an earlier loose label."""
    funcs = merge(tu, {v: [("ASM", f) for f in fs] for v, fs in vfuncs.items()})
    names = [n for _, n in funcs]
    have = {it: [v for v in vfuncs if it[1] in vfuncs[v]] for it in funcs}
    text: dict[str, str] = {}
    bounds: dict[str, list[int]] = {}  # loose label -> [lo, hi] in function indices
    order: dict[str, list[tuple[int, str]]] = {}  # version -> its loose labels (address, name)
    for v, fs in vfuncs.items():
        d = asm_dir(tu, v)
        if d is None:
            sys.exit(f"asm/{v}/nonmatchings/{tu} missing: run `make split VERSION={v}`")
        fro = {}
        for f in fs:
            if (d / f"{f}.s").exists():
                fro[f] = rodata_of(d / f"{f}.s")
                text[f] = text.get(f, "") + (d / f"{f}.s").read_text(errors="replace")
        for p in sorted(d.glob("*.s")):
            if p.stem in fro or re.search(r"^glabel ", p.read_text(errors="replace"), re.M):
                continue
            addr = rodata_of(p)
            lo = max((names.index(f) + 1 for f in fs if fro.get(f) is not None and fro[f] < addr), default=0)
            hi = min((names.index(f) for f in fs if fro.get(f) is not None and fro[f] > addr), default=len(names))
            b = bounds.setdefault(p.stem, [0, len(names)])
            b[0], b[1] = max(b[0], lo), min(b[1], hi)
            order.setdefault(v, []).append((addr, p.stem))
            have[("RODATA", p.stem)] = have.get(("RODATA", p.stem), []) + [v]
    slot: dict[int, list[str]] = {}
    pos = 0
    loose = merge(tu, {v: [("RODATA", n) for _, n in sorted(ls)] for v, ls in order.items()})
    for _, name in loose:
        lo, hi = bounds[name]
        lo = max(lo, pos)
        if lo > hi:
            sys.exit(f"{tu}: no place for {name} that keeps every version's .rodata in address order")
        use = re.compile(rf"\b{re.escape(name)}\b")
        pos = next((i for i in range(lo, hi) if use.search(text.get(names[i], ""))), lo)
        slot.setdefault(pos, []).append(name)
    seq: list[tuple[str, str]] = []
    for i, f in enumerate(names):
        seq += [("RODATA", n) for n in slot.get(i, ())]
        seq.append(("ASM", f))
    seq += [("RODATA", n) for n in slot.get(len(names), ())]
    return seq, have


def c_only_rodata(tu: str, label: str, defined: set[str], vers: list[str]) -> bool:
    """A loose .rodata label referenced only by functions written in C (splat does not always
    migrate it into the function's own asm file)."""
    ref = re.compile(rf"%(?:hi|lo)\({re.escape(label)}\)")
    users = set()
    for ver in vers:
        for sub in ("nonmatchings", "matchings"):
            d = ROOT / "asm" / ver / sub / tu
            if d.is_dir():
                users |= {p.stem for p in d.glob("*.s") if p.stem != label and ref.search(p.read_text(errors="replace"))}
    return bool(users) and users <= defined


# a definition: `[static] type name(...) {` (C), `type Class::name(...) {` (C++, incl. ctor/dtor)
DEF = re.compile(r"^(?:static[ \t]+)?(?:[\w][\w \t\*&:]*?[ \t\*&])?((?:\w+::)*~?\w+)[ \t]*\([^;{}]*\)\s*(?:const\s*)?\{", re.M)
CLASS = re.compile(r"(Q\d|\d+)")


def mangled_class(m: str) -> tuple[str, str] | None:
    """The class of a GCC 2.x mangled class name at the start of m (`12Unk_800009F0...` or
    `Q23Foo3Bar...`), as `Foo::Bar`, and the rest of m."""
    if m.startswith("Q") and len(m) > 1 and m[1].isdigit():
        k, rest, parts = int(m[1]), m[2:], []
        for _ in range(k):
            n = re.match(r"\d+", rest)
            if not n:
                return None
            ln = int(n[0])
            parts.append(rest[len(n[0]):len(n[0]) + ln])
            rest = rest[len(n[0]) + ln:]
        return "::".join(parts), rest
    n = re.match(r"\d+", m)
    if not n:
        return None
    ln = int(n[0])
    return m[len(n[0]):len(n[0]) + ln], m[len(n[0]) + ln:]


def source_name(name: str) -> str | None:
    """How a C++ linker name is written where it is defined: `Class::Class`, `Class::~Class`,
    `Class::Method`, `Function`; `Class::` for a vtable (`_vt.<class>`, emitted with the class's
    first non-inline virtual). None for a plain C name."""
    if name.startswith("_vt."):
        c = mangled_class(name[4:])
        return c and f"{c[0]}::"
    if name.startswith("_._"):
        c = mangled_class(name[3:])
        return c and f"{c[0]}::~{c[0].split('::')[-1]}"
    if name.startswith("__") and (c := mangled_class(name[2:])):
        return f"{c[0]}::{c[0].split('::')[-1]}"
    if (m := re.match(r"(\w+?)__(F|Q\d|\d)", name)) and not name.startswith("__"):
        if m[2] == "F":
            return m[1]
        c = mangled_class(name[len(m[1]) + 2:])
        return c and f"{c[0]}::{m[1]}"
    return None


LABELED = re.compile(r"(~?\w+)\s*\((?:[^;{}()]|\([^;{}()]*\))*\)[^;{}]*?\basm\(\"([\w.$]+)\"\)\s*;")
COMMENT = re.compile(r"//[^\n]*|/\*.*?\*/", re.S)
CLASS_HEAD = re.compile(r"\b(?:class|struct)\s+(\w+)\s*(?::[^{;]*)?\{")


def asm_labels() -> dict[str, str]:
    """`Class::identifier` -> atlas name, for every method declared with an asm label in the
    headers (include/types, src/**.h)."""
    out = {}
    for h in list((ROOT / "include/types").rglob("*.h")) + list((ROOT / "src").rglob("*.h")):
        # comments blanked (same length), so `(...)` in a comment is not read as a declaration
        text = COMMENT.sub(lambda c: re.sub(r"[^\n]", " ", c[0]), h.read_text(errors="replace"))
        for m in CLASS_HEAD.finditer(text):
            depth, i = 1, m.end()
            while depth and i < len(text):
                depth += {"{": 1, "}": -1}.get(text[i], 0)
                i += 1
            for d in LABELED.finditer(text, m.end(), i):
                out[f"{m[1]}::{d[1]}"] = d[2]
    return out


def implemented(text: str) -> str:
    """Definitions in the headers a TU names in `#pragma implementation "x.h"` (the TU emits their
    inline members), as `Class::name() {` lines that defined_names reads."""
    out = []
    for h in re.findall(r'#pragma implementation "([^"]+)"', text):
        path = ROOT / "include/types" / h
        if not path.exists():
            continue
        body = COMMENT.sub(lambda c: re.sub(r"[^\n]", " ", c[0]), path.read_text(errors="replace"))
        body = re.sub(r"(?m)^[ \t]+", "", body)  # in-class definitions are indented
        out += [f"{d}() {{" for d in DEF.findall(body) if "::" in d]
        for m in CLASS_HEAD.finditer(body):
            depth, i = 1, m.end()
            while depth and i < len(body):
                depth += {"{": 1, "}": -1}.get(body[i], 0)
                i += 1
            out += [f"{m[1]}::{d}() {{" for d in DEF.findall(body, m.end(), i) if "::" not in d]
    return "\n".join(out)


_LABELS: dict[str, str] | None = None


def defined_names(text: str, names: set[str]) -> set[str]:
    """The atlas names among `names` that the source defines: a C function, a C++ method declared
    with an asm label (`virtual void vfunc3() asm("func_<vram>");` in its class), or a mangled
    name whose demangled form is defined; a vtable counts once any method of its class is defined."""
    global _LABELS
    if _LABELS is None:
        _LABELS = asm_labels()
    defs = set(DEF.findall(text))
    defs |= {_LABELS[d] for d in list(defs) if d in _LABELS}
    plain = {d.split("::")[-1] for d in defs}
    out = set()
    for n in names:
        src = source_name(n)
        if src is None:
            if n in plain:
                out.add(n)
        elif src.endswith("::"):
            if any(d.startswith(src) for d in defs):
                out.add(n)
        elif src in defs:
            out.add(n)
    return out


def object_names(tu: str, src: Path, vers: list[str]) -> set[str]:
    """Symbols the TU's built objects define, for objects newer than the source: what the compiler
    emits without a definition gen_c can read (an implicit destructor or vtable under `#pragma
    implementation`, a copy carrying a member's linker name). Empty before the first build."""
    out: set[str] = set()
    for ver in vers:
        obj = ROOT / "build" / ver / f"{tu}.o"
        if not obj.exists() or obj.stat().st_mtime < src.stat().st_mtime:
            continue
        r = subprocess.run(["mips-linux-gnu-nm", "--defined-only", str(obj)], capture_output=True, text=True)
        out |= {ln.split()[-1] for ln in r.stdout.splitlines() if len(ln.split()) == 3}
    return out


def merge(tu: str, seqs: dict[str, list]) -> list:
    """Merge each version's order into one sequence (shared items must agree on order)."""
    out: list = []
    for ver, vs in seqs.items():
        prev = None
        for it in vs:
            if it not in out:
                out.insert(out.index(prev) + 1 if prev is not None else 0, it)
            prev = it
        shared = [it for it in out if it in vs]
        if shared != vs:
            sys.exit(f"{tu}: order differs in {ver}: {[x for x, y in zip(shared, vs) if x != y][:2]}")
    return out


def guard(have: list[str], tu_vers: list[str]) -> str | None:
    if len(have) == len(tu_vers):
        return None
    lack = [v for v in tu_vers if v not in have]
    if len(have) <= len(lack):
        return " || ".join(f"defined({MACRO[v]})" for v in have)
    return " && ".join(f"!defined({MACRO[v]})" for v in lack)


def render(tu: str, items: list, have: dict, tu_vers: list[str]) -> str:
    lines = ['#include "common.h"', ""]
    cur = None
    for it in items:
        g = guard(have[it], tu_vers)
        if g != cur:
            if cur is not None:
                lines.append("#endif")
            if g is not None:
                lines.append(f"#if {g}")
            cur = g
        lines.append(f'INCLUDE_{it[0]}("{tu}", {it[1]});')
        lines.append("")
    if cur is not None:
        if lines[-1] == "":
            lines.pop()
        lines.append("#endif")
        lines.append("")
    return "\n".join(lines).rstrip("\n") + "\n"


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--check", action="store_true")
    a = ap.parse_args()

    rows = atlas.read_csv(atlas.SYMBOLS, atlas.SYM_FIELDS)
    tus = {r["tu"]: r for r in atlas.read_csv(atlas.TUS, atlas.TU_FIELDS)}
    # static C++ names (vtable, destructor, method), or static rows noted as a local copy: copies
    # the compiler emits for a class whose virtuals are all inline or pure
    local_copies = {r["name"] for r in rows if r["scope"] == "static"
                    and (source_name(r["name"]) or r["notes"].startswith("local copy"))}
    literals = {r["name"] for r in rows if r["scope"] == "literal"}
    written = problems = 0
    for tu, ext in c_tus().items():
        path = ROOT / f"{tu}.{ext}"
        if path.exists() and not re.search(r"\bINCLUDE_(ASM|RODATA)\(", path.read_text()):
            continue  # complete C (no stubs left): the build's ROM match checks it
        tu_vers = [v for v in atlas.VERSIONS if tus[tu][v]]
        fs = [r for r in rows if r["kind"] == "func" and r["tu"] == tu]
        vfuncs = {v: [r["name"] for r in sorted((r for r in fs if r[v]), key=lambda r: int(r[v], 16))]
                  for v in tu_vers}
        items, have = items_of(tu, vfuncs)
        if not items:
            print(f"{tu}: no functions in the atlas")
            problems += 1
            continue
        text = render(tu, items, have, tu_vers)
        old = path.read_text() if path.exists() else None
        stub_only = old is not None and all(STUB_LINE.match(l) for l in old.splitlines())
        if a.check:
            if old is None:
                print(f"{tu}: missing {path.relative_to(ROOT)}")
                problems += 1
            elif stub_only:
                if old != text:
                    print(f"{path.relative_to(ROOT)}: stubs out of date (run tools/gen_c.py)")
                    problems += 1
            else:
                stubs = set(re.findall(r'INCLUDE_(?:ASM|RODATA)\("[^"]+", ([\w.$]+)\)', old))
                defined = defined_names(old + "\n" + implemented(old), {name for _, name in items})
                # compiler-made local copies (atlas scope static: a vtable or an implicit
                # destructor of a class the TU constructs) have no definition in the source
                defined |= {r["name"] for r in rows if r["tu"] == tu and r["scope"] == "static"
                            and "local copy" in r["notes"]}
                # a placeholder whose C++ name waits for a rename, given first in its notes
                # (`_vt.12Unk_80002A08 (rename pending)`): defined when that name is
                pending = {r["name"]: r["notes"].split()[0] for r in rows
                           if r["tu"] == tu and "(rename pending)" in r["notes"]}
                defined |= {n for n, m in pending.items() if defined_names(old, {m})}
                # whatever the matching build's objects define (stubs included, which count anyway)
                defined |= object_names(tu, path, tu_vers)
                for kind, name in items:
                    if kind == "RODATA" and name not in stubs and c_only_rodata(tu, name, defined, tu_vers):
                        continue  # data of a C function (e.g. a local array's initializer): cc1n64 emits it
                    if kind == "RODATA" and name in literals:
                        continue  # compiler-placed (atlas scope literal): no C names it
                    if name not in stubs and name in local_copies:
                        continue  # the compiler's local copy of a header class's vtable or inline member
                    if name not in stubs and name not in defined and not (kind == "RODATA" and name in old):
                        print(f"{path.relative_to(ROOT)}: {name} neither included nor defined")
                        problems += 1
            continue
        if old is None or (stub_only and old != text):
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(text)
            written += 1
    print(f"gen_c: {problems} problem(s)" if a.check else f"gen_c: {written} file(s) written")
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
