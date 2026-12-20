"""An edited model set's .glb back to the game's data: the reverse of `models.convert_set`.

`read_set(data, directory, stem, info, files)` takes the .glb apart by node name (`<STEM>.model`
and the bones and meshes below it, `<STEM>.odb` and its records, the animations
`[<AS_state>/]<name>`) and returns the parts of the set's JSON (`info`, models.convert_set's) that
the .glb changes: `model` (GDB), `skeleton` (SDB), `animations` (ADB), `odb` (ODB). What an editor
leaves alone, or only rounds, keeps the JSON's numbers:
- mesh: compared as triangles of stored vertices (the s16 position in the bone's space, s10.5 st,
  colour, bone) and materials (`match_triangles`). A changed mesh is built anew (`build_mesh`): the
  original exporter's vertex batching is not recovered, so the commands differ from its but draw
  the same. A track's (one with a .BDB) is built leaf by leaf with its BSP tree (_bsp.world_model);
- skeleton: a bone within BONE_TOL of the JSON's keeps its numbers. Bones keep their order (tracks,
  boxes and commands count them); new ones go last;
- animations: compared as curves (`_same_curve`), since Blender samples them at its own frame
  rate; a changed track's keys go to whole frames, without those interpolation gives anyway
  (`_whole_frames`), and without the ones `models.wrapped_keys` adds to close a loop. An animation
  missing from the .glb keeps the JSON's (the game finds animations by their position);
- records: position and orientation; `value` from the node's extras.
Everything else (frame counts, speed, bounds, animation states) is edited in the JSON.
"""
from __future__ import annotations

import math
import re
from bisect import bisect_left, bisect_right
from operator import itemgetter

import _glb
import _model as M
import jamfs
from _gamedata import round_f32

SLOTS = 32          # the RSP vertex buffer the commands fill
MAX_RUN = 255       # triangles per command (readCommands: < 0x100)
TOL = 2e-4          # relative: what an editor's f32 matrices leave of an unchanged number
BONE_TOL = 5e-3     # the same for bones, which Blender keeps as head, tail and roll (worst for
                    # bones along its -y); relative to the skeleton's longest offset
DENSE = 0.05        # seconds: keys closer than this sample a curve (an export at 24 fps or more)


class ImportFailed(Exception):
    """The .glb holds something the game's formats cannot."""


def plain(name: str) -> str:
    """A name without the .001 Blender adds to a second object, material or action of one name."""
    return re.sub(r"\.\d{3}$", "", name)


def _near(a, b, tol=TOL) -> bool:
    size = max([1.0] + [abs(x) for x in b])
    return len(a) == len(b) and all(abs(x - y) <= tol * size for x, y in zip(a, b))


def _same_rotation(q, r, tol=TOL) -> bool:
    """Unit quaternions for the same rotation (either sign)."""
    return _near(q, r, tol) or _near([-x for x in q], r, tol)


def _dec(v) -> list:
    return [round_f32(float(x)) for x in v]


# ---------------------------------------------------------------- mesh
def stored_triangles(m: M.Model, bones: int | None) -> list:
    """[(material index or None, three corners)] as the model draws them; a corner is the
    vertex the game stores: ((x, y, z), (s, t), (r, g, b, a), bone)."""
    out = []
    for d in M.model_draws(m, bones):
        corners = [(m.vertices[v].pos, m.vertices[v].st, m.vertices[v].color, b) for v, b in d.corners]
        out += [(d.material, tuple(corners[i:i + 3])) for i in range(0, len(corners), 3)]
    return out


def triangle_set(tris: list) -> list:
    """The triangles in a form that compares equal whatever their order and first corner."""
    return sorted((-1 if m is None else m, min(c[i:] + c[:i] for i in range(3))) for m, c in
                  ((m, tuple((p, st, col, -1 if b is None else b) for p, st, col, b in c)) for m, c in tris))


def _srgb8(c: int) -> float:
    """A stored colour level (linear) as Blender's 8-bit colour attributes keep it: sRGB."""
    c /= 255
    return 255 * (12.92 * c if c <= 0.0031308 else 1.055 * c ** (1 / 2.4) - 0.055)


_SRGB8 = [_srgb8(c) for c in range(256)]


def _corner_gap(a, b) -> float | None:
    """How far two corners at one place are apart (0: the same), None when they are two
    vertices: texture coordinates more than a rounding apart, or colours more than Blender's
    8-bit sRGB colours lose. `a` without a colour (_Set._lost_colours) or an alpha (Blender
    writes none for an opaque material) takes any."""
    uv = max(abs(x - y) for x, y in zip(a[1], b[1]))
    if a[2] is None:
        return uv + 2.0 if uv <= 1 else None
    rgb = max(abs(_SRGB8[x] - _SRGB8[y]) for x, y in zip(a[2], b[2]) if x is not None)
    return None if uv > 1 or rgb > 1.1 else uv + rgb


def degenerate(tri) -> bool:
    """A triangle with two corners at one place (editors drop them; they draw nothing)."""
    return len({(c[0], c[3]) for c in tri}) < 3


def match_triangles(new: list, old: list) -> tuple:
    """Pairs the .glb's triangles with the model's: (the index in `old` or None per new triangle,
    the indices in `old` without a partner). Partners have the material, the places and the
    order of corners in common, and texture coordinates and colours but for an editor's rounding."""
    def key(t):
        return t[0], tuple(sorted((p, -1 if b is None else b) for p, _, _, b in t[1]))

    at: dict = {}
    for i, t in enumerate(old):
        at.setdefault(key(t), []).append(i)
    pairs = []
    for n, t in enumerate(new):
        for i in at.get(key(t), ()):
            gaps = []
            for r in range(3):
                turned = old[i][1][r:] + old[i][1][:r]
                if all(a[0] == b[0] and a[3] == b[3] for a, b in zip(t[1], turned)):
                    g = [_corner_gap(a, b) for a, b in zip(t[1], turned)]
                    if None not in g:
                        gaps.append(sum(g))
            if gaps:
                pairs.append((min(gaps), n, i))
    partner, taken = [None] * len(new), set()
    for _, n, i in sorted(pairs):
        if partner[n] is None and i not in taken:
            partner[n] = i
            taken.add(i)
    return partner, [i for i in range(len(old)) if i not in taken]


def settle(new: list, old: list, partner: list) -> list:
    """The new triangles with the model's own numbers: a partner's, and for the corners of the
    others those of a vertex of the model at the same place that differs by rounding only."""
    at: dict = {}
    for _, corners in old:
        for c in corners:
            at.setdefault((c[0], c[3]), {})[c] = None

    def corner(c):
        near = [(g, v) for v in at.get((c[0], c[3]), ()) if (g := _corner_gap(c, v)) is not None]
        if near:
            return min(near)[1]
        return c[0], c[1], tuple(255 if x is None else x for x in c[2] or (255,) * 4), c[3]

    return [old[p] if p is not None else (m, tuple(corner(c) for c in cs)) for (m, cs), p in zip(new, partner)]


def _uv_written(st: int) -> float:
    """A number the game turns into the texture coordinate `st`, (s16)(f * 127 * 32): the
    exporter's 1/4096 steps where they reach."""
    k = math.ceil(abs(st) * 4096 / 4064)
    f = math.copysign(k / 4096 if k < 0x8000 else (abs(st) + 0.5) / 4064, st)
    if M.s16(M.F32(f) * M.F127 * M.F32X) != st:
        raise ImportFailed(f"texture coordinate {st}")
    return round_f32(f)


def build_mesh(tris: list) -> tuple:
    """(vertices as written, faces, commands) drawing the triangles: in the materials' order, each
    batch of vertices loaded from slot 0 (one load per bone), then its triangles. Triangles are
    taken by how few vertices they add to the batch."""
    vertices, faces, commands = [], [], []
    bone_now = None
    start = 0
    while start < len(tris):
        mat = tris[start][0]
        end = start
        while end < len(tris) and tris[end][0] == mat:
            end += 1
        group = [c for _, c in tris[start:end]]
        start = end
        if mat is not None:
            commands.append(["Material", mat])
        elif commands:
            raise ImportFailed("triangles without a material after ones with a material")
        using: dict = {}
        for i, c in enumerate(group):
            for v in c:
                using.setdefault(v, set()).add(i)
        left = dict.fromkeys(range(len(group)))
        while left:
            batch, chosen, near = {}, [], {}
            while left and len(chosen) < MAX_RUN:
                # the triangle that adds the fewest vertices; the first left when none is near
                pick = min(near, key=lambda i: (near[i], i)) if near else next(iter(left))
                new = [v for v in dict.fromkeys(group[pick]) if v not in batch]
                if len(batch) + len(new) > SLOTS:
                    break
                del left[pick]
                near.pop(pick, None)
                chosen.append(pick)
                for v in new:
                    batch[v] = None
                for v in new:
                    for i in using[v]:
                        if i in left:
                            near[i] = sum(x not in batch for x in set(group[i]))
            order = sorted(batch, key=lambda v: -1 if v[3] is None else v[3])  # stable: by bone
            slots = {v: i for i, v in enumerate(order)}
            i = 0
            while i < len(order):
                bone = order[i][3]
                n = i
                while n < len(order) and order[n][3] == bone:
                    n += 1
                if bone != bone_now:
                    if bone is None:
                        raise ImportFailed("vertices bound to the model root beside ones bound to bones: "
                                           "the game draws them with the last bone; bind them to a bone")
                    commands.append(["Bone", bone])
                    bone_now = bone
                commands.append(["LoadVertices", i, len(vertices), n - i])
                vertices += [[float(x) for x in pos] + [_uv_written(s) for s in st] + list(col)
                             for pos, st, col, _ in order[i:n]]
                i = n
            commands.append(["Faces", len(faces), len(chosen)])
            faces += [[slots[v] for v in group[i]] for i in chosen]
    if len(vertices) > 0xFFFF or len(faces) > 0xFFFF:
        raise ImportFailed(f"{len(vertices)} vertices, {len(faces)} triangles: at most 65535")
    return vertices, faces, commands


class _Set:
    def __init__(self, data: bytes, stem: str, info: dict):
        self.doc = _glb.Doc(data)
        self.stem = stem
        self.info = info
        self.model = self.doc.find(f"{stem}.model")
        if self.model is None:
            raise ImportFailed(f"no node named {stem}.model")
        self.to_model = _glb.mat_inv(self.doc.world(self.model))
        self.bones = self._bones()           # node -> bone index
        self.node_of = {b: n for n, b in self.bones.items()}
        self.bdb = None                      # the track's BSP tree, when the mesh changed it
        self.notes: list = []

    # -------------------------------------------------------- skeleton
    def _bones(self) -> dict:
        if "skeleton" not in self.info:
            return {}
        names = {b["name"]: i for i, b in enumerate(self.info["skeleton"])}
        joints = {j for s in self.doc.j.get("skins", []) for j in s["joints"]}
        out, new = {}, []
        for n in self.doc.under(self.model):
            node = self.doc.nodes[n]
            if "mesh" in node or "camera" in node:
                continue
            i = names.get(node.get("name"))
            if i is None or i in out.values():
                # with a skin, only its joints are bones (not Blender's armature object)
                if not joints or n in joints:
                    new.append(n)
            else:
                out[n] = i
        if len(out) != len(names):
            gone = sorted(set(names) - {self.doc.nodes[n]["name"] for n in out})
            raise ImportFailed(f"bones missing from the .glb: {', '.join(gone)}")
        for n in new:
            if len(self.doc.nodes[n].get("name", "")) not in range(1, 9):
                raise ImportFailed(f"new bone {self.doc.nodes[n].get('name')!r}: names have 1 to 8 characters")
            out[n] = len(out)
        return out

    def _parent_bone(self, n: int) -> int | None:
        """The nearest node above that is a bone."""
        while n in self.doc.parent:
            n = self.doc.parent[n]
            if n in self.bones:
                return n
        return None

    def _above(self, n: int) -> list:
        """The matrix from a bone node's glTF parent to its parent bone (or the model)."""
        up = self._parent_bone(n)
        inv = self.to_model if up is None else _glb.mat_inv(self.doc.world(up))
        return _glb.mat_mul(inv, self.doc.world(self.doc.parent[n]))

    def _size(self) -> float:
        """The length of the skeleton's longest bone offset: what the bones' rounding is relative to."""
        return max([1.0] + [abs(x) for b in self.info["skeleton"] for x in b["position"]])

    def skeleton(self) -> list:
        import models
        out = []
        size = self._size()
        # without a skin the bones are plain nodes, and an editor writes an animated node as it
        # stands at the current frame: those keep the JSON's pose
        skinned = bool(self.doc.j.get("skins"))
        moving = set() if skinned else {(c["target"].get("node"), c["target"]["path"])
                                        for a in self.doc.j.get("animations", []) for c in a["channels"]}
        for i in range(len(self.bones)):
            n = self.node_of[i]
            m = _glb.mat_mul(self._above(n), self.doc.local(n))
            up = self._parent_bone(n)
            parent = None if up is None else self.bones[up]
            if parent is not None and parent >= i:
                raise ImportFailed(f"bone {self.doc.nodes[n]['name']}: its parent comes after it in the skeleton")
            pos = [m[r][3] for r in range(3)]
            rot = models.gltf_quat(models.mat3_quat(_glb.mat_rotation(m)))  # the conjugate, both ways
            new = {"name": self.doc.nodes[n]["name"], "parent": None if parent is None else out[parent]["name"],
                   "position": _dec(pos), "rotation": _dec(rot)}
            if i < len(self.info["skeleton"]):
                old = self.info["skeleton"][i]
                new["name"] = old["name"]
                if (n, "translation") in moving or \
                        all(abs(a - b) <= BONE_TOL * size for a, b in zip(pos, old["position"])):
                    new["position"] = old["position"]
                if (n, "rotation") in moving or \
                        _same_rotation(rot, _glb.quat_norm(old["rotation"]), 0.5 / 127):
                    new["rotation"] = old["rotation"]
                new["parent"] = old["parent"] if (old["parent"] or "")[:8] == (new["parent"] or "")[:8] \
                    else new["parent"]
            out.append(new)
        return out

    def _binds(self) -> list:
        """Each bone's place in the model, from the skeleton read back (so one the editor only
        rounded has the game's numbers)."""
        out, at = [], {}
        for b in self.skeleton():
            m = _glb.trs(b["position"], _glb.quat_norm([-x for x in b["rotation"][:3]] + [b["rotation"][3]]))
            out.append(m if b["parent"] is None else _glb.mat_mul(out[at[b["parent"][:8]]], m))
            at[b["name"][:8]] = len(out) - 1
        return out

    def _same_space(self, found: list) -> list | None:
        """One matrix from the mesh's space to the model's, from each joint's. Mostly only a
        change of axes, and of units when the scale went into the vertices: then exactly that,
        if any joint says so, else the median."""
        if not found:
            return None
        for k in (1.0, 1 / _glb.mat_scale(self.doc.world(self.model))):
            for m in found:
                turn = [[round(x / k) for x in r[:3]] for r in m[:3]]
                if all(abs(m[r][c] / k - turn[r][c]) < 1e-3 for r in range(3) for c in range(3)) and \
                        all(abs(r[3]) <= BONE_TOL * self._size() for r in m[:3]):
                    return [[k * x for x in r] + [0.0] for r in turn] + [[0, 0, 0, 1]]
        return [[sorted(m[r][c] for m in found)[len(found) // 2] for c in range(4)] for r in range(4)]

    # -------------------------------------------------------- mesh
    def triangles(self, materials: list, skinned: bool) -> list:
        """[(material index, corners)] of every mesh but those below the records' node (an object
        added in an editor need not be below the model node); a material not in the list is
        appended to it."""
        doc = self.doc
        out = []
        records = doc.find(f"{self.stem}.odb")
        apart = set() if records is None else {records, *doc.under(records)}
        for n, node in enumerate(doc.nodes):
            if "mesh" not in node or n in apart:
                continue
            for p in doc.j["meshes"][node["mesh"]]["primitives"]:
                if p.get("mode", _glb.TRIANGLES) != _glb.TRIANGLES:
                    raise ImportFailed(f"mesh {node.get('name')}: only triangles")
                out += self._primitive(n, p, materials, skinned)
        return out

    def _material(self, p: dict, materials: list) -> int | None:
        if "material" not in p:
            return None
        name = plain(self.doc.j["materials"][p["material"]].get("name", ""))
        keys = [m.upper()[:8] for m in materials]
        if name.upper()[:8] in keys:
            return keys.index(name.upper()[:8])
        import models
        if name == "DefaultMaterial":  # Blender's for triangles without one
            return None
        if models.resolve_material(name, self.info["directory"], self.stem) is None:
            raise ImportFailed(f"material {name!r} is in no MDB: add it to one first")
        materials.append(name[:8])
        return len(materials) - 1

    def _lost_colours(self, n: int) -> bool:
        """Can white be a colour Blender left out? Its exporter writes plain white for some
        materials' triangles of a mesh that has both opaque and blended materials."""
        mats = self.doc.j.get("materials", [])
        modes = {mats[p["material"]].get("alphaMode", "OPAQUE") if "material" in p else "OPAQUE"
                 for p in self.doc.j["meshes"][self.doc.nodes[n]["mesh"]]["primitives"]}
        return len(modes) > 1

    def _primitive(self, n: int, p: dict, materials: list, skinned: bool) -> list:
        doc = self.doc
        node = doc.nodes[n]
        at = p["attributes"]
        pos = doc.values(at["POSITION"])
        if "skin" in node and "JOINTS_0" in at:
            skin = doc.j["skins"][node["skin"]]
            ibm = [[[m[c * 4 + r] for c in range(4)] for r in range(4)]
                   for m in doc.values(skin["inverseBindMatrices"])]
            weights = doc.values(at["WEIGHTS_0"])
            which = [j[max(range(4), key=lambda k: w[k])] for j, w in zip(doc.values(at["JOINTS_0"]), weights)]
            mats = {}
            binds = self._binds()
            # from the mesh's space to the model's: the same for every joint, but for the
            # rounding of an editor's bones
            whole = [_glb.mat_mul(binds[self.bones[jn]], ibm[j]) for j, jn in enumerate(skin["joints"])
                     if jn in self.bones]
            whole = self._same_space(whole)
            for j in set(which):
                jn = skin["joints"][j]
                if jn in self.bones:
                    mats[j] = (self.bones[jn], _glb.mat_mul(_glb.mat_inv(binds[self.bones[jn]]), whole))
                elif jn == self.model:
                    mats[j] = (None, ibm[j])
                else:
                    raise ImportFailed(f"joint {doc.nodes[jn].get('name')!r} is not a bone")
        else:
            up = self._parent_bone(n) if skinned else None
            inv = self.to_model if up is None else _glb.mat_inv(doc.world(up))
            which = [0] * len(pos)
            mats = {0: (None if up is None else self.bones[up], _glb.mat_mul(inv, doc.world(n)))}
        uv = doc.values(at["TEXCOORD_0"]) if "TEXCOORD_0" in at else [(0.0, 0.0)] * len(pos)
        col = doc.values(at["COLOR_0"]) if "COLOR_0" in at else [(1.0, 1.0, 1.0, 1.0)] * len(pos)
        lost = self._lost_colours(n) and all(x == 1.0 for c in col for x in c[:3])
        corners = []
        for v, j, t, c in zip(pos, which, uv, col):
            bone, m = mats[j]
            xyz = tuple(round(x) for x in _glb.mat_apply(m, v))
            st = tuple(round(x * 4096) for x in t)
            if any(not -0x8000 <= x <= 0x7FFF for x in xyz + st):
                raise ImportFailed(f"mesh {node.get('name')}: vertex {xyz} uv {tuple(t)}: positions go to "
                                   "+-32767 model units, texture coordinates to +-8")
            rgba = tuple(max(0, min(255, round(x * 255))) for x in c) + (None,) * (4 - len(c))
            corners.append((xyz, st, None if lost else rgba, bone))
        idx = [r[0] for r in doc.values(p["indices"])] if "indices" in p else range(len(corners))
        tri = [corners[i] for i in idx]
        mat = self._material(p, materials)
        return [(mat, tuple(tri[i:i + 3])) for i in range(0, len(tri) - 2, 3)]

    def mesh(self, force: bool = False) -> dict:
        """The `model` JSON: the same object when the .glb draws the same."""
        old = self.info["model"]
        if old["vertexArray"] != "color":
            raise ImportFailed(f"{old['vertexArray']} vertices: only colour vertices are built")
        cur = M.read_gdb(M.write_gdb(old))
        skinned = any(c[0] == "Bone" for c in old["commands"])
        before = stored_triangles(cur, len(self.info["skeleton"]) if skinned else None)
        materials = list(old["materials"])
        # new geometry may use bones where the old had none, if every vertex has one
        tris = self.triangles(materials, skinned)
        scale = _glb.mat_scale(self.doc.world(self.model))
        want = 1.0 if old["scale"] is None else old["scale"]
        new_scale = old["scale"] if _near([scale / want], [1.0]) else round_f32(scale)
        partner, gone = match_triangles(tris, before)
        same = materials == old["materials"] and None not in partner and all(degenerate(before[i][1]) for i in gone)
        if same and (not force or not tris):
            return old if new_scale == old["scale"] else {**old, "scale": new_scale}
        if not tris:
            raise ImportFailed("no triangles")
        # the materials in the order the model draws them, new ones last
        order = {m: k for k, (m, _) in enumerate(reversed(before))}
        tris, partner = zip(*sorted(zip(settle(tris, before, partner), partner),
                                    key=lambda t: -order.get(t[0][0], -1 - (t[0][0] or 0))))
        path = jamfs.find(f"{self.info['directory']}/{self.stem}.BDB")
        if path is None:
            vertices, faces, commands = build_mesh(tris)
            return {"materials": materials, "scale": new_scale, "vertexArray": "color", "vertices": vertices,
                    "faces": faces, "commands": commands}
        # a track: the BSP tree's leaves draw runs of the commands
        import _bsp
        import volumes
        if new_scale != old["scale"]:
            raise ImportFailed("a track model's scale is also that of its BSP tree (.BDB): apply the scale to the "
                               "vertices instead")
        model, self.bdb, note = _bsp.world_model(old, volumes.bdb_json(M.read_bdb(jamfs.read(path))), materials,
                                                 tris, partner, before, build_mesh, force)
        self.notes.append(note)
        return model

    # -------------------------------------------------------- animations
    def animations(self, force: bool = False) -> list:
        """The `animations` JSON with every animation the .glb has read from it."""
        doc = self.doc
        olds = self.info["animations"]
        self.negative = self.info["animationData"].get("negativeBytes", False)
        game = M.read_adb(M.write_adb(olds, self.negative))
        self.game = {(i, t): (game, game.tracks[i * len(a["tracks"]) + t])
                     for i, a in enumerate(olds) for t in range(len(a["tracks"]))}
        by_name = {}
        for i, a in enumerate(olds):
            by_name.setdefault(_anim_name(a), i)
            by_name.setdefault(a["name"], i)
        out = list(olds)
        seen = set()
        for ga in sorted(doc.j.get("animations", []), key=lambda a: a.get("name", "")):
            ga = {**ga, "name": plain(ga.get("name", ""))}
            i = by_name.get(ga["name"])
            if i is None:
                raise ImportFailed(f"animation {ga.get('name')!r} is not in the set: add it to the JSON first (with "
                                   "its frames, bounds and state); the game finds animations by position")
            if i in seen:
                # two animations of one name in the set: the .glb has them in order
                i = next((k for k, a in enumerate(olds) if k not in seen and _anim_name(a) == ga["name"]), None)
                if i is None:
                    raise ImportFailed(f"animation {ga['name']!r} twice")
            seen.add(i)
            out[i] = self._animation(ga, i, force)
        n = len(self.bones)
        for i, a in enumerate(out):  # a new bone has no keys where the .glb gives none
            if len(a["tracks"]) < n:
                names = [doc.nodes[self.node_of[k]]["name"] for k in range(n)]
                out[i] = {**a, "tracks": a["tracks"] + [{"bone": names[k], "rot": [], "pos": []}
                                                         for k in range(len(a["tracks"]), n)]}
        if out == olds:
            return olds
        if self.negative:
            # the writer will not repeat the misread offsets: the untouched keys take the
            # numbers the game plays now
            for i, a in enumerate(out):
                out[i] = {**a, "tracks": [self._played(i, t, a["tracks"][t], olds) for t in range(len(a["tracks"]))]}
        return out

    def _played(self, i: int, t: int, track: dict, olds: list) -> dict:
        if t >= len(olds[i]["tracks"]) or track["pos"] is not olds[i]["tracks"][t]["pos"]:
            return track
        return {**track, "pos": [[f, list(v)] for f, v in M.track_keys(*self.game[i, t], "pos")]}

    def _animation(self, ga: dict, index: int, force: bool) -> dict:
        old = self.info["animations"][index]
        speed = old["speed"] or 30
        total = old["loopFrames"] or old["frames"]
        channels = {}
        for ch in ga["channels"]:
            n = ch["target"].get("node")
            if n in self.bones and ch["target"]["path"] in ("rotation", "translation"):
                channels[self.bones[n], ch["target"]["path"]] = ga["samplers"][ch["sampler"]]
        tracks = []
        for i in range(len(self.bones)):
            n = self.node_of[i]
            t = dict(old["tracks"][i]) if i < len(old["tracks"]) else {"bone": self.doc.nodes[n]["name"],
                                                                       "rot": [], "pos": []}
            above = self._above(n)
            plain = _near(sum(above, []), [1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1])
            for which, path in (("rot", "rotation"), ("pos", "translation")):
                rot = which == "rot"
                new = [] if (i, path) not in channels else \
                    self._keys(channels[i, path], speed, None if plain else above, rot)
                was = M.track_keys(*self.game[index, i], which) if (index, i) in self.game else []
                # the animation's length is the JSON's: an editor may hold the last pose on
                last = max([total] + [f for f, _ in was])
                new = [k for k in new if k[0] <= last] or new[:1]
                if not force:
                    # a track without keys holds the bone's own pose, and so does one an editor
                    # writes for a bone that has none
                    pose = self._pose(i, rot)
                    if _same_curve(new or pose, _shown_keys(was, total, rot) or pose, speed, rot,
                                   BONE_TOL * max([self._size()] + [abs(x) for _, v in was for x in v])):
                        continue
                    if not new and was:
                        new = pose  # the editor left out a channel that stands still
                new = _unwrap(_whole_frames(new, rot), total, rot)
                t.pop("rotAt" if which == "rot" else "posAt", None)
                if which == "rot":
                    t["rot"] = [[f, M.rot_for(v)] for f, v in new]
                else:
                    t["pos"] = [[f, _dec(v)] for f, v in new]
                if any(not 0 <= f <= 0x7FFF for f, _ in new):
                    raise ImportFailed(f"animation {old['name']}: key at frame {new[-1][0]}")
            tracks.append(t)
        return old if tracks == old["tracks"] else {**old, "tracks": tracks}

    def _pose(self, i: int, rot: bool) -> list:
        """Bone i's own rotation or position as one key."""
        sk = self.info["skeleton"]
        if i >= len(sk):
            return []
        return [(0, _glb.quat_norm(sk[i]["rotation"]) if rot else list(sk[i]["position"]))]

    def _keys(self, smp: dict, speed: int, above, rot: bool) -> list:
        """[(frame, the game's value)] of a sampler, the frames as written (an editor at another
        frame rate has keys between the game's)."""
        times = [r[0] for r in self.doc.values(smp["input"])]
        vals = self.doc.values(smp["output"])
        mode = smp.get("interpolation", "LINEAR")
        if mode == "CUBICSPLINE":
            vals = vals[1::3]
        import models
        if above is not None:
            if rot:
                r = _glb.quat_norm(models.mat3_quat(_glb.mat_rotation(above)))
                vals = [_quat_mul(r, v) for v in vals]
            else:
                vals = [_glb.mat_apply(above, v) for v in vals]
        keys = []
        for k, (t, v) in enumerate(zip(times, vals)):
            f = t * speed
            f = round(f) if abs(f - round(f)) < 0.03 else f
            v = _glb.quat_norm(models.gltf_quat(v)) if rot else list(v)
            if mode == "STEP" and keys:
                keys.append((f, keys[-1][1]))
            keys.append((f, v))
        return keys

    # -------------------------------------------------------- ODB records
    def odb(self) -> dict:
        import models
        old = self.info["odb"]
        grp = self.doc.find(f"{self.stem}.odb")
        if not old["records"] and grp is None:
            return old
        if grp is None:
            raise ImportFailed(f"no node named {self.stem}.odb")
        root = self.doc.find(self.stem)
        inv = _glb.mat_inv(self.doc.world(self.model if root is None else root))
        names = [r["name"] for r in old["records"] or []]
        recs = []
        # records of one name come back in the order of their suffixes
        for n in sorted(self.doc.nodes[grp].get("children", []), key=lambda n: self.doc.nodes[n].get("name", "")):
            node = {**self.doc.nodes[n], "name": plain(self.doc.nodes[n].get("name", ""))}
            m = _glb.mat_mul(inv, self.doc.world(n))
            pos, rot = [m[r][3] for r in range(3)], _glb.mat_rotation(m)
            k = names.index(node["name"]) if node.get("name") in names else None
            if k is not None:
                names[k] = None
            elif len(node.get("name", "")) not in range(1, 9):
                raise ImportFailed(f"new record {node.get('name')!r}: names have 1 to 8 characters")
            r = {"name": node["name"], "value": 0, "position": [0.0] * 3, "forward": [1.0, 0.0, 0.0],
                 "up": [0.0, 0.0, 1.0]} if k is None else dict(old["records"][k])
            if not _near(pos, r["position"]):
                r["position"] = _dec(pos)
            q = models.odb_rotation(r["forward"], r["up"])
            if not _same_rotation(models.mat3_quat(rot), q or [0.0, 0.0, 0.0, 1.0]):
                r["forward"], r["up"] = _dec([x[0] for x in rot]), _dec([x[2] for x in rot])
            value = node.get("extras", {}).get("value", r["value"])
            r["value"] = int(value)
            recs.append((len(recs) if k is None else k, k is None, r))
        recs = [r for _, _, r in sorted(recs, key=lambda x: (x[1], x[0]))]  # the file's order, new ones last
        return old if recs == (old["records"] or []) else {**old, "records": recs}


def _quat_mul(a, b) -> list:
    ax, ay, az, aw = a
    bx, by, bz, bw = b
    return [aw * bx + ax * bw + ay * bz - az * by, aw * by - ax * bz + ay * bw + az * bx,
            aw * bz + ax * by - ay * bx + az * bw, aw * bw - ax * bx - ay * by - az * bz]


def _anim_name(a: dict) -> str:
    return f"{a['state']}/{a['name']}" if a.get("state") else a["name"]


def _shown_keys(keys: list, total: int, rot: bool) -> list:
    """The keys models.add_animations shows for a track: closed over the loop, equal frames cut
    to the first and the last."""
    import models
    out = []
    for f, v in models.wrapped_keys(keys, total, rot):
        v = _glb.quat_norm(v) if rot else v
        if len(out) > 1 and out[-1][0] == out[-2][0] == f:
            out[-1] = (f, v)
        elif not (out and out[-1][0] == f and _near(v, out[-1][1])):
            out.append((f, v))
    return out


def _turn(a, b, f: float) -> list:
    """Between two of an editor's rotations: the shorter way, and as signed where both are as
    long (the game's quat_nlerp goes the other way there)."""
    s = -1 if sum(x * y for x, y in zip(a, b)) < -1e-4 else 1
    return [x + f * (s * y - x) for x, y in zip(a, b)]


def _at(keys: list, f: float, rot: bool, game: bool = False) -> list:
    """The value of the keys' curve at a frame (held before the first and after the last).
    game: the game's own keys, not an editor's."""
    import models
    k = bisect_right(keys, f, key=itemgetter(0))
    if k in (0, len(keys)):
        return list(keys[min(k, len(keys) - 1)][1])
    (t0, a), (t1, b) = keys[k - 1], keys[k]
    v = (models._lerp if not rot else models._nlerp if game else _turn)(list(a), list(b), (f - t0) / (t1 - t0))
    return _glb.quat_norm(v) if rot else v


def _same_curve(new: list, old: list, speed: int, rot: bool, size: float) -> bool:
    """Do the editor's keys (`new`) show the curve `old`? They must lie on it, and where they
    are too far apart to be samples of it, its own keys must lie on theirs. size: the rounding
    allowed for positions."""
    if not new or not old:
        return not new and not old

    def same(a, b):
        return _same_rotation(a, b, 0.5 / 127) if rot else all(abs(x - y) <= size for x, y in zip(a, b))

    def near(keys, f, v):  # at a jump, either side
        game = keys is old
        if same(v, _at(keys, f, rot, game)):
            return True
        i, j = (bisect_left(keys, f + d, key=itemgetter(0)) for d in (-0.05, 0.05))
        return any(same(v, w) for _, w in keys[i:j]) or any(same(v, _at(keys, f + d, rot, game))
                                                           for d in (-0.05, -0.02, 0.02, 0.05))

    if len(old) > 1 and abs(new[-1][0] - old[-1][0]) / speed > DENSE and not all(same(v, old[0][1]) for _, v in old):
        return False
    if not all(near(old, f, v) for f, v in new):
        return False
    times = [t for t, _ in new]
    for f, v in old:
        k = bisect_right(times, f)
        before = times[k - 1] if k else None
        k = bisect_left(times, f)
        after = times[k] if k < len(times) else None
        sampled = before is not None and after is not None and 0 < (after - before) / speed <= DENSE
        ends = after is None and (f - before) / speed <= DENSE
        if before == after == f:  # on a jump's frame a sampled curve has one side
            k = bisect_right(times, f)
            sampled = k < len(times) and (times[k] - f) / speed <= DENSE
        if not (sampled or ends or near(new, f, v)):
            return False
    return True


def _whole_frames(keys: list, rot: bool) -> list:
    """The keys on the game's whole frames: at most two on one frame (a jump). Keys that sample
    the curve, between the game's frames or on every one, are put on the frames and thinned to
    those that interpolation does not give (within half a step of the file's numbers)."""
    sampled = any(f != round(f) for f, _ in keys)
    if sampled:
        keys = [(f, _at(keys, f, rot)) for f in range(round(keys[0][0]), round(keys[-1][0]) + 1)]
    out = []
    for f, v in keys:
        if len(out) > 1 and out[-1][0] == out[-2][0] == f:
            out[-1] = (f, v)
        elif not (out and out[-1][0] == f and _near(v, out[-1][1])):
            out.append((f, v))
    if len(out) < 4 or not (sampled or len(out) > out[-1][0] - out[0][0]):
        return _half_turns(out) if rot else out
    step = 0.5 / 127 if rot else 0.5 / 32
    kept = {0, len(out) - 1}
    kept |= {i + k for i in range(len(out) - 1) if out[i][0] == out[i + 1][0] for k in (0, 1)}
    ends = sorted(kept)
    todo = list(zip(ends, ends[1:]))
    while todo:
        i, j = todo.pop()
        if j - i < 2:
            continue
        line = [out[i], out[j]]
        off, k = max((max(abs(x - y) for x, y in zip(*_one_way(_at(line, out[k][0], rot), out[k][1], rot))), k)
                     for k in range(i + 1, j))
        if off > step:
            kept.add(k)
            todo += [(i, k), (k, j)]
    out = [out[i] for i in sorted(kept)]
    return _half_turns(out) if rot else out


def _half_turns(keys: list) -> list:
    """Rotation keys about half a turn apart, where the game may go the other way round once
    they are rounded, a little less than that apart."""
    out = keys[:1]
    for f, b in keys[1:]:
        a = out[-1][1]
        d = sum(x * y for x, y in zip(a, b))
        if abs(d) < 0.015:
            b = _glb.quat_norm([(-y if d < -1e-4 else y) + 0.015 * x for x, y in zip(a, b)])
        out.append((f, b))
    return out


def _one_way(a, b, rot: bool) -> tuple:
    """Two values to compare; of a rotation's two signs, the nearer."""
    return (a, [-x for x in b]) if rot and sum(x * y for x, y in zip(a, b)) < 0 else (a, b)


def _sample(keys: list, t: int, total: int, rot: bool) -> list:
    """CmbModelPartTrackData::sampleOffset/sampleRotation at a frame: the keys around it, the
    last running on to the first over the loop."""
    import models
    if len(keys) == 1:
        return list(keys[0][1])
    k = next((i for i, key in enumerate(keys) if key[0] > t), None)
    if k:
        (t0, a), (t1, b) = keys[k - 1], keys[k]
        f = (t - t0) / (t1 - t0)
    else:
        (t0, a), (t1, b) = keys[-1], keys[0]
        gap = total - (t0 - t1)
        f = ((t - t0) if k is None else (total - t0 + t)) / gap if gap else 0.0
    return (models._nlerp if rot else models._lerp)(list(a), list(b), f)


def same_motion(a: list, b: list, total: int, rot: bool, tol: float) -> bool:
    """Do two tracks' keys give the same values (within tol; offsets relative to their size) at
    every frame?"""
    if not a or not b:
        return not a and not b
    if len(a) == len(b) and all(x[0] == y[0] for x, y in zip(a, b)):
        pairs = [(x[1], y[1]) for x, y in zip(a, b)]
    else:
        pairs = [(_sample(a, t, total, rot), _sample(b, t, total, rot)) for t in range(total)]
    if rot:
        return all(_same_rotation(_glb.quat_norm(x), _glb.quat_norm(y), tol) for x, y in pairs)
    return all(all(abs(p - q) <= max(tol, TOL * abs(p)) for p, q in zip(x, y)) for x, y in pairs)


def _unwrap(keys: list, total: int, rot: bool) -> list:
    """The keys without those that only close the loop (models.wrapped_keys puts them back, and
    so does the game's sampler)."""
    import models
    same = _same_rotation if rot else _near
    if len(keys) < 3 or keys[-1][0] != total:
        return keys
    for rest, tol in ((keys[1:-1] if keys[0][0] == 0 else None, 2e-3 if rot else 1e-5), (keys[:-1], 2e-3)):
        if rest and len(rest) > 1:
            shown = models.wrapped_keys(rest, total, rot)
            if len(shown) == len(keys) and all(a[0] == b[0] and same(a[1], _glb.quat_norm(b[1]) if rot else b[1], tol)
                                               for a, b in zip(keys, shown)):
                return rest
    return keys


def read_set(data: bytes, stem: str, info: dict, force: bool = False) -> dict:
    """The parts of the set the .glb changes: {"model"|"skeleton"|"animations"|"odb": JSON}, with a
    track's changed model its BSP tree ("bdb"); "notes": what was done, as text.
    `force` builds the mesh and the keys anew even when nothing changed (the round-trip check)."""
    s = _Set(data, stem, info)
    out = {}
    if "skeleton" in info and (sk := s.skeleton()) != info["skeleton"]:
        out["skeleton"] = sk
    if "model" in info and (m := s.mesh(force)) is not info["model"]:
        out["model"] = m
        if s.bdb is not None:
            out["bdb"] = s.bdb
    if "animations" in info and "skeleton" in info and (a := s.animations(force)) is not info["animations"]:
        out["animations"] = a
        out["animationData"] = {k: v for k, v in info["animationData"].items() if k != "negativeBytes"}
    if "odb" in info and (o := s.odb()) is not info["odb"]:
        out["odb"] = o
    if s.notes:
        out["notes"] = s.notes
    return out
