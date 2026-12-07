#!/usr/bin/env python3
"""Name C++ methods and virtual slots: the source spelling, and the atlas rows' mangled names.

    tools/atlas/method_rename.py MAP [--dry-run] [--jobs N]

MAP is a TSV with the header `kind old new status why`; this tool reads its `method` and `vslot`
rows (others are left to `atlas.py rename`, `class-rename` and `tu-rename`):

- `method func_<vram> newName`: a non-virtual method declared with its placeholder asm label
  (`void func_800D5914(long) asm("func_800D5914");`). The identifier becomes `newName` everywhere
  in the C++ and the asm label goes.
- `vslot Root::vfuncN newName`: the slot `vfuncN` first declared by `Root`. It is renamed in Root
  and every class derived from it (declarations, `Class::vfuncN` definitions and qualified
  calls); call sites through pointers are found by compiling (cc1pln64's "no member" errors name
  the class) and fixed on the line it reports. Each override's asm label goes.

Then the compiler gives each renamed method its mangled name: one file that includes every type
header is compiled with -gstabs+, whose class records list each method's argument mangling.
The atlas rows are renamed to those names (`atlas.py rename`, journaled; it rewrites INCLUDE_ASM
lines, remaining asm labels and docs).

A method whose asm label is declared in more than one class (a redeclared override that keeps
its base's function) keeps that label in the other classes: it then names the base's new symbol.
Rows the tool cannot apply (no declaration, an overloaded name, a nested class) are listed and
skipped. Run `atlas.py lint`, `make all-versions` and `make check-nm` afterwards.
"""
from __future__ import annotations

import argparse
import csv
import re
import subprocess
import sys
import tempfile
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools/atlas"))
import atlas  # noqa: E402

CC1PL = ROOT / "tools/sn/gcc-2.8.1-sn/cc1pln64.exe"
COMMENT = re.compile(r"//[^\n]*|/\*.*?\*/", re.S)
STRING = re.compile(r'"(?:[^"\\\n]|\\.)*"')
CLASS_HEAD = re.compile(r"\b(class|struct|union)\s+([A-Za-z_]\w*)(?!\s*::)\s*(?::\s*([^{;]*))?\{")
INCLUDE_LINE = re.compile(r"^[ \t]*INCLUDE_(?:ASM|RODATA)\(.*$", re.M)


def blank(text: str) -> str:
    """Comments and string literals replaced by spaces (offsets and lines kept)."""
    text = COMMENT.sub(lambda m: re.sub(r"[^\n]", " ", m[0]), text)
    return STRING.sub(lambda m: '"' + " " * (len(m[0]) - 2) + '"', text)


def c_files() -> list[Path]:
    out = []
    for d in ("src", "include", "lib"):
        out += [p for p in (ROOT / d).rglob("*") if p.suffix in (".c", ".cpp", ".h")]
    return sorted(out)


class Cls:
    def __init__(self, name, path, start, end, bases):
        self.name, self.path, self.start, self.end, self.bases = name, path, start, end, bases


def parse_classes() -> dict[str, Cls]:
    """Every namespace-scope class body in include/types (name -> file and body span)."""
    out: dict[str, Cls] = {}
    for p in sorted((ROOT / "include/types").rglob("*.h")):
        text = blank(p.read_text(errors="replace"))
        for m in CLASS_HEAD.finditer(text):
            depth = text.count("{", 0, m.start()) - text.count("}", 0, m.start())
            if depth:
                continue
            i, d = m.end(), 1
            while d and i < len(text):
                d += {"{": 1, "}": -1}.get(text[i], 0)
                i += 1
            bases = [b.split()[-1] for b in (m[3] or "").split(",") if b.strip()]
            out[m[2]] = Cls(m[2], p, m.end(), i - 1, bases)
    return out


def descendants(classes: dict[str, Cls], root: str) -> list[str]:
    kids = defaultdict(list)
    for c in classes.values():
        for b in c.bases:
            kids[b].append(c.name)
    out, todo = [], [root]
    while todo:
        c = todo.pop()
        if c not in out:
            out.append(c)
            todo += kids[c]
    return out


def ancestors(classes: dict[str, Cls], name: str) -> list[str]:
    out, todo = [], [name]
    while todo:
        c = todo.pop(0)
        if c in out:
            continue
        out.append(c)
        if c in classes:
            todo += classes[c].bases
    return out


# ------------------------------------------------------------------- source edits
DECL_TAIL = r"\s*\((?:[^()]|\([^()]*\))*\)\s*(?:const\s*)?"


def edit_file(path: Path, fn) -> bool:
    text = path.read_text(errors="replace")
    new = fn(text)
    if new != text:
        path.write_text(new)
        return True
    return False


def code_sub(text: str, rx: re.Pattern, repl) -> str:
    """Substitute rx in code only: not in string literals or INCLUDE_ASM lines (comments are
    rewritten too, so they keep naming the same thing)."""
    keep = [(m.start(), m.end()) for m in STRING.finditer(text)]
    keep += [(m.start(), m.end()) for m in INCLUDE_LINE.finditer(text)]
    keep.sort()

    def r(m):
        for a, b in keep:
            if a <= m.start() < b:
                return m[0]
        return repl(m) if callable(repl) else m.expand(repl)
    return rx.sub(r, text)


def label_decls(label: str) -> list[tuple[Path, int, str]]:
    """Declarations carrying asm("label"): (file, offset of the identifier, identifier)."""
    out = []
    rx = re.compile(r"\b(\w+)" + DECL_TAIL + r'asm\("' + re.escape(label) + r'"\)')
    for p in (ROOT / "include/types").rglob("*.h"):
        text = p.read_text(errors="replace")
        for m in rx.finditer(text):
            out.append((p, m.start(1), m[1]))
    return out


def class_at(classes: dict[str, Cls], path: Path, off: int) -> str | None:
    best = None
    for c in classes.values():
        if c.path == path and c.start <= off < c.end:
            if best is None or c.start > best.start:
                best = c
    return best.name if best else None


def drop_label(path: Path, ident: str, label: str) -> None:
    rx = re.compile(r"(\b" + re.escape(ident) + DECL_TAIL + r')\s*asm\("' + re.escape(label) + r'"\)')
    edit_file(path, lambda t: rx.sub(lambda m: m[1].rstrip(), t, count=1))


# ------------------------------------------------------------------- compiling
def make_var(var: str, ver: str) -> str:
    return subprocess.run(["make", "-s", f"print-{var}", f"VERSION={ver}"], cwd=ROOT, capture_output=True,
                          text=True, check=True).stdout.strip()


def compile_errors(files: list[Path], jobs: int) -> list[str]:
    """cc1pln64's messages for each file in each configuration that applies (us; pal when the file
    has version branches; -DNON_MATCHING when it has drafts). Messages only, no objects."""
    cpp = {v: make_var("cxxcpp", v) for v in atlas.VERSIONS}
    tmp = Path(tempfile.mkdtemp(dir=ROOT / "build"))
    tasks = []
    for f in files:
        text = f.read_text(errors="replace")
        vers = atlas.VERSIONS if "VERSION_" in text else atlas.VERSIONS[:1]
        nms = ["", "-DNON_MATCHING"] if "NON_MATCHING" in text else [""]
        tasks += [(f, v, nm) for v in vers for nm in nms]

    def run(t):
        f, v, nm = t
        base = tmp / f"{f.stem}_{v}{nm.replace('-D', '_')}"
        r = subprocess.run(f"{cpp[v]} {nm} -o {base}.ii {f}", shell=True, cwd=ROOT, capture_output=True, text=True)
        if r.returncode:
            return r.stderr
        r = subprocess.run(["wibo", str(CC1PL), "-quiet", "-G0", "-O2", f"{base}.ii", "-o", f"{base}.s"],
                           cwd=ROOT, capture_output=True, text=True)
        return r.stderr if r.returncode or "implicit declaration" in r.stderr else ""
    with ThreadPoolExecutor(jobs) as ex:
        out = [e for e in ex.map(run, tasks) if e]
    subprocess.run(["rm", "-rf", str(tmp)])
    return out


NO_MEMBER = [
    re.compile(r"^(.+?):(\d+): no matching function for call to `(?:const )?(\w+)::(\w+) \("),
    re.compile(r"^(.+?):(\d+): `?(?:class |struct )?(\w+)'? has no member named `(\w+)'"),
]
THIS_NO_MEMBER = re.compile(r"^(.+?):(\d+): (?:`this' has no member named `(\w+)'|warning: implicit declaration of function `int (\w+)\(\.\.\.\)')")
IN_METHOD = re.compile(r"In method `.*?(\w+)::~?\w+\s*\(")


def call_site_fixes(errors: list[str], slots: dict[tuple[str, str], str], classes) -> tuple[dict, list[str]]:
    """(file, line) -> {vfuncN: new}, from errors about renamed slots; other errors."""
    fixes: dict[tuple[str, int], dict[str, str]] = defaultdict(dict)
    other = []
    for err in errors:
        ctx = None
        for ln in err.splitlines():
            m = IN_METHOD.search(ln)
            if m:
                ctx = m[1]
                continue
            if "In function `" in ln or "At top level:" in ln:
                ctx = None
                continue
            hit = None
            for rx in NO_MEMBER:
                m = rx.match(ln)
                if m:
                    hit = (m[1], int(m[2]), m[3], m[4])
            m = THIS_NO_MEMBER.match(ln)
            if m and ctx:
                hit = (m[1], int(m[2]), ctx, m[3] or m[4])
            if hit:
                f, line, cls, slot = hit
                new = next((slots[(a, slot)] for a in ancestors(classes, cls) if (a, slot) in slots), None)
                if new:
                    fixes[(f, line)][slot] = new
                    continue
            if re.search(r":\d+: (?!warning)", ln) and "implicit declaration" not in ln:
                other.append(ln)
    return fixes, other


# ------------------------------------------------------------------- mangled names via stabs
def stabs_methods(jobs_note: str = "") -> dict[str, str]:
    """class -> its stabs record (with -gstabs+, methods carry their argument mangling)."""
    out_dir = ROOT / "build/method_rename"
    out_dir.mkdir(parents=True, exist_ok=True)
    hdrs = sorted((ROOT / "include/types").rglob("*.h"))
    classes = parse_classes()
    src = ['#include "common.h"'] + [f'#include "{h.relative_to(ROOT / "include")}"' for h in hdrs]
    src += [f"{n}* __mr_use_{n};" for n in classes]
    (out_dir / "probe.cpp").write_text("\n".join(src) + "\n")
    cpp = make_var("cxxcpp", "us")
    subprocess.run(f"{cpp} -o {out_dir / 'probe.ii'} {out_dir / 'probe.cpp'}", shell=True, cwd=ROOT, check=True)
    ii = (out_dir / "probe.ii").read_text(errors="replace")
    (out_dir / "probe.ii").write_text(re.sub(r"^#pragma\s+(interface|implementation)\b.*$", "", ii, flags=re.M))
    r = subprocess.run(["wibo", str(CC1PL), "-quiet", "-G0", "-O2", "-gstabs+", str(out_dir / "probe.ii"), "-o",
                        str(out_dir / "probe.s")], cwd=ROOT, capture_output=True, text=True)
    if r.returncode:
        sys.exit("stabs probe failed:\n" + r.stderr[-3000:])
    return parse_stabs((out_dir / "probe.s").read_text(errors="replace"))


def parse_stabs(asm: str) -> dict[str, str]:
    """class -> its type record; a record split over lines (each part ending in `\\`) is joined."""
    recs, buf = {}, ""
    for m in re.finditer(r'^\s*\.stabs\s+"((?:[^"\\]|\\.)*)",', asm, re.M):
        s = m[1]
        if s.endswith("\\\\"):
            buf += s[:-2]
            continue
        s, buf = buf + s, ""
        r = re.match(r"(\w+):Tt?\d+=", s)
        if r:
            recs.setdefault(r[1], s)
    return recs


ENTRY = re.compile(r".*?:([^;:]*);[0-2]([A-D])([.*?])")


def group_entries(recs: dict[str, str], cls: str, meth: str) -> list[tuple[str, str]]:
    """The overloads of cls::meth in its stabs record, in order: (argument mangling or asm label,
    qualifier letter A plain / B const / C volatile / D const volatile)."""
    rec = recs.get(cls)
    if rec is None:
        return []
    out = []
    # a name can head more than one group (the implicit copy constructor, then the declared ones)
    for g in re.finditer(r"[;=]" + re.escape(meth) + "::", rec):
        pos = g.end()
        while True:
            m = ENTRY.match(rec, pos)
            if not m:
                break
            out.append((m[1], m[2]))
            pos = m.end()
            if m[3] == "*":  # virtual: `<index>;<class type>;`
                v = re.compile(r"[^;]*;[^;]*;").match(rec, pos)
                pos = v.end() if v else pos
            if rec.startswith(";", pos):  # end of this method's overloads
                break
    return out


def mangled_name(cls: str, meth: str, phys: str, qual: str) -> str | None:
    if phys.startswith("func_") or "__" in phys:
        return None  # still an asm label: its declaration kept it
    const = "C" if qual in "BD" else ""
    if meth == cls:  # constructor
        return f"__{len(cls)}{cls}{phys}"
    return f"{meth}__{const}{len(cls)}{cls}{phys}"


def mangled(recs: dict[str, str], cls: str, meth: str, index: int = 0) -> str | None:
    ents = group_entries(recs, cls, meth)
    if index >= len(ents):
        return None
    return mangled_name(cls, meth, *ents[index])


# ------------------------------------------------------------------- main
def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("map")
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--ctors", action="store_true",
                    help="also give constructors declared with a func_ asm label their mangled names")
    a = ap.parse_args()

    rows = list(csv.DictReader(open(a.map), delimiter="\t")) if a.map != "-" else []
    rows = [r for r in rows if r["kind"] in ("method", "vslot")]
    classes = parse_classes()
    atlas_names = {r["name"] for r in atlas.read_csv(atlas.SYMBOLS, atlas.SYM_FIELDS)}
    skipped: list[str] = []
    # (class, new identifier, old atlas label, status, why): rows to rename after the probe
    todo: list[tuple[str, str, str, str, str]] = []
    plain: dict[str, str] = {}               # method identifiers: func_X -> new (unique words)
    named_already: list[str] = []
    slots: dict[tuple[str, str], str] = {}   # (root, vfuncN) -> new
    slot_classes: dict[tuple[str, str], list[str]] = {}
    ident0: dict[str, str] = {}              # label -> the declaration's identifier before the edits
    direct: list[tuple[str, str, str, str]] = []  # atlas items known without the probe
    sym_rows = {r["name"]: r for r in atlas.read_csv(atlas.SYMBOLS, atlas.SYM_FIELDS)}
    # placeholders also declared as free functions (a TU header's extern "C" list): C code calls
    # them by that name, so they keep it and their asm labels
    c_free = set()
    for h in (ROOT / "src").rglob("*.h"):
        c_free |= set(re.findall(r"\b(func_\w+)\s*\(", blank(h.read_text(errors="replace"))))

    for r in rows:
        old, new, why, st = r["old"], r["new"], r["why"], r.get("status") or "tentative"
        if r["kind"] == "method":
            if old not in atlas_names:
                skipped.append(f"{old}: not in the atlas")
                continue
            if old in c_free:
                skipped.append(f"{old}: also an extern \"C\" function; keeps its name")
                continue
            pm = re.fullmatch(r"(func_(?:pal_)?[0-9A-F]{8})(__\d.*)", old)
            if pm:  # mangled already under a placeholder identifier: only the name part changes
                plain[pm[1]] = new
                direct.append((old, new + pm[2], st, why))
                continue
            decls = label_decls(old)
            if not decls:
                skipped.append(f"{old}: no declaration with its asm label")
                continue
            owners = [class_at(classes, p, off) for p, off, _ in decls]
            if None in owners or any(d[2] not in (old, new) for d in decls):
                skipped.append(f"{old}: declared outside a class body, or under another identifier")
                continue
            own = [o for o in owners if o and old in atlas_names]
            # the class whose ancestors include no other declaring class keeps the function
            base = [o for o in own if not any(x != o and x in ancestors(classes, o) for x in own)]
            if len(base) != 1:
                skipped.append(f"{old}: declared in unrelated classes {own}")
                continue
            if any(d[2] == old for d in decls):
                plain[old] = new
            else:
                named_already.append(old)  # identifier is the new name already: only the label goes
            ident0[old] = next(d[2] for d, o in zip(decls, owners) if o == base[0])
            todo.append((base[0], new, old, st, why))
        else:
            root, _, slot = old.partition("::")
            if root not in classes or not re.fullmatch(r"(?:vfunc\d+|func_[0-9A-F]{8})", slot):
                skipped.append(f"{old}: no class {root} or not a vfuncN slot")
                continue
            hier = descendants(classes, root)
            # a class in the hierarchy that gets this vfuncN from another base too: ambiguous
            clash = [c for c in hier if len(classes[c].bases) > 1 and any(
                (b not in hier) and re.search(r"\b" + slot + r"\s*\(", blank(classes[b].path.read_text())[classes[b].start:classes[b].end])
                for b in classes[c].bases if b in classes)]
            if clash:
                skipped.append(f"{old}: {slot} also comes from another base in {clash}")
                continue
            slots[(root, slot)] = new
            slot_classes[(root, slot)] = hier

    if a.ctors:  # Class(...) asm("func_X"): the identifier stays, the label goes
        for c in classes.values():
            body = c.path.read_text(errors="replace")[c.start:c.end]
            for m in re.finditer(r"\b" + re.escape(c.name) + DECL_TAIL + r'asm\("(func_\w+)"\)', body):
                lab = m[1]
                r = sym_rows.get(lab)
                if not r or r["scope"] == "static" or len(label_decls(lab)) != 1 or lab in c_free:
                    skipped.append(f"{lab}: constructor of {c.name} left (local copy or declared twice)")
                    continue
                named_already.append(lab)
                ident0[lab] = c.name
                todo.append((c.name, c.name, lab, r["status"] if r["status"] != "auto" else "", "constructor"))

    if a.dry_run:
        print(f"methods {len(plain)}, slots {len(slots)}; skipped {len(skipped)}")
        print("\n".join("  " + s for s in skipped))
        return 0

    recs0 = stabs_methods()  # before the edits: where each label sits among its overloads

    # 1. methods: identifier everywhere in code, labels off the base declaration
    labels_kept: list[str] = []
    drops = []  # decided on the unedited headers, then applied (each edit shifts later offsets)
    for cls, new, old, _, _ in [t for t in todo if t[2] in plain or t[2] in named_already]:
        for p, off, ident in label_decls(old):
            if class_at(classes, p, off) == cls:
                drops.append((p, ident, old))
            else:
                labels_kept.append(f"{old} in {class_at(classes, p, off)}")
    for p, ident, old in drops:
        drop_label(p, ident, old)
    if plain:
        # a member access (`obj.func_X()`) may follow a dot: unlike atlas.WORD, allow it
        rx = re.compile(r"(?<![A-Za-z0-9_$])(?:" + "|".join(map(re.escape, sorted(plain, key=len, reverse=True))) + r")(?![A-Za-z0-9_$])")
        for p in c_files():
            edit_file(p, lambda t: code_sub(t, rx, lambda m: plain[m[0]]))

    # 2. slots: declarations in each class body, Class::vfuncN anywhere
    classes = parse_classes()
    decl_rx = lambda slot: re.compile(r"\b" + slot + r"(" + DECL_TAIL + r')\s*asm\("(\w+)"\)')
    for (root, slot), new in slots.items():
        hier = slot_classes[(root, slot)]
        # label -> the classes declaring this slot with it; the topmost one owns the function
        by_label: dict[str, list[str]] = defaultdict(list)
        for c in hier:
            k = classes[c]
            for m in decl_rx(slot).finditer(k.path.read_text(errors="replace")[k.start:k.end]):
                by_label[m[2]].append(c)
        owner = {lab: next(c for c in cs if not any(x != c and x in ancestors(classes, c) for x in cs))
                 for lab, cs in by_label.items() if lab not in c_free}
        for lab in [l for l in by_label if l in c_free]:
            skipped.append(f"{lab}: also an extern \"C\" function; {slot} keeps it as its label")
        for lab, cs in [(l, cs) for l, cs in by_label.items() if l in owner]:
            labels_kept += [f"{lab} in {c}" for c in cs if c != owner[lab]]
            ident0[lab] = slot
            todo.append((owner[lab], new, lab, "", ""))
        for c in hier:
            k = classes[c]
            text = k.path.read_text(errors="replace")
            body = decl_rx(slot).sub(lambda m: new + (m[1].rstrip() if owner.get(m[2]) == c else m[0][len(slot):]),
                                     text[k.start:k.end])
            body = re.sub(r"\b" + slot + r"\b(?=\s*\()", new, body)
            k.path.write_text(text[:k.start] + body + text[k.end:])
            classes = parse_classes()
        quals = "|".join(map(re.escape, slot_classes[(root, slot)]))
        qrx = re.compile(r"\b(" + quals + r")::" + slot + r"\b")
        for p in c_files():
            edit_file(p, lambda t: code_sub(t, qrx, lambda m: f"{m[1]}::{new}"))
    # statuses and reasons of slot rows come from their MAP row
    meta = {(r["old"].partition("::")[0], r["new"]): (r.get("status") or "tentative", r["why"]) for r in rows if r["kind"] == "vslot"}
    for i, (c, new, lab, st, why) in enumerate(todo):
        if not why:
            root = next(rt for (rt, s), n in slots.items() if n == new and c in slot_classes[(rt, s)])
            todo[i] = (c, new, lab, *meta[(root, new)])

    # 3. call sites of the slots, from the compiler's errors, until it has none
    if slots:
        words = {s for _, s in slots}
        files = [p for p in (ROOT / "src").rglob("*.cpp")
                 if any(re.search(r"\b" + w + r"\b", p.read_text(errors="replace")) for w in words)]
        for _ in range(6):
            fixes, other = call_site_fixes(compile_errors(files, a.jobs), slots, classes)
            if other:
                print("errors not about a renamed slot:\n  " + "\n  ".join(dict.fromkeys(other)))
            if not fixes:
                break
            for (f, line), subs in fixes.items():
                p = ROOT / f if not Path(f).is_absolute() else Path(f)
                lines = p.read_text(errors="replace").split("\n")
                for slot, new in subs.items():
                    lines[line - 1] = re.sub(r"\b" + slot + r"\b", new, lines[line - 1])
                p.write_text("\n".join(lines))
            print(f"fixed {len(fixes)} call site line(s)")

    # 4. mangled names, then the atlas
    recs = stabs_methods()
    items, seen = [], set()
    for cls, new, lab, st, why in todo:
        if lab in seen or lab not in atlas_names:
            continue
        before = [p for p, _ in group_entries(recs0, cls, ident0.get(lab, new))]
        idx = before.index(lab) if lab in before else 0
        mg = mangled(recs, cls, new, idx)
        if not mg:
            skipped.append(f"{lab}: no stabs entry for {cls}::{new} (overload {idx})")
            continue
        seen.add(lab)
        if mg == lab:
            continue  # the label was its mangled name already: only the label went
        if mg in atlas_names:
            skipped.append(f"{lab}: {mg} exists in the atlas already; NOT renamed (its label is gone: fix by hand)")
            continue
        items.append((lab, mg, st, why))
    items += direct
    if labels_kept:
        print("labels kept in redeclaring classes:\n  " + "\n  ".join(labels_kept))
    if skipped:
        print("skipped:\n  " + "\n  ".join(skipped))
    if items:
        return atlas.cmd_rename(items)
    return 0


if __name__ == "__main__":
    sys.exit(main())
