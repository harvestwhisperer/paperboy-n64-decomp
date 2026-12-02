#!/usr/bin/env python3
"""paperboy-n64's classes and the names this project gives them: research/pn64/classes.tsv.

    research/pn64/class_map.py

For every class paperboy-n64 (its symbol_addrs.txt) names in a vtable, ctor,
dtor or method symbol: its vtable/ctor/dtor addresses (us), the TU holding its methods here, and
the name here. Lego Racers names (paperboy-n64 commit 4d56b24, "Adopt Racers class names") and
behaviour names stay, status tentative; paperboy-n64's nicknames (animals, StructXX, ObjX,
NodeN, ...) become `Unk_<vtable vram>` (or of the constructor when there is no vtable; ANCHOR
for the two with neither in paperboy-n64's symbols). A vtable paperboy-n64 does not name is the
one the constructor stores.
"""
import collections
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

RACERS = re.compile(r"^(Gol|Gdb|Cmb)[A-Z]")
# descriptive names paperboy-n64 gave from behaviour (kept, tentative)
BEHAVIOUR = {"Heap", "HeapPool", "InputDevice", "InputManager", "ControllerDevice", "GameContext",
             "GameSubContext", "MusicGroupState", "N64Camera", "N64ControllerSystem",
             "N64RenderContext", "Particle", "RomFile", "SaveGameFile"}
# classes paperboy-n64 gives no vtable or constructor: the vtable found here, or the first method
ANCHOR = {"StructTTBase": 0x800009F0,  # its own vtable, cut out in phase 6 (tu_D260)
          "OtherBird": 0x800400C0}  # abstract GolFileParser subclass: only its leaves have vtables


def is_vtable(rom: bytes, layout, vram: int) -> bool:
    """A G++ 2.x vtable starts with an empty entry and a {0, function} entry."""
    import sect_split
    seg = sect_split.seg_of(layout, vram)
    r0, v0 = next((r, v) for sg, r, v in layout if sg == seg)
    off = vram - v0 + r0
    w = [int.from_bytes(rom[off + 4 * i:off + 4 * i + 4], "big") for i in range(4)]
    return w[0] == w[1] == w[2] == 0 and 0x80000000 <= w[3] < 0x80400000


def holds(rom: bytes, layout, vram: int, func: int) -> bool:
    """Whether the vtable at vram has func in one of its first 64 slots."""
    import sect_split
    seg = sect_split.seg_of(layout, vram)
    r0, v0 = next((r, v) for sg, r, v in layout if sg == seg)
    off = vram - v0 + r0
    return any(int.from_bytes(rom[off + 8 * k + 4:off + 8 * k + 8], "big") == func for k in range(1, 64))


def ctor_vtable(name: str, dtors: list[int], rom: bytes, layout) -> int | None:
    """The vtable a constructor stores for its class: the one holding the class's destructor, else
    the last one (an inlined base constructor's store comes first; an embedded member's vtable
    may come later, so the destructor decides when it is known)."""
    f = next((ROOT / "asm/us/nonmatchings").rglob(f"{name}.s"), None)
    if f is None:
        return None
    rows = {r["name"]: r for r in atlas.read_csv(atlas.SYMBOLS, atlas.SYM_FIELDS)}
    vts = [int(r["us"], 16) for lab in dict.fromkeys(re.findall(r"%lo\(([\w.$]+)\)", f.read_text()))
           if (r := rows.get(lab)) and r["kind"] == "rodata" and r["us"] and is_vtable(rom, layout, int(r["us"], 16))]
    for v in vts:
        if any(holds(rom, layout, v, d) for d in dtors):
            return v
    return vts[-1] if vts else None


def main() -> int:
    addr = {}
    for ln in (PN / "symbol_addrs.txt").read_text().splitlines():
        m = re.match(r"\s*([^\s=]+)\s*=\s*0x([0-9A-Fa-f]+)", ln)
        if m:
            addr[m[1]] = int(m[2], 16)
    rows = atlas.read_csv(atlas.SYMBOLS, atlas.SYM_FIELDS)
    tu_of = {int(r["us"], 16): r["tu"] for r in rows if r["us"] and r["kind"] == "func"}
    info = collections.defaultdict(lambda: {"vt": None, "ctor": [], "dtor": [], "methods": [], "tus": collections.Counter()})
    for n, a in addr.items():
        s = gen_c.source_name(n)
        if not s or "::" not in s:
            continue
        cls, _, meth = s.rpartition("::") if not s.endswith("::") else (s[:-2], "", "")
        c = info[cls]
        if n.startswith("_vt."):
            c["vt"] = a
            continue
        if meth == cls.split("::")[-1]:
            c["ctor"].append(a)
        elif meth.startswith("~"):
            c["dtor"].append(a)
        else:
            c["methods"].append(a)
        if a in tu_of:
            c["tus"][tu_of[a]] += 1
    import sect_split
    rom = (ROOT / "baserom.z64").read_bytes()
    layout = sect_split.seg_layout("us")
    func_name = {int(r["us"], 16): r["name"] for r in rows if r["us"] and r["kind"] == "func"}
    claimed = {c["vt"] for c in info.values() if c["vt"]}
    for cls, c in info.items():
        if c["vt"] is None:
            for a in c["ctor"]:
                if (v := ctor_vtable(func_name.get(a, ""), c["dtor"], rom, layout)) and v not in claimed:
                    c["vt"] = v
                    break
            if c["vt"] is None and cls in ANCHOR and is_vtable(rom, layout, ANCHOR[cls]):
                c["vt"] = ANCHOR[cls]
    out = []
    for cls, c in sorted(info.items()):
        if RACERS.match(cls) or cls in BEHAVIOUR:
            ours, why = cls, "racers" if RACERS.match(cls) else "behaviour"
        else:
            anchor = c["vt"] or (min(c["ctor"]) if c["ctor"] else ANCHOR.get(cls))
            ours, why = (f"Unk_{anchor:08X}", "nickname") if anchor else ("?", "nickname, no vtable/ctor")
        out.append({"pn64": cls, "ours": ours, "kind": why,
                    "vtable": f"{c['vt']:08X}" if c["vt"] else "",
                    "ctor": " ".join(f"{a:08X}" for a in sorted(c["ctor"])),
                    "dtor": " ".join(f"{a:08X}" for a in sorted(c["dtor"])),
                    "methods": str(len(c["methods"])),
                    "tu": " ".join(f"{t.rsplit('/', 1)[-1]}:{k}" for t, k in c["tus"].most_common(3))})
    with (ROOT / "research/pn64/classes.tsv").open("w", newline="") as fh:
        w = csv.DictWriter(fh, list(out[0]), delimiter="\t", lineterminator="\n")
        w.writeheader()
        w.writerows(out)
    print(collections.Counter(o["kind"] for o in out), len(out))
    return 0


if __name__ == "__main__":
    sys.exit(main())
