"""Collision and culling data: BVB bounding volumes, BBB per-bone boxes, BDB BSP trees, as JSON
plus a debug .glb each. Readers: tools/assets/_model.py; formats: research/assets/models.md.

- BVB (`GolBoundingVolume::load`, src/seg2/gol_bounding_volume.cpp; `TrackObjManager::
  acquireBoundingVolume` for a track object with part bit 0x200, the track's COLLIDE.BVB): a
  triangle mesh with a material per face and a BSP of its faces (each node's plane passes
  through its first face's first vertex). The .glb has the mesh, one primitive per material
  (the materials are MDB names; a hit reports the face's material, `rayTest`), in world units.
- BBB (`Bbb_Read`, src/seg2/bbb_reader.cpp; `TrackObjManager::acquireSkeleton` when the
  object description has flag 0x400): one box (min, max) per skeleton bone, in the bone's
  space (`WorldObject::collideParts`). The .glb has the skeleton in its bind pose with a box
  under each bone, scaled like the model set.
- BDB (`BspTree::load`, src/seg2/bsp_tree.cpp; `TrackObjManager::acquireBdb`, a track's world
  model with `GolBspModelEntity`): split planes, leaves that each draw a run of the model's
  command words (`N64Model::buildNodeDisplayList`), leaf bounding boxes and visible-leaf lists.
  The .glb has the stem's GDB cut into one mesh per leaf, and each leaf's box as lines.

Writes `<dir>/<FILE>.json` and `<dir>/<FILE>.glb` per file, and index.tsv.

Rebuild (`tools/assets/rebuild.py volumes`): the JSON holds everything the file does
(_model.write_bvb/write_bbb/write_bdb say which fields count); all 72 are byte-identical. The
.glb files are for viewing only: a BVB's BSP and a BDB's leaf runs do not follow from a mesh.
"""
from __future__ import annotations

import colorsys
import json
from dataclasses import asdict, replace
from pathlib import Path

import jamfs
import _glb
import _model as M
import models
from _gamedata import dumps, same_json
from extract import Result

KIND = "volumes"
ORDER = 31
DOC = "volumes/GAMEDATA/.../<FILE>.json + .glb per BVB, BBB and BDB (collision, part boxes, BSP), index.tsv"


def _colour(i: int, n: int) -> list:
    r, g, b = colorsys.hsv_to_rgb((i * 0.618) % 1.0, 0.6, 0.9)
    return [r, g, b, 1.0]


def _flat_material(g: _glb.Glb, name: str, i: int, n: int, extras: dict | None = None) -> int:
    return g.once(("flat", name), lambda: g.add("materials", {
        "name": name, "pbrMetallicRoughness": {"baseColorFactor": _colour(i, n), "metallicFactor": 0.0,
                                               "roughnessFactor": 1.0}, "doubleSided": True,
        **({"extras": extras} if extras else {})}))


def _box_lines(lo, hi) -> tuple:
    pts = [[(hi if i & 1 else lo)[0], (hi if i & 2 else lo)[1], (hi if i & 4 else lo)[2]] for i in range(8)]
    idx = []
    for a in range(8):
        for bit in (1, 2, 4):
            if not a & bit:
                idx += [a, a | bit]
    return pts, idx


def _box_tris(lo, hi) -> tuple:
    pts = [[(hi if i & 1 else lo)[0], (hi if i & 2 else lo)[1], (hi if i & 4 else lo)[2]] for i in range(8)]
    quads = [(0, 2, 3, 1), (4, 5, 7, 6), (0, 1, 5, 4), (2, 6, 7, 3), (0, 4, 6, 2), (1, 3, 7, 5)]
    idx = []
    for a, b, c, d in quads:
        idx += [a, b, c, a, c, d]
    return pts, idx


def _prim(g, pts, idx, mode, material=None) -> dict:
    p = {"attributes": {"POSITION": g.accessor(pts, "VEC3", target=_glb.ARRAY_BUFFER, minmax=True)},
         "indices": g.accessor(idx, "SCALAR", _glb.U16 if len(pts) < 65536 else _glb.U32,
                               _glb.ELEMENT_ARRAY_BUFFER), "mode": mode}
    if material is not None:
        p["material"] = material
    return p


# ---------------------------------------------------------------- BVB
def convert_bvb(path: str, notes: list) -> tuple:
    b = M.read_bvb(jamfs.read(path))
    d, _, f = path.rpartition("/")
    stem = f.rpartition(".")[0]
    g = _glb.Glb()
    root = g.node(f, root=True, rotation=_glb.Z_UP_TO_Y_UP)
    prims = []
    mats_json = []
    for mi, name in enumerate(b.materials):
        found = models.resolve_material(name, d, stem)
        if found is None:
            notes.append(f"material {name!r} not in any MDB (the game asserts)")
        mats_json.append({"name": name, "mdb": found[0] if found else None})
        faces = [fc for fc in b.faces if fc[3] == mi]
        if not faces:
            continue
        remap = {}
        pts = []
        idx = []
        for fc in faces:
            for v in fc[:3]:
                if v not in remap:
                    remap[v] = len(pts)
                    pts.append(list(b.vertices[v]))
                idx.append(remap[v])
        prims.append(_prim(g, pts, idx, _glb.TRIANGLES,
                           _flat_material(g, name, mi, len(b.materials), {"mdb": found[0] if found else None})))
    if prims:
        g.node(f"{f}.mesh", parent=root, mesh=g.add("meshes", {"name": f, "primitives": prims}))
    leaves = {"solid": 0, "empty": 0}
    for nd in b.nodes:
        for c in nd.children:
            if c == 0xFFFF:
                leaves["solid"] += 1
            elif c == 0xFFFE:
                leaves["empty"] += 1

    def child(c):
        return {0xFFFF: "solid", 0xFFFE: "empty"}.get(c, c)
    info = {"file": path, "materials": mats_json, "vertices": [list(v) for v in b.vertices],
            "faces": [list(fc) for fc in b.faces],
            "nodeForm": {0x8B: "float", 0x8E: "fixed"}.get(b.node_form),
            "nodes": [{"front": child(nd.children[0]), "back": child(nd.children[1]), "normal": list(nd.normal),
                       "faceStart": nd.face_start, "faceCount": nd.face_count,
                       **({"d": nd.d} if nd.d is not None else {})} for nd in b.nodes],
            "leaves": leaves}
    return g.bytes(), info, (len(b.vertices), len(b.faces), len(b.nodes), len(b.materials))


# ---------------------------------------------------------------- BBB
def convert_bbb(path: str, notes: list) -> tuple:
    boxes = M.read_bbb(jamfs.read(path))
    d, _, f = path.rpartition("/")
    stem = f.rpartition(".")[0]
    g = _glb.Glb()
    root = g.node(f, root=True, rotation=_glb.Z_UP_TO_Y_UP)
    sdb = jamfs.find(f"{d}/{stem}.SDB")
    gdb = jamfs.find(f"{d}/{stem}.GDB")
    bones = M.read_sdb(jamfs.read(sdb)) if sdb else None
    scale = 1.0
    if gdb:
        m = M.read_gdb(jamfs.read(gdb))
        if m.has_scale:
            scale = m.scale
    mroot = g.node(f"{stem}.model", parent=root, scale=[scale] * 3 if scale != 1.0 else None)
    if bones is None:
        notes.append("no SDB of the same stem: boxes not placed")
        parents = [mroot] * len(boxes)
        names = [f"box{i}" for i in range(len(boxes))]
    else:
        if len(bones) != len(boxes):
            notes.append(f"{len(boxes)} boxes for {len(bones)} bones (the game reads one per bone)")
        parents = models.add_skeleton(g, bones, mroot)
        names = [b.name for b in bones]
    for i, (lo, hi) in enumerate(boxes):
        if i >= len(parents):
            break
        pts, idx = _box_tris(lo, hi)
        mesh = g.add("meshes", {"name": f"{names[i]}.box",
                                "primitives": [_prim(g, pts, idx, _glb.TRIANGLES,
                                                     _flat_material(g, "box", 0, 1))]})
        g.node(f"{names[i]}.box", parent=parents[i], mesh=mesh)
    info = {"file": path, "skeleton": sdb, "model": gdb, "scale": scale,
            "boxes": [{"bone": names[i] if i < len(names) else None, "min": list(lo), "max": list(hi)}
                      for i, (lo, hi) in enumerate(boxes)]}
    return g.bytes(), info, (len(boxes), len(bones) if bones else 0)


# ---------------------------------------------------------------- BDB
def convert_bdb(path: str, notes: list) -> tuple:
    b = M.read_bdb(jamfs.read(path))
    d, _, f = path.rpartition("/")
    stem = f.rpartition(".")[0]
    g = _glb.Glb()
    root = g.node(f, root=True, rotation=_glb.Z_UP_TO_Y_UP)
    gdb = jamfs.find(f"{d}/{stem}.GDB")
    model = M.read_gdb(jamfs.read(gdb)) if gdb else None
    scale = model.scale if model is not None and model.has_scale else 1.0
    mroot = g.node(f"{stem}.model", parent=root, scale=[scale] * 3 if scale != 1.0 else None)
    leaves = [i for i, n in enumerate(b.nodes) if n.leaf]
    covered = [0] * (len(model.commands) if model else 0)
    for li, i in enumerate(leaves):
        n = b.nodes[i]
        lnode = g.node(f"leaf{i}", parent=mroot, extras={"first": n.first, "count": n.count, "bound": n.bound})
        if model is not None:
            if n.first + n.count > len(model.commands):
                notes.append(f"leaf {i}: commands {n.first}+{n.count} past {len(model.commands)}")
                continue
            for k in range(n.first, n.first + n.count):
                covered[k] += 1
            # the material in effect: the last selected before the run (the context keeps it)
            pre = [w for w in model.commands[:n.first] if w & 0x70000000 == 0x40000000][-1:]
            sub = replace(model, commands=pre + model.commands[n.first:n.first + n.count])
            st = models.add_mesh(g, sub, None, f"leaf{i}.mesh", d, stem, lnode, None, mroot, notes)
        if 0 <= n.bound < len(b.bounds):
            lo, hi = b.bounds[n.bound]
            pts, idx = _box_lines(lo, hi)
            mesh = g.add("meshes", {"name": f"leaf{i}.bound", "primitives": [
                _prim(g, pts, idx, _glb.LINES, _flat_material(g, "bound", li, len(leaves)))]})
            g.node(f"leaf{i}.bound", parent=lnode, mesh=mesh)
    if model is None:
        notes.append("no GDB of the same stem: leaves without geometry")
    info = {"file": path, "model": gdb, "root": b.root,
            "nodes": [{k: v for k, v in asdict(n).items()
                       if (k in ("leaf", "parent")) or (k in ("front", "back", "plane")) != n.leaf}
                      for n in b.nodes],
            "bounds": [{"min": list(lo), "max": list(hi)} for lo, hi in b.bounds],
            "visibleLeaves": b.vis}
    if model is not None:
        info["commandsDrawn"] = {"once": covered.count(1), "never": covered.count(0),
                                 "more": sum(1 for c in covered if c > 1), "total": len(covered)}
    return g.bytes(), info, (len(b.nodes), len(leaves), len(b.bounds), len(b.vis))


CONVERT = {"BVB": convert_bvb, "BBB": convert_bbb, "BDB": convert_bdb}
COLUMNS = {"BVB": "vertices,faces,nodes,materials", "BBB": "boxes,bones", "BDB": "nodes,leaves,bounds,visible"}


WRITERS = {"BVB": M.write_bvb, "BBB": M.write_bbb, "BDB": M.write_bdb}


def _document(path: str) -> tuple:
    """(glb bytes, the JSON document, the index counts, notes) of one file."""
    notes = []
    data, info, counts = CONVERT[jamfs.ext(path)](path, notes)
    info["notes"] = notes
    return data, info, counts, notes


def rebuild(src: Path, every: bool) -> tuple:
    """BVB, BBB and BDB files from `src/<archive path>.json`: those whose JSON differs from the
    archive file's conversion (every=True: all). The .glb files are for viewing."""
    r = Result()
    files = {}
    paths = jamfs.by_ext(*WRITERS)
    for path in paths:
        f = src / f"{path}.json"
        if not f.exists():
            continue
        try:
            if every or not same_json(f, _document(path)[1]):
                files[path] = WRITERS[jamfs.ext(path)](json.loads(f.read_text()))
        except (M.FormatError, KeyError, TypeError, ValueError) as e:
            r.problems.append(f"{path}: {type(e).__name__}: {e}")
    r.summary = f"{len(paths)} BVB/BBB/BDB files"
    return r, files


def extract(out: Path) -> Result:
    r = Result()
    rows = ["file\text\tcounts\tvalues"]
    n = 0
    for path in jamfs.by_ext(*CONVERT):
        ext = jamfs.ext(path)
        try:
            data, info, counts, notes = _document(path)
            _glb.check(data)
        except Exception as e:  # noqa: BLE001 - every failure is reported
            r.problems.append(f"{path}: {type(e).__name__}: {e}")
            continue
        r.problems += [f"{path}: {m}" for m in notes]
        dest = out / f"{path}.glb"
        dest.parent.mkdir(parents=True, exist_ok=True)
        dest.write_bytes(data)
        (out / f"{path}.json").write_text(dumps(info) + "\n")
        rows.append(f"{path}\t{ext}\t{COLUMNS[ext]}\t{','.join(map(str, counts))}")
        n += 1
    (out / "index.tsv").write_text("\n".join(rows) + "\n")
    r.summary = f"{n} files"
    return r
