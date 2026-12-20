#!/usr/bin/env python3
"""Atlas CLI: the only sanctioned way to generate symbol files and rename symbols.

    atlas.py gen                     regenerate config/<ver>/symbol_addrs.txt and const_syms.ld for every version
    atlas.py lint                    consistency checks across atlas/, src/, config/
    atlas.py show <name|0xADDR>      print atlas rows matching a name or address (any version)
    atlas.py rename OLD NEW "why" [--tentative]
                                     rename in symbols.csv, journal it, rewrite src/include/docs
    atlas.py rename --map FILE       same for many: TSV lines `old new status why` (status named|tentative|lib)
    atlas.py class-rename OLD NEW "why"  (or: class-rename --map FILE, TSV `old new status why`)
                                     rename a C++ class: atlas rows carrying its mangling (and
                                     OLD_Suffix helpers), source spelling, include/types header
    atlas.py reconcile               re-apply every journaled rename to the tree (idempotent)
    atlas.py tus [--fix]             check tus.csv .text ranges against every splat config (--fix fills blanks)
                                     and that TUs linked out of us order carry "moved in <ver>" in notes
    atlas.py absorb BASE SIZE [ELEM ...]
                                     make BASE one object of SIZE bytes: set its size and delete the rows
                                     of the labels inside it (each at the same offset in every version);
                                     with no ELEM, every row inside it. The C then uses BASE's fields
    atlas.py tu-rename OLD NEW "why" rename a TU id (= its source path) everywhere, journaled;
                                     or: tu-rename --map FILE (TSV lines `old new why`)

See atlas/README.md for the protocol.
"""
from __future__ import annotations

import csv
import datetime
import difflib
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
ATLAS = ROOT / "atlas"
SYMBOLS = ATLAS / "symbols.csv"
TUS = ATLAS / "tus.csv"
RENAMES = ATLAS / "renames.csv"

VERSIONS = ["us", "pal"]
SYM_FIELDS = ["name", "kind", "seg", *VERSIONS, "size", "tu", "scope", "status", "notes"]
# segsym: a segment symbol the splat linker script defines (`seg3_ROM_START`); code builds its value
# end: the label after the last byte of its TU's binary object (`rspbootTextEnd`); splat writes it there
KINDS = {"func", "text", "data", "rodata", "bss", "const", "segsym", "end"}
# kinds that label no object: they may share an address with one, and with each other
PLACE_KINDS = {"const", "segsym", "end"}
SCOPES = {"", "static", "global", "literal"}
STATUSES = {"lib", "named", "tentative", "auto"}
REN_FIELDS = ["date", "old", "new", "reason"]
TU_FIELDS = ["tu", "category", *VERSIONS, "status", "notes"]
CODE_TYPES = {"asm", "c", "cpp", "hasm", "textbin", "ultralib"}

# Trees that rename/reconcile rewrite. asm/ and build/ are regenerated, never edited.
REWRITE_DIRS = ["src", "lib", "boot", "include", "docs", "research"]
# The roadmap, pass plans and merge notes record names as they were: renames leave them alone.
REWRITE_SKIP = ("docs/roadmap.md", "research/decomp/pass*", "research/naming/*")
REWRITE_EXT = {".c", ".cpp", ".h", ".hpp", ".inc", ".md", ".txt", ".s", ".csv", ".tsv"}

# Symbol names are linker names: C++ symbols keep their SN (cfront-style) mangling, which uses
# `.` (`_._4Heap`, `_vt.4Heap`) and `$` besides identifier characters.
NAME = r"[A-Za-z_.$][A-Za-z0-9_.$]*"
WORD = r"(?<![A-Za-z0-9_.$]){}(?![A-Za-z0-9_.$])"
PLACEHOLDER_NAME = re.compile(r"(?:func|D|jtbl)_")
NAME_RUN = re.compile(r"[A-Za-z0-9_.$]+")
OBJECT_NAME = re.compile(r"(?<![A-Za-z0-9_.$])[A-Za-z0-9_]+(?=\.[A-Za-z_])")


def read_csv(path: Path, fields: list[str]) -> list[dict]:
    if not path.exists():
        return []
    with path.open(newline="") as f:
        rows = list(csv.DictReader(f))
    for r in rows:
        for k in fields:
            r[k] = (r.get(k) or "").strip()
    return rows


def write_csv(path: Path, fields: list[str], rows: list[dict]) -> None:
    with path.open("w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=fields, lineterminator="\n")
        w.writeheader()
        for r in rows:
            w.writerow({k: r.get(k, "") for k in fields})


def sort_key(r: dict):
    """Main-segment rows by address, then each overlay's rows (seg column) by address."""
    for v in VERSIONS:
        if r[v]:
            return (r["seg"], 0, int(r[v], 16), r["name"])
    return (r["seg"], 1, 0, r["name"])


# ----------------------------------------------------------------------------- gen
GEN_GROUPS = [  # (heading, test); a symbol goes in the first group that takes it
    ("functions: game", lambda r: r["kind"] == "func" and not r["tu"].startswith("lib/")),
    ("functions: libraries", lambda r: r["kind"] == "func"),
    (".rodata", lambda r: r["kind"] == "rodata"),
    (".data", lambda r: r["kind"] == "data"),
    (".bss: static", lambda r: r["kind"] == "bss" and r["scope"] == "static"),
    (".bss: common (global)", lambda r: r["kind"] == "bss" and r["scope"] == "global"),
    (".bss: static or common not known yet", lambda r: r["kind"] == "bss"),
    ("RSP microcode (textbin labels)", lambda r: r["kind"] == "text"),
    ("segment symbols (defined by the linker script)", lambda r: r["kind"] == "segsym"),
    ("constants (addresses code builds, not symbols)", lambda r: True),
]


def splat_rows(rows: list[dict], ver: str) -> list[dict]:
    """The rows symbol_addrs.txt gives splat: every row with an address in ver, but an `end` (an
    attribute of its object's row) and a const or segsym at a label's address, which only the linker
    files define (`sinf` = `__sinf`)."""
    labelled = {(r["seg"], int(r[ver], 16)) for r in rows if r[ver] and r["kind"] not in PLACE_KINDS}
    return [r for r in rows if r[ver] and r["kind"] != "end"
            and not (r["kind"] in PLACE_KINDS and (r["seg"], int(r[ver], 16)) in labelled)]


def end_of(rows: list[dict], end: dict, ver: str) -> dict | None:
    """The row of the object an `end` row closes: its TU's last label before it."""
    a = int(end[ver], 16)
    return max((r for r in rows if r["tu"] == end["tu"] and r["kind"] in ("text", "data", "rodata") and r[ver]
                and int(r[ver], 16) < a), key=lambda r: int(r[ver], 16), default=None)


def cmd_gen(check: bool = False) -> int:
    """Write every version's symbol_addrs.txt and const_syms.ld; with check, write nothing and
    return the number of files that differ from what gen would write."""
    rows = read_csv(SYMBOLS, SYM_FIELDS)
    stale = 0
    for ver in VERSIONS:
        out = ROOT / "config" / ver / "symbol_addrs.txt"
        ends = {o["name"]: r["name"] for r in rows if r["kind"] == "end" and r[ver]
                if (o := end_of(rows, r, ver))}
        lines = [
            "// GENERATED by tools/atlas/atlas.py gen from atlas/symbols.csv -- DO NOT EDIT.",
            "// Change names/addresses in atlas/symbols.csv (or `atlas.py rename`) and regenerate.",
        ]
        groups: list[list[dict]] = [[] for _ in GEN_GROUPS]
        for r in sorted(splat_rows(rows, ver), key=lambda r: int(r[ver], 16)):
            groups[next(i for i, (_, test) in enumerate(GEN_GROUPS) if test(r))].append(r)
        n = 0
        for (heading, _), group in zip(GEN_GROUPS, groups):
            if not group:
                continue
            lines += ["", f"// ---- {heading} ({len(group)}) ----"]
            for r in group:
                attrs = []
                if r["kind"] == "func":
                    attrs.append("type:func")
                elif r["kind"] == "const":
                    attrs.append("ignore:true")
                elif r["kind"] == "segsym":
                    attrs.append("absolute:True")
                size = r["size"]
                if size:
                    attrs.append(f"size:{size}")
                if r["name"] in ends:
                    attrs.append(f"name_end:{ends[r['name']]}")
                if r["seg"]:
                    attrs.append(f"segment:{r['seg']}")
                suffix = f" // {' '.join(attrs)}" if attrs else ""
                lines.append(f"{r['name']} = 0x{int(r[ver], 16):08X};{suffix}")
                n += 1
        for out, text in ((out, "\n".join(lines) + "\n"),
                          (ROOT / "config" / ver / "const_syms.ld", const_syms(rows, ver))):
            if check:
                if not out.exists() or out.read_text() != text:
                    print(f"{out.relative_to(ROOT)} is out of date: run tools/atlas/atlas.py gen")
                    stale += 1
                continue
            out.write_text(text)
            if out.name == "symbol_addrs.txt":
                print(f"wrote {out.relative_to(ROOT)} ({n} symbols)")
    return stale


def const_syms(rows: list[dict], ver: str) -> str:
    """The linker definitions of the `const` rows (splat never labels them, C code may name them)
    and of the `literal` rows: compiler-placed literals the C writes as literals, defined here so
    the asm still built (parked functions) can reach them by their label."""
    lines = ["/* GENERATED by tools/atlas/atlas.py gen from atlas/symbols.csv -- DO NOT EDIT. */"]
    for r in sorted((r for r in rows if r[ver] and (r["kind"] == "const" or r["scope"] == "literal")),
                    key=lambda r: int(r[ver], 16)):
        lines.append(f"{r['name']} = 0x{int(r[ver], 16):08X};")
    return "\n".join(lines) + "\n"


# ---------------------------------------------------------------------------- lint
STRUCT_DEF = re.compile(r"^\s*(typedef\s+)?(struct|union|enum|class)\s+\w*\s*(:[^{;]*)?\{", re.M)
EXTERN_FUNC = re.compile(r"^\s*extern\s+[^;=()]+\([^;]*\)\s*;", re.M)


def cmd_lint() -> int:
    errs: list[str] = []
    warns: list[str] = []
    rows = read_csv(SYMBOLS, SYM_FIELDS)
    tus = {r["tu"] for r in read_csv(TUS, ["tu"])}

    names: dict[str, int] = {}
    addrs: dict[tuple[str, int], str] = {}
    for i, r in enumerate(rows, start=2):
        where = f"symbols.csv:{i}"
        if not re.fullmatch(NAME, r["name"]):
            errs.append(f"{where}: bad name {r['name']!r}")
        if r["name"] in names:
            errs.append(f"{where}: duplicate name {r['name']} (also line {names[r['name']]})")
        names[r["name"]] = i
        if r["kind"] not in KINDS:
            errs.append(f"{where}: kind must be one of {sorted(KINDS)}")
        if r["scope"] not in SCOPES:
            errs.append(f"{where}: scope must be blank, static, global or literal")
        if r["status"] not in STATUSES:
            errs.append(f"{where}: status must be one of {sorted(STATUSES)}")
        if not any(r[v] for v in VERSIONS):
            errs.append(f"{where}: {r['name']} has no address in any version")
        for v in VERSIONS:
            if not r[v]:
                continue
            try:
                a = int(r[v], 16)
            except ValueError:
                errs.append(f"{where}: bad {v} address {r[v]!r}")
                continue
            if r["kind"] in PLACE_KINDS:
                if r["kind"] == "end" and end_of(rows, r, v) is None:
                    errs.append(f"{where}: {r['name']}: no {v} object of {r['tu'] or 'a blank tu'} before this end")
                continue
            key = (v, r["seg"], a)
            if key in addrs:
                errs.append(f"{where}: {v} {r['seg'] or 'main'} 0x{a:08X} also used by {addrs[key]}")
            addrs[key] = r["name"]
        if r["tu"] and r["tu"] not in tus:
            warns.append(f"{where}: tu {r['tu']!r} not in tus.csv")

    # A literal row is a compiler-placed literal the C writes as a literal: no C names it.
    literals = {r["name"] for r in rows if r["scope"] == "literal"}
    for r in rows:
        if r["scope"] == "literal" and r["kind"] != "rodata":
            errs.append(f"{r['name']}: scope literal needs kind rodata")
    if literals:
        word = re.compile(r"\b(" + "|".join(sorted(literals)) + r")\b")
        for c in sorted([*(ROOT / "src").rglob("*.[ch]"), *(ROOT / "src").rglob("*.[ch]pp"),
                        *(ROOT / "include").rglob("*.h")]):
            for n, ln in enumerate(c.read_text(errors="replace").splitlines(), 1):
                code = re.sub(r"/\*.*?\*/|//.*", "", ln)
                m = word.search(code)
                if m:
                    errs.append(f"{c.relative_to(ROOT)}:{n}: {m[1]} is a literal row (scope literal): "
                                "write the literal")

    # Types and prototypes live only in headers (include/types/, a TU's <tu>.h). A .c file may
    # define file-local (static) things, but no struct/union/enum bodies or extern prototypes.
    for c in sorted([*(ROOT / "src").rglob("*.c"), *(ROOT / "src").rglob("*.cpp")]):
        text = c.read_text(errors="replace")
        rel = c.relative_to(ROOT)
        for m in STRUCT_DEF.finditer(text):
            line = text.count("\n", 0, m.start()) + 1
            errs.append(f"{rel}:{line}: struct/union/enum defined in a .c file (put it in a header)")
        for m in EXTERN_FUNC.finditer(text):
            line = text.count("\n", 0, m.start()) + 1
            errs.append(f"{rel}:{line}: extern prototype in a .c file (put it in the TU header)")

    # Generated symbol files must be in sync.
    for ver in VERSIONS:
        p = ROOT / "config" / ver / "symbol_addrs.txt"
        n = len(splat_rows(rows, ver))
        if not p.exists():
            errs.append(f"{p.relative_to(ROOT)} missing (run atlas.py gen)")
            continue
        have = sum(1 for ln in p.read_text().splitlines() if "=" in ln and not ln.startswith("//"))
        if have != n:
            errs.append(f"{p.relative_to(ROOT)} stale ({have} vs {n} atlas rows; run atlas.py gen)")
        p = ROOT / "config" / ver / "const_syms.ld"
        if not p.exists() or p.read_text() != const_syms(rows, ver):
            errs.append(f"{p.relative_to(ROOT)} stale (run atlas.py gen)")

    # TU registry must agree with the splat configs.
    for ver in VERSIONS:
        cfg = config_text_ranges(ver)
        for r in read_csv(TUS, TU_FIELDS):
            if r[ver] and r["tu"] in cfg and r[ver] != cfg[r["tu"]]:
                errs.append(f"tus.csv: {r['tu']} {ver} {r[ver]} != config {cfg[r['tu']]} (atlas.py tus)")
            elif r["tu"] in cfg and not r[ver]:
                errs.append(f"tus.csv: {r['tu']} {ver} blank but config has {cfg[r['tu']]} (atlas.py tus --fix)")
        known = {r["tu"] for r in read_csv(TUS, TU_FIELDS)}
        for tu in cfg:
            if tu not in known:
                errs.append(f"tus.csv: config/{ver} TU {tu} missing from tus.csv")
    errs += tu_order_problems(read_csv(TUS, TU_FIELDS))

    for w in warns:
        print("warn:", w)
    if cmd_gen(check=True):
        errs.append("generated symbol files are out of date (tools/atlas/atlas.py gen)")
    for e in errs:
        print("error:", e)
    print(f"lint: {len(errs)} error(s), {len(warns)} warning(s), {len(rows)} symbols")
    return 1 if errs else 0


# --------------------------------------------------------------------- show/rename
def cmd_show(q: str) -> int:
    rows = read_csv(SYMBOLS, SYM_FIELDS)
    hits = []
    if q.lower().startswith("0x"):
        a = int(q, 16)
        hits = [r for r in rows if any(r[v] and int(r[v], 16) == a for v in VERSIONS)]
    else:
        hits = [r for r in rows if r["name"] == q] or [r for r in rows if q.lower() in r["name"].lower()]
    for r in hits:
        print(", ".join(f"{k}={r[k]}" for k in SYM_FIELDS if r[k]))
    return 0 if hits else 1


C_EXT = {".c", ".cpp", ".h", ".hpp", ".inc"}
C_STRING = re.compile(r'"(?:[^"\\\n]|\\.)*"')
C_ASM_LINE = re.compile(r"^[ \t]*INCLUDE_(?:ASM|RODATA)\(.*$", re.M)


def linker_only(name: str) -> bool:
    """A name C/C++ source cannot spell as an identifier: SN-mangled (`_vt.12X`, `__12X`,
    `f__12XFl`) or holding `.`/`$`. Source refers to it only through asm labels, `.set` lines and
    INCLUDE_ASM/INCLUDE_RODATA arguments."""
    return bool(re.search(r"[.$]|__(?:\d|F|C|Q\d)", name))


def word_sub(pairs: dict[str, str]):
    """Many whole-name replacements: each run of name characters is looked up whole, so a name never
    matches inside a longer one. TU ids (`src/main/x`), the journal's other names, go first."""
    if not pairs:
        return lambda t: t
    # a plain name may be followed by a member access (`gHeapPool.bind(`): a dot after it does not
    # make it part of a longer linker name
    plain = {k: v for k, v in pairs.items() if not linker_only(k)}
    whole, member = NAME_RUN, OBJECT_NAME
    tus = "|".join(re.escape(k) for k in sorted(pairs, key=len, reverse=True) if not NAME_RUN.fullmatch(k))
    if tus:
        whole = re.compile(WORD.format(f"(?:{tus})") + "|" + NAME_RUN.pattern)
        member = re.compile(rf"(?<![A-Za-z0-9_.$])(?:{tus})(?=\.[A-Za-z_])|{OBJECT_NAME.pattern}")

    def sub(t):
        t = whole.sub(lambda m: pairs.get(m.group(0), m.group(0)), t)
        return member.sub(lambda m: plain.get(m.group(0), m.group(0)), t) if plain else t
    return sub


def rewrite_tree(pairs: list[tuple[str, str]], keep_prose: bool = False) -> int:
    """Rewrite old names to new across the tree. In C/C++ files a rename to a linker-only name
    (a placeholder becoming its mangled name) touches only string literals and INCLUDE_ASM lines:
    the C++ spelling of the method or vtable stays as the compiler wants it. `keep_prose` leaves
    such spellings (`getLink`) alone in the .md files too, placeholders (`func_<vram>`) excepted."""
    everywhere = word_sub(dict(pairs))
    prose = word_sub({o: n for o, n in pairs if not linker_only(n) or linker_only(o)
                      or PLACEHOLDER_NAME.match(o)}) if keep_prose else everywhere
    plain = word_sub({o: n for o, n in pairs if not linker_only(n) or linker_only(o)})
    linker = word_sub({o: n for o, n in pairs if linker_only(n) and not linker_only(o)})
    changed = 0
    for d in REWRITE_DIRS:
        base = ROOT / d
        if not base.exists():
            continue
        for p in base.rglob("*"):
            if not p.is_file() or p.suffix not in REWRITE_EXT:
                continue
            if any(p.relative_to(ROOT).match(g) for g in REWRITE_SKIP):
                continue
            text = p.read_text(errors="replace")
            if p.suffix in C_EXT:
                new = plain(text)
                new = C_STRING.sub(lambda m: linker(m.group(0)), new)
                new = C_ASM_LINE.sub(lambda m: linker(m.group(0)), new)
            else:
                new = prose(text) if p.suffix == ".md" else everywhere(text)
            if new != text:
                p.write_text(new)
                changed += 1
    return changed


def journal(items: list[tuple[str, str, str]]) -> None:
    log = read_csv(RENAMES, REN_FIELDS)
    today = datetime.date.today().isoformat()
    log.extend({"date": today, "old": o, "new": n, "reason": why} for o, n, why in items)
    write_csv(RENAMES, REN_FIELDS, log)


def cmd_rename(items: list[tuple[str, str, str, str]]) -> int:
    """items: (old, new, status, why). status '' keeps lib/named/tentative and turns auto into named,
    except for a name built on a placeholder class (`_vt.12Unk_800009F0`), which stays auto."""
    rows = read_csv(SYMBOLS, SYM_FIELDS)
    by_name = {r["name"]: r for r in rows}
    for old, new, status, _ in items:
        if not re.fullmatch(NAME, new):
            print(f"bad new name {new!r}")
            return 1
        if new in by_name:
            print(f"{new} already exists in symbols.csv; merge by hand")
            return 1
        if old not in by_name:
            print(f"{old} not in symbols.csv")
            return 1
        if status and status not in STATUSES - {"auto"}:
            print(f"bad status {status!r}")
            return 1
        r = by_name.pop(old)
        r["name"] = new
        by_name[new] = r
        if status:
            r["status"] = status
        elif r["status"] == "auto" and not re.search(r"\dUnk_[0-9A-F]{8}", new):
            r["status"] = "named"
    write_csv(SYMBOLS, SYM_FIELDS, sorted(rows, key=sort_key))
    journal([(o, n, why) for o, n, _, why in items])
    n = rewrite_tree([(o, nw) for o, nw, _, _ in items])
    cmd_gen()
    print(f"renamed {len(items)} symbol(s); rewrote {n} file(s)")
    return 0


def mangled_with_class(name: str, old: str, new: str) -> str:
    """`name` with every SN-mangled class token `<len><old...>` (the class or an `old_Suffix`
    helper of it) spelled for `new`, its length prefix recomputed."""
    out, i = [], 0
    for m in re.finditer(r"(?<!\d)(\d+)(?=" + re.escape(old) + ")", name):
        n = int(m.group(1))
        tok = name[m.end():m.end() + n]
        if m.start() < i or len(tok) != n or not re.fullmatch(re.escape(old) + r"(?:_\w*)?", tok):
            continue
        t = new + tok[len(old):]
        out.append(name[i:m.start()] + f"{len(t)}{t}")
        i = m.end() + n
    return "".join(out) + name[i:]


def header_stem(cls: str) -> str:
    """include/types/ file stem of a class: `unk_<vram>[_suffix]` for a placeholder, else snake_case."""
    if cls.startswith("Unk_"):
        return "unk_" + cls[4:]
    return re.sub(r"(?<=[a-z0-9])(?=[A-Z])|(?<=[A-Z])(?=[A-Z][a-z])", "_", cls).lower()


def cmd_class_rename(old: str, new: str, why: str) -> int:
    return cmd_class_rename_map([(old, new, "", why)])


def cmd_class_rename_map(items: list[tuple[str, str, str, str]]) -> int:
    """Rename C++ classes, items (old, new, status, why): every atlas row whose mangled name carries
    one (or an `old_Suffix` helper class not renamed itself), its spelling in source and docs, and
    its header include/types/[dir/]<old stem>.h (moved to <new stem>.h, include guard too). Longer
    old names go first, so a helper named in the same batch keeps its own new name."""
    order = sorted(items, key=lambda i: len(i[0]), reverse=True)
    rows = read_csv(SYMBOLS, SYM_FIELDS)
    status = {o: s for o, _, s, _ in items}
    ren = []
    for r in rows:
        name, why, st = r["name"], "", ""
        for o, n, s, w in order:
            m = mangled_with_class(name, o, n)
            if m != name:
                name, why, st = m, why or w, st or s
        if name != r["name"]:
            ren.append((r["name"], name, st, why))
    if ren and cmd_rename(ren):
        return 1
    types = ROOT / "include" / "types"
    hdr: dict[str, str] = {}
    for o, n, _, _ in order:
        for stem in dict.fromkeys([header_stem(o), o.lower()]):
            hits = list(types.rglob(f"{stem}.h"))
            if len(hits) == 1:
                dst = hits[0].with_name(f"{header_stem(n)}.h")
                if dst.exists():
                    print(f"{dst} exists; merge by hand")
                    return 1
                subprocess.run(["git", "mv", str(hits[0]), str(dst)], cwd=ROOT, check=True)
                hdr[stem] = header_stem(n)
                break
    alt = "|".join(re.escape(o) for o, _, _, _ in order)
    # a member qualification (`obj.Base::f()`) may follow a `.`; a mangled name never has `::`
    rx = re.compile(r"(?:(?<![A-Za-z0-9_.$])|(?<=\.)(?=(?:" + alt + r")::))(?:" + alt + r")(?![A-Za-z0-9.$])")
    cmap = {o: n for o, n, _, _ in items}
    hx = re.compile(r"\b(" + "|".join(map(re.escape, sorted(hdr, key=len, reverse=True))) + r")\.h\b") if hdr else None
    gx = re.compile(r"\b(" + "|".join(re.escape(s.upper()) for s in sorted(hdr, key=len, reverse=True)) + r")_H\b") if hdr else None
    gmap = {s.upper(): n.upper() for s, n in hdr.items()}
    changed = 0
    for d in REWRITE_DIRS:
        for p in (ROOT / d).rglob("*") if (ROOT / d).exists() else []:
            if not p.is_file() or p.suffix not in REWRITE_EXT:
                continue
            if any(p.relative_to(ROOT).match(g) for g in REWRITE_SKIP):
                continue
            text = p.read_text(errors="replace")
            nw = rx.sub(lambda m: cmap[m[0]], text)
            if hx:
                nw = hx.sub(lambda m: hdr[m[1]] + ".h", nw)
                nw = gx.sub(lambda m: gmap[m[1]] + "_H", nw)
            if nw != text:
                p.write_text(nw)
                changed += 1
    journal([(o, n, w) for o, n, _, w in items])
    print(f"{len(items)} class(es): {len(ren)} atlas row(s), {len(hdr)} header(s); rewrote {changed} file(s)")
    return 0


def cmd_absorb(base: str, size: str, elems: list[str]) -> int:
    rows = read_csv(SYMBOLS, SYM_FIELDS)
    by = {r["name"]: r for r in rows}
    if base not in by:
        print(f"absorb: no row {base}")
        return 1
    b = by[base]
    n = int(size, 16)
    vers = [v for v in VERSIONS if b[v]]
    inside = [r for r in rows if r is not b and r["seg"] == b["seg"] and r[VERSIONS[0]] and b[VERSIONS[0]]
              and 0 < int(r[VERSIONS[0]], 16) - int(b[VERSIONS[0]], 16) < n]
    names = elems or [r["name"] for r in inside]
    bad = 0
    for e in names:
        r = by.get(e)
        if r is None or r["seg"] != b["seg"]:
            print(f"absorb: no row {e} in {base}'s segment")
            bad += 1
            continue
        offs = {v: int(r[v], 16) - int(b[v], 16) for v in vers if r[v]}
        if [v for v in vers if r[v]] != vers or len(set(offs.values())) != 1 or not 0 < offs[vers[0]] < n:
            print(f"absorb: {e} is not inside {base} at one offset in every version: {offs}")
            bad += 1
        elif r["tu"] and r["tu"] != b["tu"]:
            print(f"absorb: {e} has tu {r['tu']}, {base} has {b['tu'] or '(none)'}")
            bad += 1
    if bad:
        return 1
    b["size"] = f"0x{n:X}"
    drop = set(names)
    write_csv(SYMBOLS, SYM_FIELDS, [r for r in rows if r["name"] not in drop])
    left = [r["name"] for r in inside if r["name"] not in drop]
    print(f"absorb: {base} size 0x{n:X}, removed {len(drop)} rows" + (f"; still inside: {' '.join(left)}" if left else ""))
    return 0


def cmd_reconcile() -> int:
    log = read_csv(RENAMES, REN_FIELDS)
    # Follow chains (a->b, b->c) so stale references to any earlier name land on the latest.
    final: dict[str, str] = {}
    names: dict[str, set[str]] = {}  # latest name -> the earlier names that lead to it
    for r in log:
        old, new = r["old"], r["new"]
        names.get(final.get(old), set()).discard(old)
        moved = names.pop(old, set()) | {old}
        final.update(dict.fromkeys(moved, new))
        names.setdefault(new, set()).update(moved)
    # A name given to another symbol later (a -> b, then c -> a) is live again: leave it alone.
    live = {r["name"] for r in read_csv(SYMBOLS, SYM_FIELDS)}
    final = {k: v for k, v in final.items() if k not in live}
    n = rewrite_tree(list(final.items()), keep_prose=True)
    print(f"reconcile: {len(final)} journaled rename(s); rewrote {n} file(s)")
    return 0


# ------------------------------------------------------------------------------ tus
SUBSEG = re.compile(r"^\s+- \[0x([0-9A-Fa-f]+),\s*(\.?\w+)(?:,\s*([\w/.]+))?")


def config_text_ranges(ver: str) -> dict[str, str]:
    """TU id -> 'START-END' (.text ROM range) from config/<ver>/splat.<ver>.yaml code subsegments."""
    subs = []
    for ln in (ROOT / "config" / ver / f"splat.{ver}.yaml").read_text().splitlines():
        m = SUBSEG.match(ln)
        if m:
            subs.append((int(m.group(1), 16), m.group(2), m.group(3)))
    out = {}
    for i, (start, typ, name) in enumerate(subs):
        if typ in CODE_TYPES and name and i + 1 < len(subs):
            out[name] = f"{start:X}-{subs[i + 1][0]:X}"
    return out


def tu_order_problems(rows: list[dict]) -> list[str]:
    """TUs whose .text lies out of us link order in another version (outside the longest common
    order) must say so in notes: `moved in <ver>`. TUs absent from a version have a blank range."""
    def order(ver):
        return [r["tu"] for r in sorted((r for r in rows if r[ver] and r["us"]),
                                        key=lambda r: int(r[ver].split("-")[0], 16))]
    notes = {r["tu"]: r["notes"] for r in rows}
    us, out = order("us"), []
    for ver in VERSIONS:
        other = order(ver)
        for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, us, other, autojunk=False).get_opcodes():
            for tu in other[j1:j2] if tag in ("insert", "replace") else []:
                if f"moved in {ver}" not in notes[tu]:
                    out.append(f"tus.csv: {tu} is linked out of us order in {ver}; add `moved in {ver}: ...` to notes")
    return out


def cmd_tus(fix: bool) -> int:
    rows = read_csv(TUS, TU_FIELDS)
    by_tu = {r["tu"]: r for r in rows}
    problems = filled = 0
    for ver in VERSIONS:
        cfg = config_text_ranges(ver)
        for tu, rng in cfg.items():
            r = by_tu.get(tu)
            if r is None:
                print(f"{ver}: {tu} ({rng}) in config but not in tus.csv")
                problems += 1
            elif not r[ver]:
                if fix:
                    r[ver] = rng
                    filled += 1
                else:
                    print(f"{ver}: {tu} blank in tus.csv; config says {rng}")
                    problems += 1
            elif r[ver] != rng:
                print(f"{ver}: {tu} tus.csv {r[ver]} != config {rng}")
                problems += 1
        for r in rows:
            if r[ver] and r["tu"] not in cfg:
                print(f"{ver}: {r['tu']} has range {r[ver]} in tus.csv but no code subsegment in config")
                problems += 1
    for msg in tu_order_problems(rows):
        print(msg)
        problems += 1
    if fix:
        write_csv(TUS, TU_FIELDS, rows)
    print(f"tus: {problems} problem(s){f', {filled} range(s) filled' if fix else ''}")
    return 1 if problems else 0


# ------------------------------------------------------------------------- tu-rename
TU_PATH = r"(?<![\w/.]){}(?![\w/])"


def cmd_tu_rename(items: list[tuple[str, str, str]]) -> int:
    """Rename TU ids in tus.csv, the atlas tu column, every splat config, TU specs and docs, and
    journal them. A TU id is its source path without extension, so existing source files are
    moved (with the TU's atlas header and research/decomp notes) and path references in src/, lib/,
    docs/ and research/ (INCLUDE_ASM folders) rewritten."""
    pairs = [(o, n) for o, n, _ in items]
    tus = read_csv(TUS, TU_FIELDS)
    have = {r["tu"] for r in tus}
    for old, new in pairs:
        if old not in have:
            print(f"error: {old} not in tus.csv")
            return 1
        if new in have:
            print(f"error: {new} already in tus.csv")
            return 1
    m = dict(pairs)
    for r in tus:
        r["tu"] = m.get(r["tu"], r["tu"])
    write_csv(TUS, TU_FIELDS, tus)
    rows = read_csv(SYMBOLS, SYM_FIELDS)
    for r in rows:
        r["tu"] = m.get(r["tu"], r["tu"])
    write_csv(SYMBOLS, SYM_FIELDS, rows)
    files = [*sorted((ROOT / "config").glob("*/splat.*.yaml")), *sorted((ROOT / "research/tu").glob("*.spec")),
             *sorted((ROOT / "docs").glob("*.md")), ATLAS / "README.md", ROOT / "CLAUDE.md", ROOT / "README.md",
             ROOT / "Makefile"]  # O3_SRCS
    changed = 0
    for p in files:
        if not p.exists():
            continue
        text = p.read_text()
        new_text = text
        for old, new in pairs:
            if p.suffix == ".yaml":
                # subsegment entries only (`- [0x..., type, <tu>]` or `{ ..., name: <tu> }`),
                # never segment names
                new_text = new_text.replace(f", {old}]", f", {new}]")
                new_text = new_text.replace(f"name: {old} }}", f"name: {new} }}")
            elif p.suffix == ".md" and "/" not in old:
                # a bare word like `entry` is also prose: only touch it as code
                new_text = new_text.replace(f"`{old}`", f"`{new}`")
            else:
                new_text = re.sub(TU_PATH.format(re.escape(old)), new, new_text)
        if new_text != text:
            p.write_text(new_text)
            changed += 1
    moved = 0
    for old, new in pairs:
        # the TU's source, its header and its decomp notes
        for src, dst in ((ROOT / f"{old}.c", ROOT / f"{new}.c"), (ROOT / f"{old}.cpp", ROOT / f"{new}.cpp"),
                         (ROOT / f"{old}.s", ROOT / f"{new}.s"),
                         (ROOT / f"{old}.h", ROOT / f"{new}.h"),
                         (ROOT / "research/decomp" / f"{Path(old).name}.md",
                          ROOT / "research/decomp" / f"{Path(new).name}.md"),
                         (ROOT / "research/decomp" / f"{Path(old).parent.name}_{Path(old).name}.md",
                          ROOT / "research/decomp" / f"{Path(new).parent.name}_{Path(new).name}.md")):
            if src.exists():
                dst.parent.mkdir(parents=True, exist_ok=True)
                src.rename(dst)
                moved += 1
                if dst.suffix == ".h":
                    guard = lambda tu: re.sub(r"\W", "_", tu).upper() + "_H"
                    dst.write_text(dst.read_text().replace(guard(old), guard(new)))
    changed += rewrite_tree([(o, n) for o, n in pairs if "/" in o])
    # a game TU's bare id in prose and comments (`tu_9D0B0`, `seg2_tu_9D0B0` in note names)
    bare = {}
    for o, n in pairs:
        if re.fullmatch(r"src/\w+/tu_[0-9A-F]+", o):
            seg, ob, nb = Path(o).parent.name, Path(o).name, Path(n).name
            bare[ob], bare[f"{seg}_{ob}"] = nb, f"{seg}_{nb}"
    if bare:
        rx = re.compile(r"(?<![\w/])(" + "|".join(map(re.escape, sorted(bare, key=len, reverse=True))) + r")(?!\w)")
        for d in REWRITE_DIRS:
            for p in (ROOT / d).rglob("*") if (ROOT / d).exists() else []:
                if not p.is_file() or p.suffix not in REWRITE_EXT:
                    continue
                if any(p.relative_to(ROOT).match(g) for g in REWRITE_SKIP):
                    continue
                text = p.read_text(errors="replace")
                nw = rx.sub(lambda m: bare[m[1]], text)
                if nw != text:
                    p.write_text(nw)
                    changed += 1
    journal(items)
    print(f"tu-rename: {len(pairs)} TU(s); {changed} file(s) rewritten, {moved} source file(s) moved")
    return 0


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        print(__doc__)
        return 2
    cmd = argv[1]
    if cmd == "gen":
        return cmd_gen()
    if cmd == "lint":
        return cmd_lint()
    if cmd == "show" and len(argv) == 3:
        return cmd_show(argv[2])
    if cmd == "rename" and len(argv) == 4 and argv[2] == "--map":
        items = []
        for ln in Path(argv[3]).read_text().splitlines():
            if ln.strip() and not ln.startswith("#"):
                old, new, status, why = ln.split("\t", 3)
                items.append((old, new, status, why))
        return cmd_rename(items)
    if cmd == "rename" and len(argv) in (5, 6) and argv[5:] in ([], ["--tentative"]):
        return cmd_rename([(argv[2], argv[3], "tentative" if argv[5:] else "", argv[4])])
    if cmd == "class-rename" and len(argv) == 4 and argv[2] == "--map":
        items = []
        for ln in Path(argv[3]).read_text().splitlines():
            if ln.strip() and not ln.startswith("#"):
                old, new, status, why = ln.split("\t", 3)
                items.append((old, new, status, why))
        return cmd_class_rename_map(items)
    if cmd == "class-rename" and len(argv) == 5:
        return cmd_class_rename(argv[2], argv[3], argv[4])
    if cmd == "reconcile":
        return cmd_reconcile()
    if cmd == "absorb" and len(argv) >= 4:
        return cmd_absorb(argv[2], argv[3], argv[4:])
    if cmd == "tus":
        return cmd_tus("--fix" in argv)
    if cmd == "tu-rename" and len(argv) == 4 and argv[2] == "--map":
        items = [tuple(ln.split("\t", 2)) for ln in Path(argv[3]).read_text().splitlines()
                 if ln.strip() and not ln.startswith("#")]
        if any(len(i) != 3 for i in items):
            print("tu-rename --map: lines are `old<TAB>new<TAB>why`")
            return 2
        return cmd_tu_rename(items)
    if cmd == "tu-rename" and len(argv) == 5:
        return cmd_tu_rename([(argv[2], argv[3], argv[4])])
    print(__doc__)
    return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv))
