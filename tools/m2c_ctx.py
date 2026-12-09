#!/usr/bin/env python3
"""m2c context for this C++ game: C structs with the compiler's own layouts, and prototypes.

    tools/m2c_ctx.py [-o build/m2c/ctx.c]       write the context (default path)
    tools/m2c.py SRC FUNC                       m2c on a function, with this context

m2c reads C only. The context is made from:
- libultra and libc (`ultra64.h`, `PR/sched.h`, `common.h` through the C preprocessor);
- every class/struct/union in `include/types/` as cc1pln64 itself lays it out: one file that
  includes every type header is compiled with `-g`, and its SDB debug records (`.def name; .val
  offset; .scl; .type; .tag; .dim; .size`) give each member's offset, type and array size. Base
  classes are flattened into the derived struct (their members keep their names; a clash gets
  `_<Base>`); the vtable pointer is `vtbl`, typed `<Class>_vtbl*`, a struct of `VtEntry`
  `{s16 delta; s16 index; void* func;}` named after the function the ROM's vtable holds in each
  slot (from the atlas `_vt.<class>` row), so a virtual call reads `this->vtbl->func_X.func`;
- prototypes: every `extern "C"` declaration in `src/**/*.h`, and every method the atlas names
  (`Class::method` by its mangled or asm-label name) as a C function with an explicit `this`,
  parameter types from the header declaration.
Each declaration is checked with m2c's own C parser; one it rejects is left out and counted.
"""
from __future__ import annotations

import os
import argparse
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools/atlas"))
import atlas  # noqa: E402
import gen_c  # noqa: E402
import sect_split  # noqa: E402

M2C_DIR = Path(os.environ.get("M2C") or ROOT / "external/m2c")  # github.com/matt-kempster/m2c
M2C = M2C_DIR
OUT = ROOT / "build/m2c"
CC1PL = ROOT / "tools/sn/gcc-2.8.1-sn/cc1pln64.exe"

BARE: set[str] = set()  # libultra types that are typedefs of anonymous structs: no `struct` keyword
BUILTIN = {"u8", "s8", "u16", "s16", "u32", "s32", "u64", "s64", "f32", "f64"}
BASE = {0: "void", 1: "void", 2: "char", 3: "s16", 4: "s32", 5: "s32", 6: "f32", 7: "f64",
        12: "u8", 13: "u16", 14: "u32", 15: "u32"}
BASE64 = {4: "s64", 5: "s64", 14: "u64", 15: "u64"}
DEF = re.compile(r"\.def\s+([^;]+);(.*?)\.endef")
ATTR = re.compile(r"\.(\w+)\s+([^;]*);")
TYPE_DECL = re.compile(r"\b(class|struct|union)\s+(\w+)\s*(:[^{;]*)?\{")


def make(var: str) -> str:
    return subprocess.run(["make", "-s", f"print-{var}"], cwd=ROOT, capture_output=True, text=True,
                          check=True).stdout.strip()


def type_headers() -> list[Path]:
    return sorted((ROOT / "include/types").rglob("*.h"))


def top_level_types(text: str) -> list[str]:
    """Names of the classes/structs/unions a header defines at namespace scope."""
    text = gen_c.COMMENT.sub(" ", text)
    out, depth, last = [], 0, 0
    for m in TYPE_DECL.finditer(text):
        depth += text.count("{", last, m.start()) - text.count("}", last, m.start())
        last = m.start()
        if depth == 0:
            out.append(m[2])
    return out


def sdb_records() -> str:
    """Compile one file that names every type, with -g; return its assembly (SDB records)."""
    OUT.mkdir(parents=True, exist_ok=True)
    names = []
    for h in type_headers():
        names += top_level_types(h.read_text())
    src = ['#include "common.h"'] + [f'#include "{h.relative_to(ROOT / "include")}"' for h in type_headers()]
    src += [f"{n}* __m2c_use_{n};" for n in dict.fromkeys(names)]
    (OUT / "types.cpp").write_text("\n".join(src) + "\n")
    subprocess.run(f"{make('cxxcpp')} -o {OUT / 'types.ii'} {OUT / 'types.cpp'}", shell=True, cwd=ROOT, check=True)
    subprocess.run(["wibo", str(CC1PL), "-quiet", "-G0", "-O2", "-g", str(OUT / "types.ii"), "-o",
                    str(OUT / "types.s")], cwd=ROOT, check=True)
    return (OUT / "types.s").read_text(errors="replace")


def parse_sdb(text: str):
    """tag -> (kind, size, members); typedef name -> attrs. A member is its attribute dict."""
    tags: dict[str, tuple[str, int, list[dict]]] = {}
    typedefs: dict[str, dict] = {}
    stack: list[tuple[str, str, int, list[dict]]] = []
    for m in DEF.finditer(text):
        name, a = m[1].strip(), dict(ATTR.findall(m[2]))
        scl = int(a.get("scl", "-1"))
        if scl in (10, 12, 15):  # struct, union, enum tag: members follow until .eos
            stack.append((name, {10: "struct", 12: "union", 15: "enum"}[scl], int(a.get("size", "0")), []))
        elif scl == 102 and stack:  # .eos
            tag, kind, size, mem = stack.pop()
            tags.setdefault(tag, (kind, size, mem))
        elif scl in (8, 11, 18) and stack:  # struct/union member, bitfield
            a["name"] = name
            stack[-1][3].append(a)
        elif scl == 13 and not stack:
            typedefs.setdefault(name, a)
    return tags, typedefs


def c_ident(tag: str) -> str:
    return "anon" + tag.replace(".", "_") if tag.startswith(".") else tag


def decl(a: dict, name: str, tagname) -> str:
    """C declaration of `name` from SDB type attributes."""
    t = int(a.get("type", "0"), 16)
    base, derived = t & 0xF, []
    d = t >> 4
    while d:
        derived.append(d & 3)
        d >>= 2
    dims = [int(x) for x in a.get("dim", "").split(",") if x.strip()]
    if base in (8, 9):
        tag = tagname(a.get("tag", ""))
        bt = tag if tag in BARE else f"{'union' if base == 9 else 'struct'} {tag}"
    elif base == 10:
        bt = "s32"
    else:
        size = int(a.get("size", "0")) if not derived else 0
        bt = BASE64.get(base) if size == 8 and base in BASE64 else BASE.get(base, "s32")
    # derived[0] applies to the name first: build inside-out
    out, di = name, 0
    for k, dt in enumerate(derived):
        if dt == 1:
            out = f"*{out}"
        elif dt == 2:
            out = f"({out})()" if out.startswith("*") else f"{out}()"
        elif dt == 3:
            n = dims[di] if di < len(dims) else 0
            di += 1
            out = f"({out})[{n}]" if out.startswith("*") else f"{out}[{n}]"
    return f"{bt} {out}"


def rom_words(vram: int, n: int, layout, rom: bytes) -> list[int]:
    seg = max((s for s in layout if s[2] <= vram), key=lambda s: s[2])
    off = vram - seg[2] + seg[1]
    return [int.from_bytes(rom[off + 4 * i:off + 4 * i + 4], "big") for i in range(n)]


def vtables(rows: list[dict]) -> dict[str, list[str]]:
    """class -> slot names (index 0 = the empty first entry) read from the ROM (us)."""
    rom = (ROOT / "baserom.z64").read_bytes()
    layout = sect_split.seg_layout("us")
    funcs = {int(r["us"], 16): r["name"] for r in rows if r["kind"] == "func" and r["us"]}
    vts = sorted(int(r["us"], 16) for r in rows if r["kind"] == "rodata" and r["us"])
    out = {}
    for r in rows:
        if r["kind"] != "rodata" or not r["name"].startswith("_vt.") or not r["us"]:
            continue
        c = gen_c.mangled_class(r["name"][4:])
        if not c:
            continue
        start = int(r["us"], 16)
        end = next((v for v in vts if v > start), start + 0x200)
        words = rom_words(start, (end - start) // 4, layout, rom)
        slots = []
        for i in range(0, len(words) - 1, 2):
            if i and (words[i] != 0 or words[i + 1] not in funcs):
                break  # a nonzero head or a non-function: the vtable ended (junk after it)
            slots.append(funcs.get(words[i + 1], f"slot{i // 2}"))
        out[c[0].split("::")[-1]] = slots
    return out


def struct_bodies(tags, typedefs, vts) -> tuple[list[str], dict[str, str]]:
    """C definitions for every SDB struct/union (bases flattened, vtables typed)."""
    tdname = {a["tag"]: n for n, a in typedefs.items() if a.get("tag", "").startswith(".")}

    def tagname(tag: str) -> str:
        return tdname.get(tag, c_ident(tag))

    def flat(tag: str, base_off: int, seen: set[str]) -> list[tuple[int, str, dict]]:
        """(offset, owner class, member) with bases expanded."""
        kind, size, mem = tags[tag]
        out = []
        for a in mem:
            off = int(a.get("val", "0"))
            if int(a.get("scl", "8")) == 18:
                out.append((base_off * 8 + off, tag, a))  # bitfield: bit offset
                continue
            if a["name"] == a.get("tag") and a["name"] in tags and int(a.get("type", "0"), 16) == 8:
                out += flat(a["name"], base_off + off, seen)  # a base class
                continue
            out.append(((base_off + off) * 8, tag, a))
        return out

    defs, vtdefs = [], {}
    for tag, (kind, size, mem) in tags.items():
        if kind == "enum":
            continue
        name = tagname(tag)
        fields, used, pos, vt_owner = [], set(), 0, None
        for bitoff, owner, a in sorted(flat(tag, 0, set()), key=lambda x: x[0]) if kind == "struct" else \
                [(int(a.get("val", "0")) * 8, tag, a) for a in mem]:
            fname = a["name"]
            if fname == ".vf":
                fname = "vtbl" if "vtbl" not in used else f"vtbl_{owner}"
                cls = tag if fname == "vtbl" else owner
                if cls in vts:
                    vtdefs[cls] = cls
                    text = f"struct {cls}_vtbl *{fname}"
                else:
                    text = f"VtEntry *{fname}"
            else:
                if fname.startswith("."):
                    fname = "u" + fname[1:]
                if fname in used:
                    fname = f"{fname}_{owner}"
                text = decl(a, fname, tagname)
            used.add(fname)
            if int(a.get("scl", "8")) == 18:
                byte = (bitoff // 32) * 4
                if byte > pos and kind == "struct":
                    fields.append(f"    u8 pad{pos:X}[0x{byte - pos:X}];")
                    pos = byte
                fields.append(f"    u32 {fname} : {a.get('size', '1')};")
                pos = max(pos, byte + 4)
                continue
            off = bitoff // 8
            if kind == "struct":
                if off < pos:
                    continue  # overlaps what is already laid out (unions of bases): skip
                if off > pos:
                    fields.append(f"    u8 pad{pos:X}[0x{off - pos:X}];")
                fields.append(f"    /* 0x{off:X} */ {text};")
                pos = off + member_size(a, tags)
            else:
                fields.append(f"    {text};")
        if kind == "struct" and size > pos:
            fields.append(f"    u8 pad{pos:X}[0x{size - pos:X}];")
        defs.append((name, f"{kind} {name} {{ /* size 0x{size:X} */\n" + "\n".join(fields or ["    u8 pad0[1];"]) + "\n};"))
    vt_out = {}
    for cls in vtdefs:
        names, seen = [], {}
        for i, n in enumerate(vts[cls]):
            n = "pad" if i == 0 else ("dtor" if n.startswith("_._") else re.sub(r"\W", "_", n))
            seen[n] = seen.get(n, 0) + 1
            names.append(n if seen[n] == 1 else f"{n}_{seen[n]}")
        vt_out[cls] = f"struct {cls}_vtbl {{\n" + "\n".join(f"    VtEntry {n};" for n in names) + "\n};"
    return defs, vt_out


def member_size(a: dict, tags) -> int:
    t = int(a.get("type", "0"), 16)
    if (t >> 4) & 3 in (1, 2):
        return 4
    if "size" in a:
        return int(a["size"])
    return {2: 1, 12: 1, 3: 2, 13: 2, 7: 8}.get(t & 0xF, 4)


def c_base() -> str:
    """libultra and libc as preprocessed C, without the typedefs m2c itself provides."""
    src = OUT / "ultra.c"
    src.write_text('#include "common.h"\n#include <ultra64.h>\n#include <PR/sched.h>\n')
    text = subprocess.run(f"{make('cpp')} {src}", shell=True, cwd=ROOT, capture_output=True, text=True,
                          check=True).stdout
    text = re.sub(r"^#.*$", "", text, flags=re.M)
    text = re.sub(r"\btypedef\s+[\w\s]+?\b(" + "|".join(BUILTIN) + r")\s*;", "", text)
    text = re.sub(r"__attribute__\s*\(\(.*?\)\)", "", text)
    return text


class Checker:
    """Feeds declarations to m2c's C parser one by one, keeping the ones it accepts."""

    def __init__(self, head: str):
        sys.path.insert(0, str(M2C))
        from m2c import c_types  # noqa: PLC0415
        self.ct = c_types
        self.src = c_types.add_builtin_typedefs(head)
        _, self.scope = c_types.parse_c(c_types.strip_comments(self.src), None)
        self.kept: list[str] = []
        self.dropped: list[tuple[str, str]] = []

    def add(self, text: str) -> bool:
        try:
            _, scope = self.ct.parse_c(self.ct.strip_comments(text), self.scope)
        except Exception as e:  # noqa: BLE001
            self.dropped.append((text.splitlines()[0][:100], str(e).splitlines()[0][:100]))
            return False
        self.scope = scope
        self.kept.append(text)
        return True


EXTERN_C = re.compile(r'extern\s+"C"\s*\{(.*?)^\}', re.S | re.M)
PARAMS = re.compile(r"([\w\s\*&:<>,]*?)\b(~?\w+)\s*\(([^;{}()]*)\)\s*(const)?\s*(?:asm\(\"([\w.$]+)\"\))?\s*(?:=\s*0)?\s*[;{]")


def c_type(t: str) -> str:
    t = re.sub(r"\b(public|private|protected)\s*:", " ", t)
    t = re.sub(r"\b(virtual|inline|static|explicit|const|volatile|class|struct|union|enum)\b", " ", t)
    t = re.sub(r"\b\w+::(\w+)", r"\1", t)  # a nested type is its own tag in C (SDB names it so)
    t = re.sub(r"\bbool\b", "u8", t).replace("&", "*")
    return " ".join(t.split())


def c_params(p: str) -> list[str]:
    p = p.strip()
    if not p or p == "void":
        return []
    out = []
    for i, x in enumerate(p.split(",")):
        x = re.sub(r"=.*$", "", x).strip()
        if x == "...":
            out.append("...")
            continue
        m = re.match(r"(.*?)(\w+)?\s*((?:\[[^\]]*\])*)$", x)
        ty, nm, arr = m[1].strip(), m[2], m[3]
        if nm and not ty:  # an unnamed parameter of a one-word type
            ty, nm = nm, None
        if nm in ("this",):
            nm = "this_"
        out.append(f"{c_type(ty)} {nm or f'arg{i}'}{arr}")
    return out


def method_decls(rows: list[dict], known: set[str]) -> list[str]:
    """`ret name(Class* this, params);` for every atlas function that is a method declared in a
    header (by its asm label or its mangled name)."""
    by_class: dict[str, dict[str, list[tuple]]] = {}
    for h in list((ROOT / "include/types").rglob("*.h")) + list((ROOT / "src").rglob("*.h")):
        text = gen_c.COMMENT.sub(lambda c: re.sub(r"[^\n]", " ", c[0]), h.read_text(errors="replace"))
        for m in gen_c.CLASS_HEAD.finditer(text):
            depth, i = 1, m.end()
            while depth and i < len(text):
                depth += {"{": 1, "}": -1}.get(text[i], 0)
                i += 1
            body = text[m.end():i]
            for d in PARAMS.finditer(body):
                ret = d[1].strip()
                is_static = "static" in ret.split()
                by_class.setdefault(m[1], {}).setdefault(d[2], []).append(
                    (c_type(ret) or None, d[3], d[5], is_static))
    labels = {lab: (cm.split("::")[0], cm.split("::")[1]) for cm, lab in gen_c.asm_labels().items()}
    out = []
    for r in rows:
        if r["kind"] != "func":
            continue
        n = r["name"]
        if n in labels:
            cls, ident = labels[n]
        else:
            src = gen_c.source_name(n)
            if not src or "::" not in src or n.startswith(("_._", "_vt.")):
                continue
            cls, ident = src.rsplit("::", 1)
            cls = cls.split("::")[-1]
        cands = by_class.get(cls, {}).get(ident, [])
        if n not in labels and len(cands) > 1:
            cands = [c for c in cands if c[2] is None] or cands
        if not cands or not re.fullmatch(r"\w+", n):
            continue
        ret, params, _, is_static = cands[0]
        if ident == cls:
            ret = f"{cls}*"
        if ret is None:
            continue
        ps = ([] if is_static else [f"{cls if cls in known else 'void'}* this"]) + c_params(params)
        out.append(f"{ret} {n}({', '.join(ps) or 'void'});")
    return out


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("-o", "--out", type=Path, default=OUT / "ctx.c")
    a = ap.parse_args()
    rows = atlas.read_csv(atlas.SYMBOLS, atlas.SYM_FIELDS)
    tags, typedefs = parse_sdb(sdb_records())
    chk = Checker(c_base() + "\ntypedef struct VtEntry { s16 delta; s16 index; void *func; } VtEntry;\n"
                  + "void *__builtin_new(u32 size);\nvoid __builtin_delete(void *p);\n"
                  + "void *__builtin_vec_new(u32 size);\nvoid __builtin_vec_delete(void *p);\n"
                  + "void __pure_virtual(void);\n")
    have_tags = set(re.findall(r"\b(?:struct|union)\s+(\w+)\s*\{", chk.src))
    have_types = {k for k, is_type in chk.scope.items() if is_type} | BUILTIN
    tdname = {a["tag"]: n for n, a in typedefs.items() if a.get("tag", "").startswith(".")}
    skip = {t for t in tags if t in have_tags or t in have_types or tdname.get(t) in have_types}
    tags = {t: v for t, v in tags.items() if t not in skip or v[0] == "enum"}
    BARE.update(n for n in (have_types - have_tags) if n not in BUILTIN)
    BARE.update(tdname[t] for t in skip if tdname.get(t) in have_types and tdname[t] not in have_tags)
    defs, vts = struct_bodies(tags, typedefs, vtables(rows))
    # forward typedefs first, so every struct can point at every other
    fwd = []
    for name, body in defs:
        kind = body.split()[0]
        fwd.append(f"typedef {kind} {name} {name};")
        fwd.append(f"struct {name}_vtbl;" if name in vts else "")
    n_types = 0
    for f in fwd:
        if f:
            chk.add(f)
    for name, body in defs:
        if name in vts:
            chk.add(vts[name])
        n_types += chk.add(body)
    known = {n for n, _ in defs} | have_tags
    ident_ok = known | have_types | {"void", "char", "int", "short", "long", "float", "double", "unsigned", "signed"}

    def add_degraded(d: str) -> bool:
        if chk.add(d):
            return True
        chk.dropped.pop()
        d2 = re.sub(r"\b([A-Za-z_]\w*)(\s*\*)", lambda m: (m[1] if m[1] in ident_ok else "void") + m[2], d)
        return d2 != d and chk.add(d2)

    n_ext = 0
    for h in sorted((ROOT / "src").rglob("*.h")):
        text = gen_c.COMMENT.sub(" ", h.read_text(errors="replace"))
        for blk in EXTERN_C.findall(text):
            for stmt in re.findall(r"[^;{}#]+;", re.sub(r"^\s*#.*$", "", blk, flags=re.M)):
                s = " ".join(stmt.split())
                if s and not re.match(r"(class|struct)\s+\w+;$", s):
                    n_ext += add_degraded(s.replace("::", "_"))
    n_meth = sum(add_degraded(d) for d in method_decls(rows, known))
    a.out.parent.mkdir(parents=True, exist_ok=True)
    a.out.write_text("/* generated by tools/m2c_ctx.py */\n" + chk.src.split("\n", 1)[1] + "\n"
                     + "\n".join(chk.kept) + "\n")
    print(f"m2c_ctx: {a.out.resolve().relative_to(ROOT)}: {n_types} types, {len(vts)} vtables, "
          f"{n_ext} extern \"C\" declarations, {n_meth} methods; {len(chk.dropped)} rejected")
    for d, e in chk.dropped[:15]:
        print(f"  rejected: {d}  ({e})")
    return 0


if __name__ == "__main__":
    sys.exit(main())
