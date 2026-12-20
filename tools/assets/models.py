"""Model sets (GDB model, SDB skeleton, ADB animations, ODB object database) as glTF 2.0 binaries.

A model set is the files of one stem in one directory (`TRACKOBJ/S/SACAT.GDB/.SDB/.ADB/.ODB`),
as `TrackObj::load` (src/seg2/track_obj.cpp) loads them by the object's name through
`TrackObjManager::acquireModel/acquireSkeleton/acquireAnims` and `GameObjectManager::getOdb`.
Readers: tools/assets/_model.py; formats: research/assets/models.md.

Writes, per set, `<dir>/<STEM>.glb` and `<dir>/<STEM>.json`, plus `index.tsv`:
- the mesh (GDB): the command list replayed as `N64Model::buildSkinnedDisplayList` draws it,
  one primitive per material; positions as stored (model units), UV = st / 4096 (the s10.5
  coordinates over `gSPTexture` scale width/128, so 1.0 spans the texture), vertex colours
  (COLOR_0); materials named after the GDB's material table, resolved in the set's MDB (else
  the directory's other MDBs, TRACKOBJ/S's house and generic sets, any MDB) and textured
  through tools/assets/_texture.py;
- the skeleton (SDB) as nodes under `<STEM>.model`, which carries the GDB scale (0x33: the
  entity matrix is scaled by it, `GolModelEntity::getLodMatrix`); a GDB with bone commands is
  skinned, one joint per vertex (the bone selected when its vertices were loaded), inverse bind
  matrices from the bind pose; the game's quaternions are stored for its row-vector matrices
  (`GolTransform::setRotation`), so a glTF rotation is the conjugate;
- the animations (ADB) as glTF animations, one per ADB entry: keys at time / speed seconds
  (speed 30: time advances speed/1000 per millisecond, `GolAnimatedEntity::update`), closed with
  the wrap the game interpolates (`CmbModelPartTrackData::sampleOffset/sampleRotation`: the
  last key runs back to the first over loopFrames);
- the ODB records as empty nodes in world units, its animation-state table in the JSON.
The root node turns the game's z-up axes to glTF's y-up (_glb.Z_UP_TO_Y_UP).
"""
from __future__ import annotations

import io
import json
import math
import struct
from pathlib import Path

import gol_bin
import jamfs
import _glb
import _model as M
from _gamedata import dumps
from extract import Result

KIND = "models"
ORDER = 30
DOC = "models/GAMEDATA/.../<STEM>.glb + .json per model set (GDB/SDB/ADB/ODB), index.tsv"

SET_EXTS = ("GDB", "SDB", "ADB", "ODB")


# ---------------------------------------------------------------- model sets
def model_sets() -> list:
    """[(directory, stem, {ext: path})] for every stem with a GDB, SDB, ADB or ODB."""
    sets: dict = {}
    for p in jamfs.files():
        d, _, f = p.rpartition("/")
        stem, _, ext = f.rpartition(".")
        if ext in SET_EXTS + ("MDB", "TDB", "BBB"):
            sets.setdefault((d, stem), {})[ext] = p
    return [(d, s, fs) for (d, s), fs in sets.items() if set(fs) & set(SET_EXTS)]


# ---------------------------------------------------------------- materials
_HOUSE_SETS = ("GENERIC", "SSNONS", "SSSUBS", "SSDELV")  # TrackObjManager::loadHouseSets


def _mdb_names(path: str) -> dict:
    import _texture
    return {m.name.upper()[:8]: m for m in _texture._mdb(path)}


def resolve_material(name: str, directory: str, stem: str):
    """(mdb path, MdbMaterial) of a material name, as `GolRenderDevice::findMaterial` would find
    it among the loaded sets (tentative order: the set's own MDB, the directory's MDBs, the house
    and generic sets every track object can see, then any MDB in the archive)."""
    key = name.upper()[:8]
    cands = []
    own = jamfs.find(f"{directory}/{stem}.MDB")
    if own:
        cands.append(own)
    cands += sorted(p for p in jamfs.by_ext("MDB") if p.rpartition("/")[0] == directory)
    cands += [p for s in _HOUSE_SETS if (p := jamfs.find(f"GAMEDATA/TRACKOBJ/S/{s}.MDB"))]
    cands += jamfs.by_ext("MDB")
    for c in dict.fromkeys(cands):
        m = _mdb_names(c).get(key)
        if m is not None:
            return c, m
    return None


def _png(img) -> bytes:
    import png
    buf = io.BytesIO()
    png.Writer(img.width, img.height, greyscale=False, alpha=True).write(buf, img.rgba_rows())
    return buf.getvalue()


def gltf_material(g: _glb.Glb, name: str, directory: str, stem: str, notes: list) -> int:
    """The glTF material for a GDB material name (made once per name)."""
    def make():
        mat = {"name": name, "pbrMetallicRoughness": {"metallicFactor": 0.0, "roughnessFactor": 1.0}}
        extras = {}
        found = resolve_material(name, directory, stem)
        if found is None:
            notes.append(f"material {name!r} not in any MDB")
            extras["unresolved"] = True
        else:
            import _texture
            mdb, m = found
            extras.update(mdb=mdb, flags=f"{m.flags:#x}")
            if m.flags & 0x40:  # alpha compare (emitMaterial: G_AC_THRESHOLD, blend colour alpha)
                mat["alphaMode"] = "MASK"
                mat["alphaCutoff"] = (m.alpha_ref or 1) / 255
            elif m.flags & 0x100:  # blended (0x38 factors)
                mat["alphaMode"] = "BLEND"
            elif m.flags & 0x1000:  # 0x46/0x4D-0x50: an opacity (tentative)
                mat["alphaMode"] = "BLEND"
                mat["pbrMetallicRoughness"]["baseColorFactor"] = [1.0, 1.0, 1.0, m.dst_blend / 255]
            if m.texture:
                extras["texture"] = m.texture
                tex = _texture.find_texture(m.texture, mdb.rpartition("/")[0])
                if tex is None:
                    notes.append(f"material {name!r}: texture {m.texture!r} not found")
                else:
                    bmp, t = tex
                    extras["bmp"] = bmp
                    filt = _glb.NEAREST if m.flags & 0x800 else _glb.LINEAR
                    ti = g.png_texture((bmp, t.flip, t.color_key), _png(_texture.texture(bmp, t)),
                                       name=t.name, filt=filt)
                    mat["pbrMetallicRoughness"]["baseColorTexture"] = {"index": ti}
        mat["extras"] = extras
        return g.add("materials", mat)
    return g.once(("mat", name.upper()[:8]), make)


# ---------------------------------------------------------------- skeleton
def bone_local(b: M.Bone) -> list:
    """The glTF (column-vector) local matrix of a bone: translation, then the conjugate of its
    quaternion (the game's matrices are row-vector, `GolTransform::setRotation`)."""
    return _glb.trs(b.pos, gltf_quat(b.quat))


def gltf_quat(q) -> list:
    x, y, z, w = _glb.quat_norm(q)
    return [-x, -y, -z, w]


def bind_matrices(bones: list) -> list:
    """World (model-space) bind matrices: parentless bones hang off the model root."""
    out = []
    for b in bones:
        loc = bone_local(b)
        out.append(_glb.mat_mul(out[b.parent], loc) if b.parent is not None else loc)
    return out


def add_skeleton(g: _glb.Glb, bones: list, parent: int) -> list:
    """Bone nodes under `parent`; returns their node indices (bone order)."""
    idx = []
    for b in bones:
        idx.append(g.node(b.name, parent=None if b.parent is not None else parent,
                          translation=list(b.pos), rotation=gltf_quat(b.quat)))
        if b.parent is not None:
            g.j["nodes"][idx[b.parent]].setdefault("children", []).append(idx[-1])
    return idx


# ---------------------------------------------------------------- mesh
def add_mesh(g: _glb.Glb, model: M.Model, bones: list | None, name: str, directory: str, stem: str,
             parent: int, joint_nodes: list | None, root_joint: int, notes: list) -> dict:
    skinned = bones is not None and any(w & 0x70000000 == 0x50000000 for w in model.commands)
    draws = M.model_draws(model, len(bones) if skinned else None)
    binds = bind_matrices(bones) if skinned else None
    prims = []
    stats = {"vertices": len(model.vertices), "faces": len(model.faces), "triangles": 0,
             "commands": len(model.commands), "skinned": skinned}
    need_root_joint = False
    for d in draws:
        remap = {}
        pos, uv, col, nrm, joints = [], [], [], [], []
        # a second triangle of the same three vertices (a two-sided face) gets vertices of its
        # own: Blender drops a face whose vertices another has
        corners, seen = [], {}
        for i in range(0, len(d.corners), 3):
            t = d.corners[i:i + 3]
            n = seen[k] = seen.get(k := frozenset(t), -1) + 1
            corners += [(*c, n) for c in t]
        for c in corners:
            if c in remap:
                continue
            remap[c] = len(pos)
            vi, bone, _ = c
            v = model.vertices[vi]
            p = [float(x) for x in v.pos]
            if skinned:
                if bone is None:
                    need_root_joint = True
                    joints.append([len(bones), 0, 0, 0])
                else:
                    p = _glb.mat_apply(binds[bone], p)
                    joints.append([bone, 0, 0, 0])
            pos.append(p)
            uv.append([v.st[0] / 4096, v.st[1] / 4096])
            col.append(list(v.color))
            if v.normal is not None:
                n = [x / 127 for x in v.normal]
                ln = math.sqrt(sum(x * x for x in n)) or 1.0
                nrm.append([x / ln for x in n])
        idx = [remap[c] for c in corners]
        stats["triangles"] += len(idx) // 3
        prim = {"attributes": {"POSITION": g.accessor(pos, "VEC3", target=_glb.ARRAY_BUFFER, minmax=True),
                               "TEXCOORD_0": g.accessor(uv, "VEC2", target=_glb.ARRAY_BUFFER),
                               "COLOR_0": g.accessor(col, "VEC4", _glb.U8, _glb.ARRAY_BUFFER, normalized=True)},
                "indices": g.accessor(idx, "SCALAR", _glb.U16 if len(pos) < 65536 else _glb.U32,
                                      _glb.ELEMENT_ARRAY_BUFFER),
                "mode": _glb.TRIANGLES}
        if nrm:
            prim["attributes"]["NORMAL"] = g.accessor(nrm, "VEC3", target=_glb.ARRAY_BUFFER)
        if skinned:
            prim["attributes"]["JOINTS_0"] = g.accessor(joints, "VEC4", _glb.U8, _glb.ARRAY_BUFFER)
            prim["attributes"]["WEIGHTS_0"] = g.accessor([[1.0, 0.0, 0.0, 0.0]] * len(pos), "VEC4",
                                                         target=_glb.ARRAY_BUFFER)
        if d.material is not None:
            prim["material"] = gltf_material(g, model.materials[d.material], directory, stem, notes)
        prims.append(prim)
    if not prims:
        return stats
    mesh = g.add("meshes", {"name": name, "primitives": prims})
    props = {"mesh": mesh}
    if skinned:
        # joint i is bone i; after them, when vertices are loaded before any bone command (none in
        # the archive), the model root, whose matrix those use. Blender makes a bone of every
        # joint, so the scaled root is not one of them otherwise.
        ibm = [_glb.column_major(_glb.mat_inv_rigid(b)) for b in binds]
        if need_root_joint:
            ibm.append(_glb.column_major([[1, 0, 0, 0], [0, 1, 0, 0], [0, 0, 1, 0], [0, 0, 0, 1]]))
        props["skin"] = g.add("skins", {"name": f"{stem}.skin",
                                        "joints": joint_nodes + ([root_joint] if need_root_joint else []),
                                        "inverseBindMatrices": g.accessor(ibm, "MAT4")})
        stats["root_joint_used"] = need_root_joint
    g.node(name, parent=parent, **props)
    return stats


# ---------------------------------------------------------------- animations
def _lerp(a, b, f):
    return [x + f * (y - x) for x, y in zip(a, b)]


def _nlerp(a, b, f):
    """quat_nlerp (src/main/math.cpp): the shorter way round, not normalised."""
    if sum(x * y for x, y in zip(a, b)) > 0:
        return [x + f * (y - x) for x, y in zip(a, b)]
    return [x - f * (y + x) for x, y in zip(a, b)]


def wrapped_keys(keys: list, total: int, rot: bool) -> list:
    """The track's keys closed over the loop the way the samplers wrap: before the first key and
    after the last, the value runs from the last key to the first over
    gap = total - (last - first) frames. Adds a key at 0 (first > 0) and at `total` (last < total)."""
    if len(keys) < 2:
        return keys
    first_t, last_t = keys[0][0], keys[-1][0]
    gap = total - (last_t - first_t)
    f = 0.0 if gap == 0 else (total - last_t) / gap
    interp = _nlerp if rot else _lerp
    wrap = interp(list(keys[-1][1]), list(keys[0][1]), f)
    out = list(keys)
    if first_t > 0:
        out.insert(0, (0, wrap))
    if last_t < total:
        out.append((total, wrap))
    return out


def split_equal_times(keys: list) -> list:
    """Keys with equal times (35 tracks): the samplers look for the first key later than the
    time, so a run of equal keys is reached at its first and left from its last; the inner ones
    are never used. glTF needs increasing times: the first stays, the last moves 1/50 frame
    later (Blender merges keys less than 1/100 of its frames apart), the inner ones go."""
    out = []
    i = 0
    while i < len(keys):
        j = i
        while j + 1 < len(keys) and keys[j + 1][0] == keys[i][0]:
            j += 1
        out.append(keys[i])
        if j > i:
            out.append((keys[j][0] + 0.02, keys[j][1]))
        i = j + 1
    return out


def add_animations(g: _glb.Glb, aset: M.AnimSet, bones: list, joint_nodes: list, notes: list,
                   states: list | None = None) -> list:
    """One glTF animation per ADB entry, named `<state>/<name>` when the ODB's table gives
    animation i a state; returns the JSON description."""
    out = []
    for ai, an in enumerate(aset.anims):
        state = states[ai] if states and ai < len(states) else None
        speed = an.speed_raw or 30
        total = an.loop_frames or an.frames
        samplers, channels, tracks_json = [], [], []
        for p, b in enumerate(bones):
            ti = an.track_base + p
            if ti >= len(aset.tracks):
                notes.append(f"animation {an.name}: no track {ti} for bone {b.name}")
                break
            tr = aset.tracks[ti]
            tj = {"bone": b.name}
            for which, path in (("rot", "rotation"), ("pos", "translation")):
                keys = M.track_keys(aset, tr, which)
                tj[which] = [[t, list(v)] for t, v in M.track_keys(aset, tr, which, written=True)]
                if not keys:
                    continue
                times = [k[0] for k in keys]
                if any(times[i] > times[i + 1] for i in range(len(times) - 1)):
                    notes.append(f"animation {an.name}: bone {b.name} {which} key times decrease")
                    continue
                keys = wrapped_keys(keys, total, which == "rot")
                keys = split_equal_times(keys)
                vals, sign = [], 1
                for _, v in keys:
                    if which == "rot":
                        # signed as the game turns between two keys (quat_nlerp: the second
                        # one's sign changes at 0 too)
                        q = gltf_quat(v)
                        if vals and not sum(x * y for x, y in zip(v, last)) > 0:
                            sign = -sign
                        last = v
                        q = [sign * x for x in q]
                        # half a turn: an editor's rounding must not send it the other way
                        # round, so a little (less than the file's steps) of the key before
                        if vals and sum(x * y for x, y in zip(q, vals[-1])) < 0.003:
                            q = _glb.quat_norm([x + 0.003 * y for x, y in zip(q, vals[-1])])
                        vals.append(q)
                    else:
                        vals.append(list(v))
                ts = [k[0] / speed for k in keys]
                s = len(samplers)
                samplers.append({"input": g.accessor(ts, "SCALAR", minmax=True),
                                 "output": g.accessor(vals, "VEC4" if which == "rot" else "VEC3"),
                                 "interpolation": "LINEAR"})
                channels.append({"sampler": s, "target": {"node": joint_nodes[p], "path": path}})
            tracks_json.append(tj)
        meta = {"name": an.name, "frames": an.frames, "loopFrames": an.loop_frames, "speed": an.speed_raw,
                "velocity": list(an.vel), "position": None if an.pos is None else list(an.pos),
                "bounds": list(an.bounds)}
        if state:
            meta["state"] = state
        if channels:
            g.add("animations", {"name": f"{state}/{an.name}" if state else an.name, "samplers": samplers, "channels": channels,
                                 "extras": {k: v for k, v in meta.items() if k != "name"}})
        out.append({**meta, "tracks": tracks_json})
    _mark_places(aset, out)
    return out


def _mark_places(aset: M.AnimSet, anims: list):
    """`rotAt`/`posAt` on the few tracks whose keys the file has elsewhere than `M.pool_tracks`
    would put them (17 files: the exporter shared keys before rounding them)."""
    flat = [(an, tr) for an in anims for tr in an["tracks"]]
    while True:
        tracks = M.pool_tracks(anims)[3]
        for (an, tr), got, t in zip(flat, tracks, aset.tracks):
            if t.rot_count and got[0] != t.rot_start and "rotAt" not in tr:
                tr["rotAt"] = t.rot_start
                break
            if t.pos_count and got[3] != t.pos_start and "posAt" not in tr:
                tr["posAt"] = t.pos_start
                break
        else:
            return


# ---------------------------------------------------------------- ODB
_AS_NAMES = None


def anim_state_names() -> dict:
    global _AS_NAMES
    if _AS_NAMES is None:
        # the OBB animation-state names (gObbKeywords), then ODB.tsv's for the UI states
        _AS_NAMES = {**gol_bin.load_keys("ODB", "AnimState"), **gol_bin.load_keys("OBB", "AS")}
    return _AS_NAMES


def odb_json(o: M.Odb) -> dict:
    names = anim_state_names()
    table = None
    if o.table is not None:
        table = []
        for k in o.table:
            if isinstance(k, tuple):
                table.append({"token": k[0], "value": k[1]})
            else:
                table.append({"keyword": f"{k:#x}", "state": names.get(k)})
    recs = None if o.records is None else [
        {"name": r.name, "value": r.value, "position": list(r.pos), "forward": list(r.dir), "up": list(r.up)}
        for r in o.records]
    return {"animStates": table, "records": recs}


def odb_rotation(fwd, up) -> list | None:
    """glTF rotation of a record's orientation (GolOrientedEntity::setOrientation: rows
    forward, up x forward, up, after making up orthogonal to forward)."""
    n = math.sqrt(sum(x * x for x in fwd))
    if n == 0:
        return None
    f = [x / n for x in fwd]
    d = sum(a * b for a, b in zip(up, f))
    u = [a - d * b for a, b in zip(up, f)]
    n = math.sqrt(sum(x * x for x in u))
    if n == 0:
        return None
    u = [x / n for x in u]
    s = [u[1] * f[2] - u[2] * f[1], u[2] * f[0] - u[0] * f[2], u[0] * f[1] - u[1] * f[0]]
    # column-vector matrix: columns forward, side, up
    m = [[f[0], s[0], u[0]], [f[1], s[1], u[1]], [f[2], s[2], u[2]]]
    return mat3_quat(m)


def mat3_quat(m) -> list:
    tr = m[0][0] + m[1][1] + m[2][2]
    if tr > 0:
        s = math.sqrt(tr + 1.0) * 2
        q = [(m[2][1] - m[1][2]) / s, (m[0][2] - m[2][0]) / s, (m[1][0] - m[0][1]) / s, 0.25 * s]
    elif m[0][0] > m[1][1] and m[0][0] > m[2][2]:
        s = math.sqrt(1.0 + m[0][0] - m[1][1] - m[2][2]) * 2
        q = [0.25 * s, (m[0][1] + m[1][0]) / s, (m[0][2] + m[2][0]) / s, (m[2][1] - m[1][2]) / s]
    elif m[1][1] > m[2][2]:
        s = math.sqrt(1.0 + m[1][1] - m[0][0] - m[2][2]) * 2
        q = [(m[0][1] + m[1][0]) / s, 0.25 * s, (m[1][2] + m[2][1]) / s, (m[0][2] - m[2][0]) / s]
    else:
        s = math.sqrt(1.0 + m[2][2] - m[0][0] - m[1][1]) * 2
        q = [(m[0][2] + m[2][0]) / s, (m[1][2] + m[2][1]) / s, 0.25 * s, (m[1][0] - m[0][1]) / s]
    return _glb.quat_norm(q)


# ---------------------------------------------------------------- one set
def convert_set(directory: str, stem: str, files: dict, notes: list) -> tuple:
    """(glb bytes, json dict) of one model set."""
    g = _glb.Glb()
    root = g.node(stem, root=True, rotation=_glb.Z_UP_TO_Y_UP)
    info = {"directory": directory, "stem": stem, "files": {k: files[k] for k in sorted(files)}}
    model = M.read_gdb(jamfs.read(files["GDB"])) if "GDB" in files else None
    bones = M.read_sdb(jamfs.read(files["SDB"])) if "SDB" in files else None
    scale = model.scale if model is not None and model.has_scale else 1.0
    mroot = g.node(f"{stem}.model", parent=root, scale=[scale] * 3 if scale != 1.0 else None)
    joints = None
    if bones is not None:
        joints = add_skeleton(g, bones, mroot)
        info["skeleton"] = [{"name": b.name, "parent": b.parent_name, "position": list(b.pos),
                             "rotation": list(b.quat)} for b in bones]
    if model is not None:
        names = gol_bin.load_keys("GDB")
        info["modelData"] = add_mesh(g, model, bones, f"{stem}.mesh", directory, stem, mroot, joints, mroot, notes)
        info["model"] = {"materials": list(model.materials), "scale": model.scale if model.has_scale else None,
                         "vertexArray": model.vertex_kind, "vertices": model.written,
                         "faces": [list(f) for f in model.faces],
                         "commands": [[names[c[0]], *c[1:]] for c in model.command_list]}
    odb = M.read_odb(jamfs.read(files["ODB"])) if "ODB" in files else None
    states = None
    if odb is not None and odb.table is not None:
        states = [anim_state_names().get(k) if isinstance(k, int) else None for k in odb.table]
    if "ADB" in files:
        aset = M.read_adb(jamfs.read(files["ADB"]))
        info["animationData"] = {"offsets": len(aset.offsets), "rotations": len(aset.rotations),
                                 "times": len(aset.times), "tracks": len(aset.tracks)}
        if bones is None:
            notes.append("ADB without an SDB: animations in the JSON only")
            info["animations"] = [{"name": a.name, "trackBase": a.track_base, "frames": a.frames,
                                   "loopFrames": a.loop_frames, "speed": a.speed_raw} for a in aset.anims]
        else:
            info["animations"] = add_animations(g, aset, bones, joints, notes, states)
            if M.write_adb(info["animations"]) != jamfs.read(files["ADB"]):
                info["animationData"]["negativeBytes"] = True
    if odb is not None:
        o = odb
        info["odb"] = odb_json(o)
        if o.records:
            grp = g.node(f"{stem}.odb", parent=root)
            for r in o.records:
                g.node(r.name, parent=grp, translation=list(r.pos), rotation=odb_rotation(r.dir, r.up),
                       extras={"value": r.value})
    return g.bytes(), info


# the files a set's JSON makes: extension -> (its part of the JSON, the writer)
WRITERS = {"GDB": ("model", lambda j: M.write_gdb(j["model"])),
           "SDB": ("skeleton", lambda j: M.write_sdb(j["skeleton"])),
           "ADB": ("animations", lambda j: M.write_adb(j["animations"], j["animationData"].get("negativeBytes", False))),
           "ODB": ("odb", lambda j: M.write_odb(j["odb"]))}
ERRORS = (M.FormatError, _glb.GlbError, KeyError, TypeError, ValueError, IndexError, AttributeError, struct.error)


def _check_bones(j: dict):
    """Each animation needs a track per bone (CmbModelPartData: track base + bone)."""
    if j.get("skeleton") is not None:
        for a in j.get("animations", []):
            if len(a["tracks"]) != len(j["skeleton"]):
                raise M.FormatError(f"animation {a['name']}: {len(a['tracks'])} tracks for {len(j['skeleton'])} bones")


def _rebuild_set(job: tuple) -> tuple:
    """(problems, {path: bytes}, notes) of one set: the files its edited JSON makes, and those its
    edited .glb makes. every: all of them from the JSON, and the .glb read back and compared."""
    src, every, directory, stem, files = job
    import _import_glb as I
    jpath, gpath = src / directory / f"{stem}.json", src / directory / f"{stem}.glb"
    if not jpath.exists() and not gpath.exists():
        return [], {}, []
    label = f"{directory}/{stem}"
    problems, out, notes = [], {}, []
    glb, fresh = convert_set(directory, stem, files, [])
    edited = fresh
    if jpath.exists():
        try:
            j = json.loads(jpath.read_text())
            changed = [e for e, (part, _) in WRITERS.items()
                       if e in files and (every or json.dumps(j[part]) != json.dumps(fresh[part]))]
            if changed:
                _check_bones(j)
            for e in changed:
                out[files[e]] = WRITERS[e][1](j)
            edited = j
        except ERRORS as ex:
            return [f"{label}.json: {type(ex).__name__}: {ex}"], {}, []
    if not gpath.exists():
        return problems, out, notes
    data = gpath.read_bytes()
    try:
        if every:
            problems += [f"{label}.glb: {p}" for p in _check_glb(I, data, stem, fresh)]
        elif data != glb:
            # against the .glb the archive's files give: an editor's parts that differ from those
            parts = I.read_set(data, stem, fresh)
            notes += [f"{label}.glb: {n}" for n in parts.pop("notes", [])]
            for e, (part, write) in WRITERS.items():
                if part not in parts:
                    continue
                if files[e] in out:
                    problems.append(f"{label}: {e} edited in the .json and in the .glb: undo one")
                    continue
                out[files[e]] = write({**edited, **parts})
                if e == "GDB" and "bdb" in parts:  # only with its model
                    out[jamfs.find(f"{directory}/{stem}.BDB")] = M.write_bdb(parts["bdb"])
            _check_bones({**edited, **parts})
    except (I.ImportFailed, *ERRORS) as ex:
        return problems + [f"{label}.glb: {type(ex).__name__}: {ex}"], out if every else {}, notes
    return problems, out, notes


def _check_glb(I, data: bytes, stem: str, info: dict) -> list:
    """What reading an unedited .glb back gets wrong: nothing may count as changed, and the mesh
    and keys built anew from it must draw and play the same."""
    out = [f"unedited, but its {part} reads as changed" for part in I.read_set(data, stem, info)]
    new = I.read_set(data, stem, info, force=True)
    if "model" in new:
        bones = len(info["skeleton"]) if any(c[0] == "Bone" for c in info["model"]["commands"]) else None
        a, b = (M.read_gdb(M.write_gdb(m)) for m in (info["model"], new["model"]))
        if I.triangle_set(I.stored_triangles(a, bones)) != I.triangle_set(I.stored_triangles(b, bones)):
            out.append("the mesh built from it draws other triangles")
    if "bdb" in new:
        out += _check_leaves(I, stem, info, new)
    if "animations" in new:
        a = M.read_adb(M.write_adb(info["animations"], info["animationData"].get("negativeBytes", False)))
        b = M.read_adb(M.write_adb(new["animations"]))
        for an in a.anims:
            total = an.loop_frames or an.frames
            for k in range(len(info["skeleton"])):
                for which, tol in (("rot", 2.1 / 127), ("pos", 0.04)):
                    x, y = (M.track_keys(s, s.tracks[an.track_base + k], which) for s in (a, b))
                    if not I.same_motion(x, y, total, which == "rot", tol):
                        out.append(f"animation {an.name}: bone {info['skeleton'][k]['name']}: {which} keys differ")
    return out


def _check_leaves(I, stem: str, info: dict, new: dict) -> list:
    """A track's mesh built anew leaf by leaf: each leaf must draw the triangles it did."""
    import _bsp
    import volumes
    old = volumes.bdb_json(M.read_bdb(jamfs.read(jamfs.find(f"{info['directory']}/{stem}.BDB"))))
    drawn = []
    for model, tree in ((info["model"], old), (new["model"], new["bdb"])):
        tris = I.stored_triangles(M.read_gdb(M.write_gdb(model)), None)
        leaves: dict = {}
        for leaf, t in zip(_bsp.leaf_of_triangles(model, tree), tris):
            leaves.setdefault(leaf, []).append(t)
        drawn.append({k: I.triangle_set(v) for k, v in leaves.items()})
    out = [] if drawn[0] == drawn[1] else ["the BSP leaves built from it draw other triangles"]
    if any(old[k] != new["bdb"][k] for k in ("bounds", "visibleLeaves")):
        out.append("the BSP tree's boxes or visible lists changed")
    return out


def rebuild(src: Path, every: bool) -> tuple:
    """GDB, SDB, ADB and ODB files of the sets whose `<STEM>.json` or `<STEM>.glb` was edited
    (every=True: all, from the JSON; each .glb is read back too, and must give the same model). A
    track's edited .glb also makes its BDB."""
    r = Result()
    files = {}
    jobs = [(src, every, d, s, fs) for d, s, fs in sorted(model_sets())]
    for problems, out, notes in jamfs.parallel(_rebuild_set, jobs):
        r.problems += problems
        for n in notes:
            print(f"  models: {n}")
        files.update(out)
    r.summary = f"{len(jobs)} model sets"
    return r, files


def _extract_set(job: tuple) -> tuple:
    """Writes one set's .glb and .json; (problems, index row or None)."""
    out, directory, stem, files = job
    notes = []
    try:
        data, info = convert_set(directory, stem, files, notes)
        _glb.check(data)
    except Exception as e:  # noqa: BLE001 - every failure is reported
        return [f"{directory}/{stem}: {type(e).__name__}: {e}"], None
    info["notes"] = notes
    dest = out / directory / f"{stem}.glb"
    dest.parent.mkdir(parents=True, exist_ok=True)
    dest.write_bytes(data)
    (out / directory / f"{stem}.json").write_text(dumps(info) + "\n")
    m = info.get("modelData", {})
    row = "\t".join(str(x) for x in (
        directory, stem, ",".join(e for e in SET_EXTS + ("BBB",) if e in files),
        m.get("vertices", ""), m.get("triangles", ""), len(info.get("model", {}).get("materials", [])),
        len(info.get("skeleton", [])), m.get("skinned", ""), len(info.get("animations", [])),
        len((info.get("odb") or {}).get("records") or [])))
    return [f"{directory}/{stem}: {msg}" for msg in notes], row


def extract(out: Path) -> Result:
    r = Result()
    rows = ["directory\tstem\tfiles\tvertices\ttriangles\tmaterials\tbones\tskinned\tanimations\todb_records"]
    for problems, row in jamfs.parallel(_extract_set, [(out, d, s, fs) for d, s, fs in sorted(model_sets())]):
        r.problems += problems
        rows += [row] if row else []
    out.mkdir(parents=True, exist_ok=True)
    (out / "index.tsv").write_text("\n".join(rows) + "\n")
    r.summary = f"{len(rows) - 1} model sets"
    return r
