#!/usr/bin/env python3
"""Port paperboy-n64's class headers to include/types/ with this project's names.

    research/pn64/port_headers.py [--write]     report (default) or write the headers

Each paperboy-n64 header (its include/) becomes include/types/<same path>, a
nickname class's header `unk_<vram>.h` after its class; structs.h is split by class into topic
headers (STRUCTS). Class names follow research/pn64/classes.tsv. A method with a slot or address
placeholder name (`vfuncN`, `virtN`, `func_<vram>`, `unkN`) gets the asm label of its atlas row:
`vfuncN` of a class with a vtable is the function in slot N of that vtable (read from the ROM);
otherwise paperboy-n64's symbol_addrs.txt gives the address. Methods with real names, ctors and
dtors carry their mangled atlas names (research/pn64/import_names.py) and need no label.
Unresolved methods are listed; a reference to one fails at link time.
"""
from __future__ import annotations

import csv
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
PN = ROOT / "external/paperboy-n64"  # a clone of github.com/marijnvdwerf/paperboy-n64
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools/atlas"))
import atlas  # noqa: E402
import gen_c  # noqa: E402
import sect_split  # noqa: E402

SKIP = {"common.h", "include_asm.h", "structs.h"}
# structs.h: class -> topic header
STRUCTS = {
    "StructTTBase": "unk_80000680.h", "StructTT": "unk_80000680.h",
    "GolDirEntry": "gol_file_source.h", "GolFileSource": "gol_file_source.h",
    "StructYYHandler": "app.h", "StructYYUnk88": "app.h", "GolApp": "app.h",
    "StructYYInnerBase": "app.h", "StructYYInner": "app.h", "StructYY": "app.h",
    "StructYYSubA8Node": "render/draw_state.h", "GolDrawState": "render/draw_state.h",
    "GolCommonDrawState": "render/draw_state.h", "StructYYSubA8Inner1": "render/draw_state.h",
    "N64RenderContext": None, "StructYYSubA8": "render/draw_state.h",
    "StructUUBase": "audio.h", "StructUU": "audio.h", "MusicGroupState": "audio.h",
    "StructVV": "audio.h", "StructWWParent": "audio.h", "musConfig": None,
    "StructWWBase": "audio.h", "StructWW": "audio.h",
}
# what each topic header split from structs.h needs
TOPIC_INCLUDES = {
    "unk_80000680.h": ["common.h"],
    "gol_file_source.h": ["common.h", "types/gol_stream.h"],
    "render/draw_state.h": ["common.h", "PR/sched.h", "types/gol_surface.h", "types/render/gol_render_device.h"],
    "app.h": ["common.h", "types/gol_file_source.h", "types/render/draw_state.h",
              "types/n64_controller_system.h", "types/heap.h"],
    "audio.h": ["common.h", "lib/libmus/src/libmus.h", "types/gol_stream.h"],
}
# paperboy-n64 types with no symbols (interfaces seen only through pointers): named after the
# first function that uses them, until their vtable is known
EXTRA = {"StructYYHandler": "Unk_8000C780", "StructYYUnk88": "Unk_8000C74C",
         "StructYYSubA8Node": "Unk_80010A6C",
         # a base that only puts the vptr before the data of its one known subclass
         "StructUUBase": "Unk_80004028_Base",
         # a RomFile leaf known only from the local vtable copies of the TUs that construct it
         "File": "Unk_80000AE0",
         # helper structs of unknown classes
         "MarsupialVertex": "Unk_80003978_Vertex", "OtterStone": "Unk_800051A0_Sub"}
# paperboy-n64 headers corrected against the ROM's vtables and layouts
FIXUPS = {
    "structs.h": [
        # slot 1 of _vt.12Unk_80000BF8 is the class's destructor
        ("""    /* 0x00 */ // vtable

    virtual void vfunc1() = 0;
    virtual void vfunc2();""", """    /* 0x00 */ // vtable

    virtual ~StructYYInnerBase();
    virtual void vfunc1() = 0;
    virtual void vfunc2();"""),
        # _vt.12Unk_80000BF8 has 28 slots: the destructor and vfunc1..27
        ("""    virtual void vfunc27();
    virtual void vfunc28();
};""", """    virtual void vfunc27();
};"""),
        # _vt.12Unk_80004028 has 10 slots, all StructUU's (tu_3EE50): its destructor and nine
        ("""    virtual ~StructUUBase();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
};""", """    virtual ~StructUUBase();
    virtual void vfunc1() = 0;
    virtual void vfunc2() = 0;
    virtual void vfunc3() = 0;
    virtual void vfunc4() = 0;
    virtual void vfunc5() = 0;
    virtual void vfunc6() = 0;
    virtual void vfunc7() = 0;
    virtual void vfunc8() = 0;
    virtual void vfunc9() = 0;
};"""),
        ("""    StructUU();
};""", """    StructUU();
    virtual ~StructUU();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void vfunc9();
};"""),
        # _vt.12Unk_80003278 fills every slot its base leaves pure
        ("""    /* 0x04 */ s32 unk4;

    virtual void vfunc1();
};""", """    /* 0x04 */ s32 unk4;

    virtual void vfunc1();
""" + "".join(f"    virtual void vfunc{k}();\n" for k in range(2, 28)) + "};"),
        # _vt.12Unk_80003BF8 has the 13 slots StructWWBase overrides
        ("""    StructWWParent();
    virtual ~StructWWParent();
""", """    StructWWParent();
    virtual ~StructWWParent();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual StructVV* vfunc5();
    virtual void vfunc6(StructVV*);
    virtual class Node2* vfunc7();
    virtual void vfunc8();
    virtual class Node3* vfunc9();
    virtual void vfunc10(void*);
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
"""),
    ],
    "render/gol_render_device.h": [
        # a GolRenderDevice (vptr at 0x12C) filling StructYYSubA8's 0xCD50-byte member
        ("""class N64RenderContext : public GolRenderDevice {
  public:
    /* 0x00 */ s32 unk0;
    /* 0x04 */ char pad4[0xCD4C];
""", """class N64RenderContext : public GolRenderDevice {
  public:
    /* 0x130 */ char pad130[0xCD50 - 0x130];
"""),
    ],
}
PLACEHOLDER = re.compile(r"^(vfunc\d+|virt\d+|func_[0-9A-Fa-f]{8}|unk\w*)$")
DECL = re.compile(r"^(?P<pre>\s*(?:virtual\s+|static\s+|inline\s+)*(?:[\w:<>]+[\s\*&]+)*?)"
                  r"(?P<ident>~?\w+)\s*\((?P<args>[^()]*)\)\s*(?P<const>const\s*)?(?P<ovr>CXX_OVERRIDE\s*)?"
                  r"(?P<pure>=\s*0\s*)?;(?P<rest>.*)$")
CLASS = re.compile(r"^\s*(class|struct)\s+(\w+)\s*(?::\s*(?:public\s+)?(\w+)\s*)?\{")


def pn64_text(h: str) -> str:
    text = (PN / "include" / h).read_text()
    for old, new in FIXUPS.get(h, []):
        if old not in text:
            sys.exit(f"{h}: fixup does not apply: {old[:60]!r}")
        text = text.replace(old, new)
    return text


def load():
    classes = list(csv.DictReader((ROOT / "research/pn64/classes.tsv").open(), delimiter="\t"))
    cmap = {c["pn64"]: c["ours"] for c in classes}
    cmap.update({k: v for k, v in EXTRA.items()})
    addr = {}
    for ln in (PN / "symbol_addrs.txt").read_text().splitlines():
        m = re.match(r"\s*([^\s=]+)\s*=\s*0x([0-9A-Fa-f]+)", ln)
        if m:
            addr.setdefault(gen_c.source_name(m[1]) or m[1], []).append(int(m[2], 16))
    rows = atlas.read_csv(atlas.SYMBOLS, atlas.SYM_FIELDS)
    func_at = {int(r["us"], 16): r["name"] for r in rows if r["us"] and r["kind"] == "func"}
    vt_at = {r["name"]: int(r["us"], 16) for r in rows if r["name"].startswith("_vt.") and r["us"]}
    return cmap, addr, func_at, vt_at


RODATA_STARTS = sorted(int(r["us"], 16) for r in atlas.read_csv(atlas.SYMBOLS, atlas.SYM_FIELDS)
                       if r["kind"] == "rodata" and r["us"])


def vtable_slots(vram: int) -> list[int]:
    """The function word of each slot of the vtable at vram (us ROM), slot 1 first."""
    rom = (ROOT / "baserom.z64").read_bytes()
    layout = sect_split.seg_layout("us")
    seg = sect_split.seg_of(layout, vram)
    r0, v0 = next((r, v) for s, r, v in layout if s == seg)
    off = vram - v0 + r0
    nxt = min((a for a in RODATA_STARTS if a > vram), default=vram + 0x1000)
    out = []
    for k in range(1, 200):
        if vram + 8 * k + 8 > nxt:
            break
        head = int.from_bytes(rom[off + 8 * k:off + 8 * k + 4], "big")
        w = int.from_bytes(rom[off + 8 * k + 4:off + 8 * k + 8], "big")
        if head or not 0x80000000 <= w < 0x80400000:
            break
        out.append(w)
    return out


def rename_classes(text: str, cmap: dict[str, str]) -> str:
    for p in sorted(cmap, key=len, reverse=True):
        if cmap[p] != p and cmap[p] != "?":
            text = re.sub(rf"\b{p}\b", cmap[p], text)
    return text


def parse_classes(text: str) -> dict[str, dict]:
    """pn64 class -> {base, decls: [{ident, virtual, pure, hint}]} for the methods it declares."""
    out = {}
    cls, depth = None, 0
    for ln in text.splitlines():
        if depth == 0 and (m := CLASS.match(ln)):
            cls = m[2]
            out[cls] = {"base": m[3], "decls": []}
        if cls and depth == 1 and (m := DECL.match(ln)):
            hint = re.search(r"//\s*(func_[0-9A-Fa-f]{8})\b", m["rest"])
            out[cls]["decls"].append({"ident": m["ident"], "virtual": "virtual" in m["pre"],
                                      "pure": bool(m["pure"]), "hint": hint and hint[1]})
        depth += ln.count("{") - ln.count("}")
        if depth == 0:
            cls = None
    return out


def slots_of(cls: str, classes: dict, memo: dict) -> list[str]:
    """The identifiers of cls's vtable slots, slot 1 first (`~` for the destructor)."""
    if cls in memo:
        return memo[cls]
    c = classes.get(cls)
    if c is None:
        return []
    slots = list(slots_of(c["base"], classes, memo)) if c["base"] else []
    for d in c["decls"]:
        ident = "~" if d["ident"].startswith("~") else d["ident"]
        if ident in slots:
            continue  # an override (with or without `virtual`) keeps the base's slot
        if d["virtual"]:
            slots.append(ident)
    memo[cls] = slots
    return slots


def port(text: str, cmap, addr, func_at, vt_at, report: list[str], src: str, classes: dict) -> str:
    """Label placeholder methods; rename classes."""
    out = []
    cls = None
    depth = 0
    memo: dict = {}
    for ln in text.splitlines():
        if depth == 0 and (m := CLASS.match(ln)):
            cls = m[2]
        if cls and depth == 1 and (m := DECL.match(ln)) and PLACEHOLDER.match(m["ident"]):
            ident = m["ident"]
            label = None
            ours = cmap.get(cls, cls)
            vt = vt_at.get(f"_vt.{len(ours)}{ours}")
            slots = slots_of(cls, classes, memo)
            hint = re.search(r"//\s*(func_[0-9A-Fa-f]{8})\b", m["rest"])
            if ident in slots and vt:
                k = slots.index(ident) + 1
                words = vtable_slots(vt)
                if k <= len(words):
                    label = func_at.get(words[k - 1])
                    if label == "__pure_virtual":
                        if not m["pure"]:
                            report.append(f"{src}: {cls}::{ident} (slot {k}) is pure in the ROM's vtable: made pure")
                            ln = ln[:m.start("rest") - 1].rstrip() + " = 0;" + m["rest"]
                        out.append(ln)
                        depth += ln.count("{") - ln.count("}")
                        continue
                    if hint and label != hint[1]:
                        report.append(f"{src}: {cls}::{ident} slot {k} is {label}, comment says {hint[1]}")
            elif m["pure"]:
                out.append(ln)
                depth += ln.count("{") - ln.count("}")
                continue
            if label is None and hint and int(hint[1][5:], 16) in func_at:
                label = func_at[int(hint[1][5:], 16)]
            if label is None:
                cands = addr.get(f"{cls}::{ident}", [])
                if len(cands) == 1:
                    label = func_at.get(cands[0])
                elif re.fullmatch(r"func_[0-9A-Fa-f]{8}", ident) and int(ident[5:], 16) in func_at:
                    label = func_at[int(ident[5:], 16)]
            if label and m["pure"]:
                report.append(f"{src}: {cls}::{ident} declared pure, ROM has {label}: made {label}")
            if label:
                ln = ln[:m.start("rest") - 1].rstrip()
                ln = re.sub(r"\s*=\s*0\s*$", "", ln)
                ln = re.sub(r"\s*CXX_OVERRIDE\s*$", "", ln)
                ln += f' asm("{label}");' + re.sub(r"\s*//\s*func_[0-9A-Fa-f]{8}\s*$", "", m["rest"])
            else:
                report.append(f"{src}: {cls}::{ident} unresolved")
        depth += ln.count("{") - ln.count("}")
        if depth == 0:
            cls = None
        out.append(ln)
    text = "\n".join(out) + "\n"
    text = re.sub(r"\s*CXX_OVERRIDE", "", text)
    return rename_classes(text, cmap)


def fix_includes(text: str, hmap: dict[str, str]) -> str:
    def sub(m):
        h = m[1]
        if h in ("common.h",):
            return '#include "common.h"'
        if h == "sched.h":
            return '#include "PR/sched.h"'
        if h == "os.h":
            return '#include "PR/os.h"'
        if h == "structs.h":
            return "\n".join(f'#include "types/{t}"' for t in sorted({t for t in STRUCTS.values() if t}))
        return f'#include "types/{hmap.get(h, h)}"'
    return re.sub(r'#include "([^"]+)"', sub, text)


def split_structs(text: str) -> dict[str, list[str]]:
    """structs.h's top-level classes, by topic header (forward declarations dropped)."""
    out: dict[str, list[str]] = {}
    lines = text.splitlines()
    i, depth = 0, 0
    while i < len(lines):
        m = CLASS.match(lines[i])
        if m and depth == 0:
            j, d = i, 0
            while True:
                d += lines[j].count("{") - lines[j].count("}")
                if d == 0 and "}" in lines[j]:
                    break
                j += 1
            # leading comment lines belong to the class
            k = i
            while k > 0 and lines[k - 1].lstrip().startswith("//"):
                k -= 1
            topic = STRUCTS.get(m[2], "MISSING")
            if topic == "MISSING":
                sys.exit(f"structs.h: no topic for {m[2]}")
            if topic:
                out.setdefault(topic, []).append("\n".join(lines[k:j + 1]))
            i = j + 1
            continue
        i += 1
    return out


def guard(path: str) -> str:
    return "TYPES_" + re.sub(r"\W", "_", path.removesuffix(".h")).upper() + "_H"


def main() -> int:
    write = "--write" in sys.argv[1:]
    cmap, addr, func_at, vt_at = load()
    classes = list(csv.DictReader((ROOT / "research/pn64/classes.tsv").open(), delimiter="\t"))
    nick = {c["pn64"] for c in classes if c["kind"] == "nickname"}
    hmap = {}  # pn64 header (relative) -> ours
    for h in sorted(p.relative_to(PN / "include").as_posix() for p in (PN / "include").rglob("*.h")):
        if h in SKIP:
            continue
        text = (PN / "include" / h).read_text()
        first = next((m[2] for ln in text.splitlines() if (m := CLASS.match(ln)) and m[2] in cmap), None)
        hmap[h] = f"unk_{cmap[first][4:]}.h" if first in nick else h
    classes_all: dict = {}
    for p in sorted((PN / "include").rglob("*.h")):
        for k, v in parse_classes(pn64_text(p.relative_to(PN / "include").as_posix())).items():
            if p.name == "structs.h" and k == "N64RenderContext":
                continue  # render/gol_render_device.h has the class with its base
            classes_all[k] = v
    report: list[str] = []
    files: dict[str, str] = {}
    for h, ours in hmap.items():
        text = pn64_text(h)
        text = port(text, cmap, addr, func_at, vt_at, report, h, classes_all)
        files[ours] = fix_includes(text, hmap)
    structs = pn64_text("structs.h")
    fwd = "".join(f"class {cmap.get(c, c)};\n" for c, t in STRUCTS.items() if t)
    for topic, blocks in split_structs(structs).items():
        body = port("\n\n".join(blocks), cmap, addr, func_at, vt_at, report, f"structs.h:{topic}", classes_all)
        body = fix_includes(body, hmap)
        head = "".join(f'#include "{i}"\n' for i in TOPIC_INCLUDES[topic])
        files[topic] = f"#ifndef {guard(topic)}\n#define {guard(topic)}\n\n{head}\n{fwd}\n{body}\n#endif\n"
    # every class with a vtable here: its declared slots against the ROM's
    memo: dict = {}
    dtors: list[tuple[str, str]] = []
    for cls in classes_all:
        ours = cmap.get(cls, cls)
        vt = vt_at.get(f"_vt.{len(ours)}{ours}")
        if not vt:
            continue
        slots = slots_of(cls, classes_all, memo)
        words = vtable_slots(vt)
        names = [func_at.get(w, f"{w:08X}") for w in words]
        bad = []
        if len(words) == len(slots) + 1 and (vt + 8 + 8 * len(slots)) % 16 == 8:
            words, names = words[:-1], names[:-1]  # the linker's junk fills the last 8 bytes
        if len(slots) != len(words):
            bad.append(f"{len(slots)} slots declared, {len(words)} in the ROM")
        # a slot that overrides a base's destructor is this class's destructor
        if "~" in slots and len(words) >= slots.index("~") + 1:
            d = names[slots.index("~")]
            want = f"_._{len(ours)}{ours}"
            if d.startswith("func_") and not ours.endswith("_Base"):
                dtors.append((d, want))
        for k, n in enumerate(names, 1):
            if n.startswith("_._") and (k > len(slots) or slots[k - 1] != "~"):
                bad.append(f"slot {k} is the destructor {n}, declared {slots[k - 1] if k <= len(slots) else 'nothing'}")
        if bad:
            report.append(f"VTABLE {cls} ({ours}): " + "; ".join(bad))
    with (ROOT / "research/pn64/dtor_renames.tsv").open("w") as fh:
        for old, new in dtors:
            fh.write(f"{old}\t{new}\t\tdestructor: the vtable slot that overrides the base's destructor\n")
    report += [f"DTOR {o} -> {n}" for o, n in dtors]
    for r in report:
        print(r)
    print(f"{len(files)} headers, {len(report)} unresolved/notes")
    if write:
        for path, text in files.items():
            p = ROOT / "include/types" / path
            p.parent.mkdir(parents=True, exist_ok=True)
            p.write_text(text)
    return 0


if __name__ == "__main__":
    sys.exit(main())
