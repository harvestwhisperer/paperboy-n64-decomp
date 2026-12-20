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
(_model.write_bvb/write_bbb/write_bdb say which fields count); all 72 are byte-identical. A BVB
also comes from its .glb (`read_bvb_glb`: the mesh and its materials). When its faces or vertices
changed, in either form, the nodes are built anew (_bsp.collision_tree), unless the JSON's were
edited too. The .glb files of BBB and BDB are for viewing only; a track's BDB follows its model's
.glb (models).
"""
from __future__ import annotations

import colorsys
import json
import math
from dataclasses import asdict, replace
from pathlib import Path

import jamfs
import _glb
import _model as M
import models
from _gamedata import dumps, round_f32, same_json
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
        remap, seen = {}, {}
        pts = []
        idx = []
        for fc in faces:
            # the second face of three vertices (a two-sided one) gets its own: Blender drops a
            # face whose vertices another has
            n = seen[k] = seen.get(k := frozenset(fc[:3]), -1) + 1
            for v in fc[:3]:
                if (v, n) not in remap:
                    remap[v, n] = len(pts)
                    pts.append(list(b.vertices[v]))
                idx.append(remap[v, n])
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


NEAR = 2e-3      # world units an editor's rounding may move a collision vertex


def read_bvb_glb(data: bytes, info: dict) -> dict:
    """The BVB's JSON with the mesh of an edited .glb: `info` itself when the .glb has the same
    triangles (NEAR apart at most). Kept vertices and faces keep their numbers; materials go by
    name and must be in an MDB."""
    doc = _glb.Doc(data)
    path = info["file"]
    d, _, f = path.rpartition("/")
    root = doc.find(f)
    to_game = _glb.mat_inv(doc.world(root) if root is not None else _glb.trs((0, 0, 0), _glb.Z_UP_TO_Y_UP))
    vertices = [list(v) for v in info["vertices"]]
    first: dict = {}                       # a place's first vertex
    same_place = [first.setdefault(tuple(v), i) for i, v in enumerate(vertices)]
    grid: dict = {}

    def cell(p):
        return tuple(math.floor(x / (4 * NEAR)) for x in p)

    for p, i in first.items():
        grid.setdefault(cell(p), []).append(i)

    def vertex(p) -> int:
        c = cell(p)
        near = [(math.dist(p, vertices[i]), i) for dx in (-1, 0, 1) for dy in (-1, 0, 1) for dz in (-1, 0, 1)
                for i in grid.get((c[0] + dx, c[1] + dy, c[2] + dz), ())]
        if near and min(near)[0] <= NEAR:
            return min(near)[1]
        vertices.append([round_f32(x) for x in p])
        grid.setdefault(c, []).append(len(vertices) - 1)
        return len(vertices) - 1

    materials = [m["name"] for m in info["materials"]]

    def material(p) -> int:
        if "material" not in p:
            raise M.FormatError("a face without a material")
        name = I.plain(doc.j["materials"][p["material"]].get("name", ""))[:8]
        names = [m.upper()[:8] for m in materials]
        if name.upper() in names:
            return names.index(name.upper())
        if models.resolve_material(name, d, f.rpartition(".")[0]) is None:
            raise M.FormatError(f"material {name!r} is in no MDB: add it to one first")
        materials.append(name)
        return len(materials) - 1

    import _import_glb as I
    faces = []
    for n, node in enumerate(doc.nodes):
        if "mesh" not in node:
            continue
        m = _glb.mat_mul(to_game, doc.world(n))
        for p in doc.j["meshes"][node["mesh"]]["primitives"]:
            if p.get("mode", _glb.TRIANGLES) != _glb.TRIANGLES:
                raise M.FormatError(f"mesh {node.get('name')}: only triangles")
            points = [vertex(_glb.mat_apply(m, v)) for v in doc.values(p["attributes"]["POSITION"])]
            idx = [r[0] for r in doc.values(p["indices"])] if "indices" in p else range(len(points))
            corners = [points[i] for i in idx]
            mat = material(p)
            faces += [[*corners[i:i + 3], mat] for i in range(0, len(corners) - 2, 3)]

    def key(fc):
        v = [same_place[i] if i < len(same_place) else i for i in fc[:3]]
        # two materials of one name are the same MDB entry
        return materials.index(materials[fc[3]]), min(tuple(v[k:] + v[:k]) for k in range(3))

    left: dict = {}
    for i, fc in enumerate(info["faces"]):
        left.setdefault(key(fc), []).append(i)
    kept, new = [], []
    for fc in faces:
        if left.get(key(fc)):
            kept.append(left[key(fc)].pop(0))
        else:
            new.append(fc)
    gone = [i for v in left.values() for i in v if len(set(key(info["faces"][i])[1])) == 3]
    if not new and not gone:
        return info
    faces = [list(info["faces"][i]) for i in sorted(kept)] + new
    if not faces:
        raise M.FormatError("no triangles")
    used = {v: k for k, v in enumerate(sorted({v for fc in faces for v in fc[:3]}))}
    known = {m["name"]: m for m in info["materials"]}
    return {**info, "materials": [known.get(m, {"name": m}) for m in materials], "vertices": [vertices[v] for v in used],
            "faces": [[used[v] for v in fc[:3]] + [fc[3]] for fc in faces]}


def new_nodes(j: dict) -> dict:
    """The BVB's JSON with nodes built from its faces (which it reorders)."""
    import _bsp
    faces, nodes = _bsp.collision_tree(j["vertices"], j["faces"])
    if j["nodeForm"] == "float":
        for n in nodes:
            v = j["vertices"][faces[n["faceStart"]][0]]
            n["d"] = round_f32(-sum(a * b for a, b in zip(n["normal"], v)))
    return {**j, "faces": faces, "nodes": nodes}


def _rebuild_bvb(path: str, src: Path, every: bool) -> tuple:
    """(the file's bytes or None when nothing changed, notes)."""
    glb, fresh = _document(path)[:2]
    edited, forms = fresh, []
    jpath, gpath = src / f"{path}.json", src / f"{path}.glb"
    if jpath.exists() and not same_json(jpath, fresh):
        edited = json.loads(jpath.read_text())
        forms.append("json")
    if gpath.exists() and (data := gpath.read_bytes()) != glb:
        if (from_glb := read_bvb_glb(data, fresh)) is not fresh:
            edited = from_glb
            forms.append("glb")
    elif every and gpath.exists() and read_bvb_glb(glb, fresh) is not fresh:
        raise M.FormatError("the unedited .glb reads as changed")
    if len(forms) == 2:
        raise M.FormatError("edited in the .json and in the .glb: undo one")
    if not forms:
        return (M.write_bvb(fresh) if every else None), []
    notes = []
    if any(edited[k] != fresh[k] for k in ("vertices", "faces")) and edited["nodes"] == fresh["nodes"]:
        edited = new_nodes(edited)
        notes.append(f"{path}: {len(edited['faces'])} faces, collision tree built anew: {len(edited['nodes'])} "
                     f"nodes (was {len(fresh['nodes'])})")
    return M.write_bvb(edited), notes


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
    info = {"file": path, "model": gdb, **bdb_json(b)}
    if model is not None:
        info["commandsDrawn"] = {"once": covered.count(1), "never": covered.count(0),
                                 "more": sum(1 for c in covered if c > 1), "total": len(covered)}
    return g.bytes(), info, (len(b.nodes), len(leaves), len(b.bounds), len(b.vis))


def bdb_json(b: M.Bdb) -> dict:
    """The fields of the BDB's JSON that `_model.write_bdb` reads, and the root."""
    return {"root": b.root,
            "nodes": [{k: v for k, v in asdict(n).items()
                       if (k in ("leaf", "parent")) or (k in ("front", "back", "plane")) != n.leaf}
                      for n in b.nodes],
            "bounds": [{"min": list(lo), "max": list(hi)} for lo, hi in b.bounds],
            "visibleLeaves": b.vis}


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
    """BVB, BBB and BDB files from `src/<archive path>.json`, and BVB files from their .glb: those
    that differ from the archive file's conversion (every=True: all, from the JSON)."""
    r = Result()
    files = {}
    paths = jamfs.by_ext(*WRITERS)
    for path in paths:
        f = src / f"{path}.json"
        try:
            if jamfs.ext(path) == "BVB":
                data, notes = _rebuild_bvb(path, src, every)
                for n in notes:
                    print(f"  volumes: {n}")
                if data is not None and (f.exists() or not every):
                    files[path] = data
                continue
            if not f.exists():
                continue
            if every or not same_json(f, _document(path)[1]):
                files[path] = WRITERS[jamfs.ext(path)](json.loads(f.read_text()))
        except (M.FormatError, _glb.GlbError, KeyError, TypeError, ValueError, IndexError) as e:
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
