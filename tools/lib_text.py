#!/usr/bin/env python3
"""Library objects in main .text: find them in every version and cut them in the configs (phase 3).

    tools/lib_text.py locate                    write research/libs/text_<ver>.tsv for every version
    tools/lib_text.py cut [--dry-run]           apply the tables: config lines, tus.csv rows, atlas names

Libraries (docs/compiler.md, lib/<lib>/README.md):
  libultra  2.0J libgultra_rom members (ultralib/build/J/...), placed by tools/ultralib.py's matcher
  libmus    lib/libmus/src with SUPPORT_NAUDIO, compiled with the game pipeline
  n_audio   lib/n_audio/src (-DN_MICRO), compiled with the game pipeline
  gcc       lib/gcc/src/libgcc2.c, one object per L_ member
  libc      the game's own C runtime, one object at the start of .text up to the junk before
            nnsched (no source yet; function names from paperboy-n64, tentative)
  rsp       rspboot, gspF3DEX2.NoN_fifo 2.08, n_aspMain text (textbin), found by their bytes

An object starts at its first function's exact (relocation-masked) match; if that function is not
found exactly (a version difference), at the end of the previous object rounded up to 0x10.
Its .text size is the compiled object's. The bytes between an object's end and the next object's
start are linker junk: a `textbin` piece `pad/main_<us vram>`. The tables list every object and pad
with its ROM start and size; `cut` replaces each coarse block that holds library objects with
`asm` subsegments per object (libultra too, until phase 6 links the archive) plus their pads, adds
tus.csv rows (category lib/pad) and an atlas row per function (status lib; libc's tentative).
"""
from __future__ import annotations

import argparse
import re
import struct
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools/atlas"))
import atlas  # noqa: E402
import lib_locate  # noqa: E402
import ultralib  # noqa: E402

VERSIONS = atlas.VERSIONS
ROMS = {"us": "baserom.z64", "pal": "baserom.pal.z64"}
VRAM_OFF = 0x7FFFF400  # main: vram = rom + VRAM_OFF
MAIN_TEXT = {"us": (0x6BD0, 0x64F60), "pal": (0x6BD0, 0x65010)}
ALIGN = 0x10
OUT = ROOT / "research/libs"

LIBMUS_SRC = ROOT / "lib/libmus/src"
NAUDIO_SRC = ROOT / "lib/n_audio/src"
LIBMUS = ["player", "player_fx", "aud_dma", "aud_sched", "aud_thread", "aud_samples", "lib_memory"]
NAUDIO = ["n_auxbus", "n_drvrNew", "n_env", "n_load", "n_mainbus", "n_resample", "n_reverb", "n_save",
          "n_sl", "n_synaddplayer", "n_synallocfx", "n_synallocvoice", "n_syndelete", "n_synfreefx",
          "n_synfreevoice", "n_syngetfxref", "n_syngetpriority", "n_synremoveplayer", "n_synsetfxmix",
          "n_synsetfxparam", "n_synsetfxtype", "n_synsetpan", "n_synsetpitch", "n_synsetpriority",
          "n_synsetvol", "n_synstartvoice", "n_synstartvoiceparam", "n_synstopvoice", "n_synthesizer"]
GCC = ["divdi3", "udivdi3", "umoddi3", "op_vnew", "op_vdel"]
# Objects whose ROM version differs from the reference source: their .text size in the ROM, and
# those that follow the previous object with no pad (their first function is the changed one)
SIZE_OVERRIDE = {"lib/n_audio/src/n_synsetfxtype": 0x70, "lib/n_audio/src/n_synthesizer": 0x544}
AFTER_PREVIOUS = {"lib/n_audio/src/n_synsetfxtype"}
# RSP text pieces: (tu, a source ROM and range holding the same bytes)
RSP_REF = {
    "rsp/rspboot": (ROOT / "baserom.z64", 0x4F0A0, 0xD0),
    "rsp/n_aspMain": (ROOT / "baserom.z64", 0x50500, 0xC60),
}
RSP_F3DEX2 = "rsp/gspF3DEX2_NoN_fifo"  # between rspboot and n_aspMain (version string in its data)


# ------------------------------------------------------------------------------ objects
def compiled(src: Path, extra: list[str], ver: str) -> ultralib.Obj:
    with tempfile.TemporaryDirectory(dir=ROOT / "build") as t:
        blob = lib_locate.build(src, ver, "sn281", ["-O2"], extra, Path(t))
    return ultralib.parse_elf(blob, src.name)


def sources(ver: str) -> list[tuple[str, str, ultralib.Obj]]:
    """(lib, tu, object) for every compiled library object, in no particular order."""
    out = []
    for n in LIBMUS:
        out.append(("libmus", f"lib/libmus/src/{n}", compiled(
            LIBMUS_SRC / f"{n}.c", ["-Iultralib/include/PR", f"-I{LIBMUS_SRC}", "-DSUPPORT_NAUDIO"], ver)))
    for n in NAUDIO:
        out.append(("n_audio", f"lib/n_audio/src/{n}", compiled(
            NAUDIO_SRC / f"{n}.c", ["-Iultralib/include/PR", "-Iultralib/include/compiler/gcc",
                                   f"-I{NAUDIO_SRC}", "-DN_MICRO"], ver)))
    for n in GCC:
        out.append(("gcc", f"lib/gcc/src/_{n}", compiled(ROOT / "lib/gcc/src/libgcc2.c", [f"-DL_{n}"], ver)))
    return out


# libc: one object from the start of main .text to the junk pad before nnsched (same in all versions)
LIBC = ("lib/libc/src/libc", 0x6BD0, 0x7654)
LIBC_FUNCS = [  # offset, name (paperboy-n64; MSVC CRT names: shortsort/swap are qsort.c's helpers)
    (0x000, "qsort"), (0x1F0, "strtok"), (0x2F4, "memcmp"), (0x340, "memset"), (0x36C, "strcmp"),
    (0x3AC, "strcpy"), (0x3E4, "rand"), (0x430, "srand"), (0x43C, "atoi"), (0x4CC, "atof"),
    (0x5F0, "strcat"), (0x650, "stricmp"), (0x6A0, "strncat"), (0x708, "strncmp"), (0x760, "strncpy"),
    (0x7A8, "strnicmp"), (0x83C, "strrchr"), (0x89C, "strstr"), (0x910, "strupr"), (0x950, "tolower"),
    (0x970, "toupper"), (0x990, "shortsort"), (0xA40, "swap")]


def funcs(o: ultralib.Obj) -> list[tuple[int, str]]:
    return sorted((s.value, s.name) for s in o.syms if s.sect == ".text" and s.kind in ("FUNC", "OBJECT")
                  and s.glob or (s.sect == ".text" and s.kind == "FUNC"))


def func_hits(o: ultralib.Obj, rom: bytes, lo: int, hi: int) -> dict[str, list[int]]:
    """Function name -> ROM offsets of the object start implied by an exact match of that function."""
    text = o.data.get(".text", b"")
    relo = {off: lib_locate.MASK.get(typ, 0xFFFFFFFF) for off, typ, _ in o.rels.get(".text", [])}
    fs = funcs(o)
    out = {}
    for k, (start, name) in enumerate(fs):
        end = fs[k + 1][0] if k + 1 < len(fs) else len(text)
        words = [(struct.unpack_from(">I", text, a)[0], relo.get(a, 0xFFFFFFFF)) for a in range(start, end, 4)]
        if len(words) >= 2:
            out[name] = [h - start for h in lib_locate.find(words, rom, lo, hi)]
    return out


# ------------------------------------------------------------------------------ locate
def locate(ver: str) -> list[tuple[str, str, int, int, str]]:
    """(lib, tu, rom start, .text size, how) for every library object of a version, sorted."""
    rom = (ROOT / ROMS[ver]).read_bytes()
    lo, hi = MAIN_TEXT[ver]
    rows = []
    rows.append(("libc", LIBC[0], LIBC[1], LIBC[2] - LIBC[1], "behaviour (MSVC-style CRT)"))
    # libultra: the archive matcher (whole objects)
    for ln in ultralib_scan(ver):
        rows.append(("libultra", ln[1], ln[0], ln[2], "archive"))
    # compiled objects, per library in link order: the start most exact functions agree on, at or
    # after the previous object's end (tiny stubs match in many places); an override or no exact
    # function places it right after the previous object
    pending = []
    prev_end: dict[str, int] = {}
    for lib, tu, o in sources(ver):
        size = SIZE_OVERRIDE.get(tu, len(o.data.get(".text", b"")))
        starts = [s for hits in func_hits(o, rom, lo, hi).values() for s in hits
                  if s >= prev_end.get(lib, lo) and tu not in AFTER_PREVIOUS]
        votes = {s: starts.count(s) for s in starts}
        if votes:
            best = max(votes, key=lambda s: (votes[s], -s))
            nfun = len(funcs(o))
            rows.append((lib, tu, best, size, f"{votes[best]}/{nfun} functions exact"))
            prev_end[lib] = best + size
        elif lib in prev_end:
            at = -(-prev_end[lib] // ALIGN) * ALIGN if tu not in AFTER_PREVIOUS else prev_end[lib]
            rows.append((lib, tu, at, size, "placed after the previous object"))
            prev_end[lib] = at + size
        else:
            pending.append((lib, tu, size))
    # RSP text
    for tu, (path, at, n) in RSP_REF.items():
        ref = path.read_bytes()[at:at + n]
        hit = rom.find(ref, lo, hi)
        if hit >= 0:
            rows.append(("rsp", tu, hit, n, "identical bytes"))
    rows.sort(key=lambda r: r[2])
    boot = next(r for r in rows if r[1] == "rsp/rspboot")
    asp = next(r for r in rows if r[1] == "rsp/n_aspMain")
    rows.append(("rsp", RSP_F3DEX2, boot[2] + boot[3], asp[2] - boot[2] - boot[3], "between rspboot and n_aspMain"))
    rows.sort(key=lambda r: r[2])
    # objects with no exact function: after the previous object of the same library list order
    for lib, tu, size in pending:
        order = NAUDIO if lib == "n_audio" else LIBMUS if lib == "libmus" else []
        name = tu.rsplit("/", 1)[1]
        prev = order[order.index(name) - 1] if name in order and order.index(name) else None
        p = next((r for r in rows if r[1].endswith("/" + prev)), None) if prev else None
        if p is None:
            print(f"{ver}: cannot place {tu}", file=sys.stderr)
            continue
        rows.append((lib, tu, -(-(p[2] + p[3]) // ALIGN) * ALIGN, size, "placed after " + p[1]))
        rows.sort(key=lambda r: r[2])
    return rows


def ultralib_scan(ver: str) -> list[tuple[int, str, int]]:
    """(rom, tu, size) of every libultra object, unambiguous placements only (tools/ultralib.py scan)."""
    import contextlib
    import io
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        ultralib.scan(ver)
    out = []
    for ln in buf.getvalue().splitlines():
        m = re.match(r"- \[0x([0-9A-F]+), ultralib, ([\w/]+)\]\s+# \w+ size (0x[0-9a-f]+)( +AMBIGUOUS)?", ln)
        if m and not m[4]:
            out.append((int(m[1], 16), m[2], int(m[3], 16)))
    return out


def with_pads(rows, ver: str) -> list[tuple[str, str, int, int, str]]:
    """Insert a pad row wherever an object ends before the next one starts (same run of objects)."""
    out = []
    for k, r in enumerate(rows):
        out.append(r)
        end = r[2] + r[3]
        nxt = rows[k + 1][2] if k + 1 < len(rows) else None
        if nxt is not None and end < nxt and nxt - end < 0x100:
            out.append(("pad", "", end, nxt - end, "junk" if nxt - end < 0x10 else "gap"))
        elif end % ALIGN and r[0] != "pad":  # the last object of a run: objects are 0x10-aligned
            out.append(("pad", "", end, -end % ALIGN, "junk"))
    return out


def write_tables() -> int:
    OUT.mkdir(parents=True, exist_ok=True)
    for ver in VERSIONS:
        rows = with_pads(locate(ver), ver)
        lines = ["lib\ttu\trom\tsize\thow"]
        lines += [f"{lib}\t{tu}\t{at:X}\t{n:X}\t{how}" for lib, tu, at, n, how in rows]
        (OUT / f"text_{ver}.tsv").write_text("\n".join(lines) + "\n")
        print(f"research/libs/text_{ver}.tsv: {sum(1 for r in rows if r[0] != 'pad')} objects, "
              f"{sum(1 for r in rows if r[0] == 'pad')} pads")
    return 0


def read_table(ver: str) -> list[tuple[str, str, int, int, str]]:
    out = []
    for ln in (OUT / f"text_{ver}.tsv").read_text().splitlines()[1:]:
        lib, tu, at, n, how = ln.split("\t")
        out.append((lib, tu, int(at, 16), int(n, 16), how))
    return out


# ------------------------------------------------------------------------------ cut
SUB = re.compile(r"^(\s*)- \[0x([0-9A-Fa-f]+), (\w+), ([\w/.]+)\]\s*$")


def cut(dry: bool) -> int:
    tables = {v: read_table(v) for v in VERSIONS}
    # pad names come from us: pair pads by position in the object sequence
    def pad_names(ver):
        names, prev = {}, None
        for lib, tu, at, n, how in tables[ver]:
            if lib == "pad":
                names[at] = prev
            else:
                prev = tu
        return names
    us_pad_at = {prev: at for at, prev in pad_names("us").items()}
    for ver in VERSIONS:
        cfg = ROOT / f"config/{ver}/splat.{ver}.yaml"
        lines = cfg.read_text().splitlines()
        rows = tables[ver]
        pads = pad_names(ver)
        objs = {at: (lib, tu) for lib, tu, at, n, how in rows}
        sizes = {at: n for lib, tu, at, n, how in rows}
        out = []
        for i, ln in enumerate(lines):
            m = SUB.match(ln)
            if not m or m[3] != "asm":
                out.append(ln)
                continue
            indent, start = m[1], int(m[2], 16)
            nxt = next((int(n[2], 16) for l2 in lines[i + 1:] if (n := SUB.match(l2))), None)
            inside = sorted(a for a in objs if start <= a < (nxt or 1 << 32))
            if not inside:
                out.append(ln)
                continue
            pos = start
            for a in inside:
                lib, tu = objs[a]
                if a > pos:  # game code before this object: keep the block's name if it starts here
                    out.append(f"{indent}- [0x{pos:X}, asm, {m[4] if pos == start else coarse_name(pos, ver, rows)}]")
                if lib == "pad":
                    us_at = us_pad_at.get(pads[a], a) if ver != "us" else a
                    tu = f"pad/main_{us_at + VRAM_OFF:08X}"
                    out.append(f"{indent}- [0x{a:X}, textbin, {tu}]")
                elif lib == "rsp":
                    out.append(f"{indent}- [0x{a:X}, textbin, {tu}]")
                else:
                    out.append(f"{indent}- [0x{a:X}, asm, {tu}]")
                pos = a + sizes[a]
            if nxt is None or pos < nxt:
                out.append(f"{indent}- [0x{pos:X}, asm, {coarse_name(pos, ver, rows)}]")
        if dry:
            print("\n".join(l for l in out if l not in lines))
        else:
            cfg.write_text("\n".join(out) + "\n")
    if not dry:
        tus_rows(tables)
        atlas_rows(tables)
    return 0


def coarse_name(pos: int, ver: str, rows) -> str:
    """A coarse game block after a library object: src/text_<us vram>; pal uses us's address of the
    same block (the object before it, paired through the us table)."""
    if ver == "us":
        return f"src/text_{pos + VRAM_OFF:08X}"
    prev = max((r for r in rows if r[2] + r[3] <= pos and r[0] != "pad"), key=lambda r: r[2])
    us = next(r for r in read_table("us") if r[1] == prev[1])
    us_rows = read_table("us")
    k = us_rows.index(us)
    end = us[2] + us[3]
    while k + 1 < len(us_rows) and us_rows[k + 1][0] == "pad":
        k += 1
        end = us_rows[k][2] + us_rows[k][3]
    return f"src/text_{end + VRAM_OFF:08X}"


def tus_rows(tables) -> None:
    rows = atlas.read_csv(atlas.TUS, atlas.TU_FIELDS)
    have = {r["tu"] for r in rows}
    cfg_tus = set()
    for ver in VERSIONS:
        cfg_tus |= set(atlas.config_text_ranges(ver))
    for tu in sorted(cfg_tus - have):
        lib = tu.split("/")[1] if tu.startswith("lib/") else ""
        if tu.startswith("pad/"):
            rows.append({"tu": tu, "category": "pad", "status": "split", "notes": "linker padding: junk bytes"})
        elif tu.startswith("rsp/"):
            rows.append({"tu": tu, "category": "rsp", "status": "lib", "notes": "RSP microcode text"})
        elif lib:
            rows.append({"tu": tu, "category": f"lib/{lib}", "status": "lib", "notes": ""})
        else:
            rows.append({"tu": tu, "category": "coarse", "status": "coarse", "notes": "game .text block between library objects"})
    rows = [r for r in rows if r["tu"] in cfg_tus or not any(r[v] for v in VERSIONS)]
    order = {}
    for ln in (ROOT / "config/us/splat.us.yaml").read_text().splitlines():
        if (m := SUB.match(ln)):
            order.setdefault(m[4], int(m[2], 16))
    rows.sort(key=lambda r: order.get(r["tu"], 0))
    for r in rows:
        for v in VERSIONS:
            r[v] = ""
    atlas.write_csv(atlas.TUS, atlas.TU_FIELDS, rows)
    atlas.cmd_tus(True)


def pinned_funcs(ver: str, table) -> dict[str, dict[str, int]]:
    """tu -> function -> ROM address, for functions found exactly at their object's start plus their
    compiled offset, or pinned between two such neighbours (the object's start or end counts as one).
    Functions of an object whose ROM version differs elsewhere are left out (phase 4 maps them)."""
    rom = (ROOT / ROMS[ver]).read_bytes()
    lo, hi = MAIN_TEXT[ver]
    starts = {tu: (at, n) for lib, tu, at, n, how in table}
    out: dict[str, dict[str, int]] = {}
    for _, tu, o in sources(ver):
        if tu not in starts:
            continue
        at, size = starts[tu]
        fs = funcs(o)
        hits = func_hits(o, rom, lo, hi)
        exact = [at in hits.get(name, []) for _, name in fs]
        same_size = len(o.data.get(".text", b"")) == size
        got = {}
        for k, (off, name) in enumerate(fs):
            before = k == 0 or exact[k - 1]
            after = exact[k + 1] if k + 1 < len(fs) else same_size
            # an exact match anywhere inside the object (the ROM may order its functions differently)
            inside = [h + off for h in hits.get(name, []) if at <= h + off < at + size]
            if len(inside) == 1:
                got[name] = inside[0]
            elif exact[k] or (before and after):
                got[name] = at + off
        out[tu] = got
    libc = next((r for r in table if r[1] == LIBC[0]), None)
    if libc:
        out[LIBC[0]] = {name: libc[2] + off for off, name in LIBC_FUNCS}
    return out


def atlas_rows(tables) -> None:
    """A row per library function (status lib; libc tentative), with every version's address."""
    rows = atlas.read_csv(atlas.SYMBOLS, atlas.SYM_FIELDS)
    by_addr = {v: {int(r[v], 16): r for r in rows if r[v] and r["kind"] == "func"} for v in VERSIONS}
    names = {r["name"]: r for r in rows}
    placed = {v: pinned_funcs(v, tables[v]) for v in VERSIONS}
    for tu in {tu for v in VERSIONS for tu in placed[v]}:
        for name in {n for v in VERSIONS for n in placed[v].get(tu, {})}:
            addr = {v: placed[v][tu][name] + VRAM_OFF for v in VERSIONS if name in placed[v].get(tu, {})}
            status = "tentative" if tu == "lib/libc/src/libc" else "lib"
            r = names.get(name) or next((by_addr[v].get(a) for v, a in addr.items() if by_addr[v].get(a)), None)
            if r is None:
                r = {k: "" for k in atlas.SYM_FIELDS}
                r.update(name=name, kind="func")
                rows.append(r)
            elif r["name"] != name:
                atlas.journal([(r["name"], name, f"{tu}: library function")])
                names.pop(r["name"], None)
                r["name"] = name
            names[name] = r
            for v, a in addr.items():
                r[v] = f"{a:08X}"
            r.update(tu=tu, status=status, scope="global")
    # libultra: function symbols of each placed archive member
    arch = ultralib.archive()
    tus = dict.fromkeys(t[1] for v in VERSIONS for t in tables[v] if t[0] == "libultra")
    for tu in tus:
        o = arch[ultralib.member(tu)]
        for s in o.syms:
            if s.sect != ".text" or s.kind == "SECTION" or not s.glob or s.weak or s.name.startswith("."):
                continue
            addr = {v: t[2] + s.value + VRAM_OFF for v in VERSIONS
                    for t in tables[v] if t[1] == tu}
            r = names.get(s.name) or next((by_addr[v].get(a) for v, a in addr.items() if by_addr[v].get(a)), None)
            if r is None:
                r = {k: "" for k in atlas.SYM_FIELDS}
                r.update(name=s.name, kind="func")
                rows.append(r)
            elif r["name"] != s.name:
                atlas.journal([(r["name"], s.name, f"{tu}: libultra 2.0J")])
                names.pop(r["name"], None)
                r["name"] = s.name
            names[s.name] = r
            for v, a in addr.items():
                r[v] = f"{a:08X}"
            r.update(tu=tu, status="lib", scope="global")
    atlas.write_csv(atlas.SYMBOLS, atlas.SYM_FIELDS, sorted(rows, key=atlas.sort_key))
    atlas.cmd_gen()


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    sub.add_parser("locate")
    c = sub.add_parser("cut")
    c.add_argument("--dry-run", action="store_true")
    a = ap.parse_args()
    if a.cmd == "locate":
        return write_tables()
    return cut(a.dry_run)


if __name__ == "__main__":
    sys.exit(main())
