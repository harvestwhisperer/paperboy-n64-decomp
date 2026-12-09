#!/usr/bin/env python3
"""LJAM archive ("game.jam") tool: list, extract and rebuild the game's file archive.

The archive (`docs/formats/ljam.md`) is the ROM's `jam` segment, byte-identical in every version.
`config/jam/layout.tsv` records what the directory tables cannot be rebuilt without: the tree
order, the order of the data and which entries share a data block. It carries names only.

    ljam.py list    ARCHIVE                  print offset, size and path of every entry
    ljam.py extract ARCHIVE OUTDIR [--layout config/jam/layout.tsv]
    ljam.py pack    INDIR OUT     [--layout config/jam/layout.tsv]
    ljam.py layout  ARCHIVE OUT              write the layout file from an archive

ARCHIVE is the archive itself (splat's `assets/<ver>/jam.bin`) or a ROM (`--rom-offset`).
`extract` writes `OUTDIR/GAMEDATA/...`; `pack` rebuilds the archive from that tree and the
layout, and fails if a file's size no longer fits the layout's expectations only when `--strict`.
"""

import argparse
import struct
import sys
from pathlib import Path

MAGIC = b"LJAM"
NAME_LEN = 12
FILE_ENTRY = 20  # name[12], offset, size
DIR_ENTRY = 16  # name[12], table offset
DATA_ALIGN = 2  # every data block starts on a 2-byte boundary; the gap is one zero byte
TABLE_FILL = b"!"  # the bytes between the last directory table and the first data block

LAYOUT_DEFAULT = Path(__file__).resolve().parents[2] / "config/jam/layout.tsv"


def u32(data, off):
    return struct.unpack_from("<I", data, off)[0]


def entry_name(data, off):
    raw = data[off : off + NAME_LEN]
    return raw.split(b"\0", 1)[0].decode("ascii")


class Dir:
    def __init__(self, path):
        self.path = path  # "" for the root, else "GAMEDATA/UI"
        self.files = []  # [name, offset, size]
        self.dirs = []  # [Dir]


def parse(data):
    """Parse the archive's directory tree; returns (root Dir, tables end offset)."""
    if data[:4] != MAGIC:
        sys.exit(f"error: not an LJAM archive (magic {data[:4]!r})")
    end = 0

    def table(off, path):
        nonlocal end
        d = Dir(path)
        n = u32(data, off)
        off += 4
        for _ in range(n):
            d.files.append([entry_name(data, off), u32(data, off + 12), u32(data, off + 16)])
            off += FILE_ENTRY
        n = u32(data, off)
        off += 4
        subs = []
        for _ in range(n):
            name = entry_name(data, off)
            subs.append((f"{path}/{name}" if path else name, u32(data, off + 12)))
            off += DIR_ENTRY
        end = max(end, off)
        d.dirs = [table(t, p) for p, t in subs]
        return d

    return table(4, ""), end


def walk(d):
    """Directories in table order (depth first, a directory's table before its children)."""
    yield d
    for s in d.dirs:
        yield from walk(s)


def entries(root):
    for d in walk(root):
        for name, off, size in d.files:
            yield (f"{d.path}/{name}" if d.path else name), off, size


def read_archive(path, rom_offset):
    data = Path(path).read_bytes()
    if rom_offset is not None:
        data = data[rom_offset:]
    root, _ = parse(data)
    end = max(off + size for _, off, size in entries(root))
    end += -end % DATA_ALIGN
    return data[:end], root


def build_layout(root):
    """Layout lines: `dir PATH` in table order, each followed by its `file NAME BLOB` lines.
    BLOB numbers the data blocks in archive order; entries sharing a block share the number."""
    keys = sorted({(off, size) for _, off, size in entries(root)})  # an empty file shares its offset
    blobs = {k: i for i, k in enumerate(keys)}
    out = ["# LJAM layout: tree order, data order (blob numbers) and shared blocks; tools/assets/ljam.py"]
    for d in walk(root):
        out.append(f"dir\t{d.path}")
        for name, off, size in d.files:
            out.append(f"file\t{name}\t{blobs[off, size]}")
    return "\n".join(out) + "\n"


def read_layout(path):
    """Returns [(dir path, [(name, blob)])] in table order."""
    dirs = []
    for line in Path(path).read_text().splitlines():
        if not line or line.startswith("#"):
            continue
        f = line.split("\t")
        if f[0] == "dir":
            dirs.append((f[1] if len(f) > 1 else "", []))
        elif f[0] == "file":
            dirs[-1][1].append((f[1], int(f[2])))
        else:
            sys.exit(f"error: bad layout line: {line!r}")
    return dirs


def pack(indir, layout):
    dirs = read_layout(layout)
    children = {p: [] for p, _ in dirs}
    for p, _ in dirs:
        if p:
            children[p.rpartition("/")[0]].append(p)

    # directory tables, in layout order
    table_off = {}
    off = 4
    for p, files in dirs:
        table_off[p] = off
        off += 4 + FILE_ENTRY * len(files) + 4 + DIR_ENTRY * len(children[p])
    tables_end = off

    # data blocks: the first entry naming a blob supplies its bytes; an entry that shares a
    # blob in the layout but whose file now differs (an edited copy) gets a block of its own
    # after the others
    blob_src = {}
    blob_data = {}
    entry_blob = {}
    split = {}  # (layout blob, bytes) -> the block of its own
    next_blob = max((b for _, files in dirs for _, b in files), default=-1) + 1
    for p, files in dirs:
        for name, blob in files:
            src = Path(indir) / p / name
            data = src.read_bytes()
            if blob in blob_src and blob_data[blob] != data:
                print(f"ljam: {src} differs from {blob_src[blob]}, which shares its data block in the"
                      " layout; stored separately", file=sys.stderr)
                if (blob, data) not in split:
                    split[blob, data] = next_blob
                    next_blob += 1
                blob = split[blob, data]
            blob_src.setdefault(blob, src)
            blob_data.setdefault(blob, data)
            entry_blob[p, name] = blob
    data_start = tables_end + (-tables_end % 0x10)
    blob_off = {}
    body = bytearray()
    for blob in sorted(blob_src):
        pos = data_start + len(body)
        blob_off[blob] = pos
        body += blob_data[blob]
        body += b"\0" * (-len(body) % DATA_ALIGN)
    blob_size = {b: len(d) for b, d in blob_data.items()}

    out = bytearray(MAGIC)
    for p, files in dirs:
        assert len(out) == table_off[p]
        out += struct.pack("<I", len(files))
        for name, _ in files:
            blob = entry_blob[p, name]
            out += name.encode("ascii").ljust(NAME_LEN, b"\0")
            out += struct.pack("<II", blob_off[blob], blob_size[blob])
        out += struct.pack("<I", len(children[p]))
        for c in children[p]:
            out += c.rpartition("/")[2].encode("ascii").ljust(NAME_LEN, b"\0")
            out += struct.pack("<I", table_off[c])
    out += TABLE_FILL * (data_start - len(out))
    out += body
    return bytes(out)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    for name in ("list", "extract", "layout"):
        p = sub.add_parser(name)
        p.add_argument("archive")
        p.add_argument("--rom-offset", type=lambda s: int(s, 0), help="read the archive from a ROM at this offset")
        if name == "extract":
            p.add_argument("outdir")
            p.add_argument("--layout", default=LAYOUT_DEFAULT, help="check the archive against this layout")
        if name == "layout":
            p.add_argument("out")
    p = sub.add_parser("pack")
    p.add_argument("indir")
    p.add_argument("out")
    p.add_argument("--layout", default=LAYOUT_DEFAULT)
    p.add_argument("--expect", help="fail unless the result equals this file")
    a = ap.parse_args()

    if a.cmd == "pack":
        data = pack(a.indir, a.layout)
        Path(a.out).parent.mkdir(parents=True, exist_ok=True)
        Path(a.out).write_bytes(data)
        if a.expect and Path(a.expect).read_bytes() != data:
            sys.exit(f"error: {a.out} differs from {a.expect}")
        return

    data, root = read_archive(a.archive, a.rom_offset)
    if a.cmd == "list":
        for path, off, size in entries(root):
            print(f"{off:08X}\t{size}\t{path}")
    elif a.cmd == "layout":
        Path(a.out).parent.mkdir(parents=True, exist_ok=True)
        Path(a.out).write_text(build_layout(root))
    elif a.cmd == "extract":
        layout = Path(a.layout)
        if layout.exists() and layout.read_text() != build_layout(root):
            sys.exit(f"error: the archive's tree differs from {layout} (regenerate it with `ljam.py layout`)")
        out = Path(a.outdir)
        n = 0
        for path, off, size in entries(root):
            dest = out / path
            dest.parent.mkdir(parents=True, exist_ok=True)
            blob = data[off : off + size]
            if not dest.exists() or dest.read_bytes() != blob:
                dest.write_bytes(blob)
            n += 1
        print(f"ljam: {n} files in {out}/")


if __name__ == "__main__":
    main()
