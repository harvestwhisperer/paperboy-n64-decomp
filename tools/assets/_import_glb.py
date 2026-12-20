"""An edited model set's .glb back to the game's data: the reverse of `models.convert_set`.

`read_set(data, directory, stem, info, files)` takes the .glb apart by node name (`<STEM>.model`
and the bones and meshes below it, `<STEM>.odb` and its records, the animations
`[<AS_state>/]<name>`) and returns the parts of the set's JSON (`info`, models.convert_set's) that
the .glb changes: `model` (GDB), `skeleton` (SDB), `animations` (ADB), `odb` (ODB). What an editor
leaves alone, or only rounds, keeps the JSON's numbers:
- mesh: compared as triangles of stored vertices (the s16 position in the bone's space, s10.5 st,
  colour, bone) and materials. A changed mesh is built anew (`build_mesh`): the original
  exporter's vertex batching is not recovered, so the commands differ from its but draw the same;
- skeleton: a bone within TOL of the JSON's keeps its numbers. Bones keep their order (tracks, boxes and
  commands count them); new ones go last;
- animations: a track whose keys are the JSON's, as frames, keeps them; the keys
  `models.wrapped_keys` adds to close a loop are taken out again. An animation missing from the
  .glb keeps the JSON's (the game finds animations by their position);
- records: position and orientation; `value` from the node's extras.
Everything else (frame counts, speed, bounds, animation states) is edited in the JSON.
"""
from __future__ import annotations

import math

import _glb
import _model as M
import jamfs
from _gamedata import round_f32

SLOTS = 32          # the RSP vertex buffer the commands fill
MAX_RUN = 255       # triangles per command (readCommands: < 0x100)
TOL = 2e-4          # relative: what an editor's f32 matrices leave of an unchanged number


class ImportFailed(Exception):
    """The .glb holds something the game's formats cannot."""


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

    # -------------------------------------------------------- skeleton
    def _bones(self) -> dict:
        if "skeleton" not in self.info:
            return {}
        names = {b["name"]: i for i, b in enumerate(self.info["skeleton"])}
        out, new = {}, []
        for n in self.doc.under(self.model):
            node = self.doc.nodes[n]
            if "mesh" in node or "camera" in node:
                continue
            i = names.get(node.get("name"))
            if i is None or i in out.values():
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

    def skeleton(self) -> list:
        import models
        out = []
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
                if _near(pos, old["position"]):
                    new["position"] = old["position"]
                if _same_rotation(rot, _glb.quat_norm(old["rotation"])):
                    new["rotation"] = old["rotation"]
                new["parent"] = old["parent"] if (old["parent"] or "")[:8] == (new["parent"] or "")[:8] \
                    else new["parent"]
            out.append(new)
        return out

    # -------------------------------------------------------- mesh
    def triangles(self, materials: list, skinned: bool) -> list:
        """[(material index, corners)] of every mesh below the model node; a material not in the
        list is appended to it."""
        doc = self.doc
        out = []
        for n in [self.model] + doc.under(self.model):
            node = doc.nodes[n]
            if "mesh" not in node:
                continue
            for p in doc.j["meshes"][node["mesh"]]["primitives"]:
                if p.get("mode", _glb.TRIANGLES) != _glb.TRIANGLES:
                    raise ImportFailed(f"mesh {node.get('name')}: only triangles")
                out += self._primitive(n, p, materials, skinned)
        return out

    def _material(self, p: dict, materials: list) -> int | None:
        if "material" not in p:
            return None
        name = self.doc.j["materials"][p["material"]].get("name", "")
        keys = [m.upper()[:8] for m in materials]
        for k in (name, name.rpartition(".")[0]):  # an editor's copy is NAME.001
            if k and k.upper()[:8] in keys:
                return keys.index(k.upper()[:8])
        import models
        if models.resolve_material(name, self.info["directory"], self.stem) is None:
            raise ImportFailed(f"material {name!r} is in no MDB: add it to one first")
        materials.append(name[:8])
        return len(materials) - 1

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
            for j in set(which):
                jn = skin["joints"][j]
                if jn != self.model and jn not in self.bones:
                    raise ImportFailed(f"joint {doc.nodes[jn].get('name')!r} is not a bone")
                mats[j] = (self.bones.get(jn), ibm[j])
        else:
            up = self._parent_bone(n) if skinned else None
            inv = self.to_model if up is None else _glb.mat_inv(doc.world(up))
            which = [0] * len(pos)
            mats = {0: (None if up is None else self.bones[up], _glb.mat_mul(inv, doc.world(n)))}
        uv = doc.values(at["TEXCOORD_0"]) if "TEXCOORD_0" in at else [(0.0, 0.0)] * len(pos)
        col = doc.values(at["COLOR_0"]) if "COLOR_0" in at else [(1.0, 1.0, 1.0, 1.0)] * len(pos)
        corners = []
        for v, j, t, c in zip(pos, which, uv, col):
            bone, m = mats[j]
            xyz = tuple(round(x) for x in _glb.mat_apply(m, v))
            st = tuple(round(x * 4096) for x in t)
            if any(not -0x8000 <= x <= 0x7FFF for x in xyz + st):
                raise ImportFailed(f"mesh {node.get('name')}: vertex {xyz} uv {tuple(t)}: positions go to "
                                   "+-32767 model units, texture coordinates to +-8")
            rgba = tuple(max(0, min(255, round(x * 255))) for x in (tuple(c) + (1.0,))[:4])
            corners.append((xyz, st, rgba, bone))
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
        same = materials == old["materials"] and triangle_set(tris) == triangle_set(before)
        if same and (not force or not tris):
            return old if new_scale == old["scale"] else {**old, "scale": new_scale}
        if jamfs.find(f"{self.info['directory']}/{self.stem}.BDB") and not force:
            raise ImportFailed("the BSP tree (.BDB) counts this model's draw commands: a world model is edited "
                               "in the JSON, with its volumes/ JSON")
        if not tris:
            raise ImportFailed("no triangles")
        vertices, faces, commands = build_mesh(tris)
        return {"materials": materials, "scale": new_scale, "vertexArray": "color", "vertices": vertices,
                "faces": faces, "commands": commands}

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
        for ga in doc.j.get("animations", []):
            i = by_name.get(ga.get("name"))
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
                if (i, path) not in channels:
                    new = []
                else:
                    new = self._keys(channels[i, path], speed, None if plain else above, which == "rot")
                was = M.track_keys(*self.game[index, i], which) if (index, i) in self.game else []
                if not force and _same_keys(new, was, total, which == "rot"):
                    continue
                new = _unwrap(new, total, which == "rot")
                t.pop("rotAt" if which == "rot" else "posAt", None)
                if which == "rot":
                    t["rot"] = [[f, M.rot_for(v)] for f, v in new]
                else:
                    t["pos"] = [[f, _dec(v)] for f, v in new]
                if any(not 0 <= f <= 0x7FFF for f, _ in new):
                    raise ImportFailed(f"animation {old['name']}: key at frame {new[-1][0]}")
            tracks.append(t)
        return old if tracks == old["tracks"] else {**old, "tracks": tracks}

    def _keys(self, smp: dict, speed: int, above, rot: bool) -> list:
        """[(frame, the game's value)] of a sampler; at most two keys a frame (the first and the
        last: a jump)."""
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
            f = round(t * speed)
            v = models.gltf_quat(v) if rot else list(v)
            if mode == "STEP" and keys:
                keys.append((f, keys[-1][1]))
            keys.append((f, v))
        out = []
        for f, v in keys:
            if len(out) > 1 and out[-1][0] == out[-2][0] == f:
                out[-1] = (f, v)
            elif not (out and out[-1][0] == f and _near(v, out[-1][1])):
                out.append((f, v))
        return out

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
        for n in self.doc.nodes[grp].get("children", []):
            node = self.doc.nodes[n]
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


def _same_keys(new: list, was: list, total: int, rot: bool) -> bool:
    shown = _shown_keys(was, total, rot)
    same = _same_rotation if rot else _near
    return len(new) == len(shown) and all(a[0] == b[0] and same(a[1], b[1]) for a, b in zip(new, shown))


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
    """The parts of the set the .glb changes: {"model"|"skeleton"|"animations"|"odb": JSON}.
    `force` builds the mesh and the keys anew even when nothing changed (the round-trip check)."""
    s = _Set(data, stem, info)
    out = {}
    if "skeleton" in info and (sk := s.skeleton()) != info["skeleton"]:
        out["skeleton"] = sk
    if "model" in info and (m := s.mesh(force)) is not info["model"]:
        out["model"] = m
    if "animations" in info and "skeleton" in info and (a := s.animations(force)) is not info["animations"]:
        out["animations"] = a
        out["animationData"] = {k: v for k, v in info["animationData"].items() if k != "negativeBytes"}
    if "odb" in info and (o := s.odb()) is not info["odb"]:
        out["odb"] = o
    return out
