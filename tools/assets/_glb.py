"""A small glTF 2.0 binary (.glb) writer for the model kinds, with a structure check.

No dependencies beyond the standard library. `Glb` collects nodes, meshes, materials, skins,
animations and their accessors in one buffer; `bytes()` packs the container. `check(data)`
parses a .glb back and verifies what a loader relies on (chunk layout, buffer views inside the
buffer, accessor sizes and bounds, index ranges, node/mesh/skin references, POSITION min/max),
since no viewer is available here.

Axes: the game's world is z up (`TrackObj::load` gives entities up = (0, 0, 1),
`GolOrientedEntity::setOrientation` rows = forward, up x forward, up); glTF is y up. The kinds
put the game's coordinates under one node rotated -90 degrees about x (`Z_UP_TO_Y_UP`), so the
data keeps the game's numbers.
"""
from __future__ import annotations

import json
import math
import struct

FLOAT, U8, U16, U32 = 5126, 5121, 5123, 5125
ARRAY_BUFFER, ELEMENT_ARRAY_BUFFER = 34962, 34963
TRIANGLES, LINES = 4, 1
REPEAT, CLAMP_TO_EDGE, NEAREST, LINEAR = 10497, 33071, 9728, 9729
Z_UP_TO_Y_UP = [-math.sqrt(0.5), 0.0, 0.0, math.sqrt(0.5)]  # (x, y, z) -> (x, z, -y)

_WIDTH = {"SCALAR": 1, "VEC2": 2, "VEC3": 3, "VEC4": 4, "MAT4": 16}
_FMT = {FLOAT: "f", U8: "B", U16: "H", U32: "I"}
_SIZE = {FLOAT: 4, U8: 1, U16: 2, U32: 4}


class Glb:
    def __init__(self, generator: str = "paperboy-decomp tools/assets"):
        self.j: dict = {"asset": {"version": "2.0", "generator": generator},
                        "scene": 0, "scenes": [{"nodes": []}], "nodes": []}
        self.bin = bytearray()
        self._keys: dict = {}

    # ------------------------------------------------------------ objects
    def add(self, key: str, obj: dict) -> int:
        self.j.setdefault(key, []).append(obj)
        return len(self.j[key]) - 1

    def view(self, data: bytes, target: int | None = None, stride: int | None = None) -> int:
        while len(self.bin) % 4:
            self.bin.append(0)
        v = {"buffer": 0, "byteOffset": len(self.bin), "byteLength": len(data)}
        if target is not None:
            v["target"] = target
        if stride:
            v["byteStride"] = stride
        self.bin += data
        return self.add("bufferViews", v)

    def accessor(self, values: list, kind: str, comp: int = FLOAT, target: int | None = None,
                 minmax: bool = False, normalized: bool = False) -> int:
        """An accessor of `values` (rows of width `kind`, or scalars). Vertex attributes of
        1- and 2-byte components get rows padded to 4 bytes (a byteStride)."""
        w = _WIDTH[kind]
        flat = [x for v in values for x in (v if w > 1 else (v,))]
        data = struct.pack(f"<{len(flat)}{_FMT[comp]}", *flat)
        esz = _SIZE[comp] * w
        stride = None
        if target == ARRAY_BUFFER and esz % 4:
            pad = -esz % 4
            data = b"".join(data[i:i + esz] + b"\0" * pad for i in range(0, len(data), esz))
            stride = esz + pad
        acc = {"bufferView": self.view(data, target, stride), "componentType": comp,
               "count": len(values), "type": kind}
        if normalized:
            acc["normalized"] = True
        if minmax and values:
            cols = list(zip(*values)) if w > 1 else [values]
            acc["min"] = [min(c) for c in cols]
            acc["max"] = [max(c) for c in cols]
        return self.add("accessors", acc)

    def node(self, name: str, parent: int | None = None, root: bool = False, **props) -> int:
        n = {"name": name}
        n.update({k: v for k, v in props.items() if v is not None})
        i = self.add("nodes", n)
        if parent is not None:
            self.j["nodes"][parent].setdefault("children", []).append(i)
        elif root:
            self.j["scenes"][0]["nodes"].append(i)
        return i

    def once(self, key, make) -> int:
        """`make()` the first time `key` is seen; its index after that."""
        if key not in self._keys:
            self._keys[key] = make()
        return self._keys[key]

    def png_texture(self, key, png: bytes, name: str = "", wrap_s: int = REPEAT, wrap_t: int = REPEAT,
                    filt: int = LINEAR) -> int:
        def make():
            img = self.add("images", {"bufferView": self.view(png), "mimeType": "image/png",
                                      **({"name": name} if name else {})})
            smp = self.add("samplers", {"magFilter": filt, "minFilter": filt, "wrapS": wrap_s, "wrapT": wrap_t})
            return self.add("textures", {"source": img, "sampler": smp})
        return self.once(("tex", key), make)

    def bytes(self) -> bytes:
        while len(self.bin) % 4:
            self.bin.append(0)
        j = dict(self.j)
        if self.bin:
            j["buffers"] = [{"byteLength": len(self.bin)}]
        js = json.dumps(j, separators=(",", ":")).encode()
        js += b" " * (-len(js) % 4)
        total = 12 + 8 + len(js) + (8 + len(self.bin) if self.bin else 0)
        out = struct.pack("<4sII", b"glTF", 2, total) + struct.pack("<I4s", len(js), b"JSON") + js
        if self.bin:
            out += struct.pack("<I4s", len(self.bin), b"BIN\0") + bytes(self.bin)
        return out


# ---------------------------------------------------------------- math (column vectors)
def quat_mat(q) -> list:
    """3x3 rotation (rows) of a unit quaternion [x, y, z, w] (column-vector convention)."""
    x, y, z, w = q
    return [[1 - 2 * (y * y + z * z), 2 * (x * y - w * z), 2 * (x * z + w * y)],
            [2 * (x * y + w * z), 1 - 2 * (x * x + z * z), 2 * (y * z - w * x)],
            [2 * (x * z - w * y), 2 * (y * z + w * x), 1 - 2 * (x * x + y * y)]]


def trs(t, q) -> list:
    """4x4 (rows) of translation t then rotation q."""
    r = quat_mat(q)
    return [r[0] + [t[0]], r[1] + [t[1]], r[2] + [t[2]], [0.0, 0.0, 0.0, 1.0]]


def mat_mul(a, b) -> list:
    return [[sum(a[i][k] * b[k][j] for k in range(4)) for j in range(4)] for i in range(4)]


def mat_apply(m, v) -> list:
    return [m[i][0] * v[0] + m[i][1] * v[1] + m[i][2] * v[2] + m[i][3] for i in range(3)]


def mat_inv_rigid(m) -> list:
    """Inverse of a rotation + translation matrix."""
    r = [[m[j][i] for j in range(3)] for i in range(3)]
    t = [-sum(r[i][k] * m[k][3] for k in range(3)) for i in range(3)]
    return [r[0] + [t[0]], r[1] + [t[1]], r[2] + [t[2]], [0.0, 0.0, 0.0, 1.0]]


def column_major(m) -> list:
    return [m[r][c] for c in range(4) for r in range(4)]


def quat_norm(q) -> list:
    n = math.sqrt(sum(x * x for x in q)) or 1.0
    return [x / n for x in q]


# ---------------------------------------------------------------- check
class GlbError(Exception):
    pass


def check(data: bytes) -> dict:
    """Parse a .glb and check its structure; returns the JSON. Raises GlbError."""
    if len(data) < 20 or data[:4] != b"glTF":
        raise GlbError("not a glb")
    _, ver, total = struct.unpack_from("<4sII", data)
    if ver != 2 or total != len(data):
        raise GlbError(f"header: version {ver}, length {total} != {len(data)}")
    jlen, jtype = struct.unpack_from("<I4s", data, 12)
    if jtype != b"JSON" or jlen % 4:
        raise GlbError("JSON chunk")
    j = json.loads(data[20:20 + jlen])
    pos = 20 + jlen
    binc = b""
    if pos < len(data):
        blen, btype = struct.unpack_from("<I4s", data, pos)
        if btype != b"BIN\0" or pos + 8 + blen != len(data) or blen % 4:
            raise GlbError("BIN chunk")
        binc = data[pos + 8:pos + 8 + blen]
    bufs = j.get("buffers", [])
    if bufs and bufs[0]["byteLength"] > len(binc):
        raise GlbError("buffer longer than the BIN chunk")
    views = j.get("bufferViews", [])
    for i, v in enumerate(views):
        if v["byteOffset"] + v["byteLength"] > bufs[v["buffer"]]["byteLength"]:
            raise GlbError(f"bufferView {i} outside the buffer")
    accs = j.get("accessors", [])
    vals = []
    for i, a in enumerate(accs):
        v = views[a["bufferView"]]
        w = _WIDTH[a["type"]]
        esz = _SIZE[a["componentType"]] * w
        stride = v.get("byteStride", esz)
        need = a.get("byteOffset", 0) + stride * (a["count"] - 1) + esz if a["count"] else 0
        if need > v["byteLength"]:
            raise GlbError(f"accessor {i}: {need} bytes > view {v['byteLength']}")
        if a["componentType"] == FLOAT and (v["byteOffset"] + a.get("byteOffset", 0)) % 4:
            raise GlbError(f"accessor {i} misaligned")
        rows = []
        base = v["byteOffset"] + a.get("byteOffset", 0)
        for k in range(a["count"]):
            rows.append(struct.unpack_from(f"<{w}{_FMT[a['componentType']]}", binc, base + k * stride))
        if any(x != x for r in rows for x in r):
            raise GlbError(f"accessor {i} holds NaN")
        if "min" in a:
            for c in range(w):
                lo = min(r[c] for r in rows)
                hi = max(r[c] for r in rows)
                if not (math.isclose(lo, a["min"][c], rel_tol=1e-5, abs_tol=1e-5)
                        and math.isclose(hi, a["max"][c], rel_tol=1e-5, abs_tol=1e-5)):
                    raise GlbError(f"accessor {i}: min/max differ from the data")
        vals.append(rows)
    nnodes = len(j.get("nodes", []))
    for m in j.get("meshes", []):
        for p in m["primitives"]:
            attrs = p["attributes"]
            if "POSITION" not in attrs or "min" not in accs[attrs["POSITION"]]:
                raise GlbError(f"mesh {m.get('name')}: POSITION without min/max")
            n = accs[attrs["POSITION"]]["count"]
            for k, a in attrs.items():
                if accs[a]["count"] != n:
                    raise GlbError(f"mesh {m.get('name')}: {k} count {accs[a]['count']} != {n}")
            if "indices" in p:
                idx = vals[p["indices"]]
                if idx and max(r[0] for r in idx) >= n:
                    raise GlbError(f"mesh {m.get('name')}: index out of range")
                if p.get("mode", TRIANGLES) == TRIANGLES and len(idx) % 3:
                    raise GlbError(f"mesh {m.get('name')}: index count not a multiple of 3")
            if "material" in p and p["material"] >= len(j.get("materials", [])):
                raise GlbError("bad material index")
            if "JOINTS_0" in attrs:
                nj = None
                for nd in j["nodes"]:
                    if nd.get("mesh") is not None and j["meshes"][nd["mesh"]] is m and "skin" in nd:
                        nj = len(j["skins"][nd["skin"]]["joints"])
                if nj is not None and max(x for r in vals[attrs["JOINTS_0"]] for x in r) >= nj:
                    raise GlbError("joint index out of range")
    seen_child = set()
    for i, nd in enumerate(j.get("nodes", [])):
        for c in nd.get("children", []):
            if not 0 <= c < nnodes or c in seen_child or c == i:
                raise GlbError(f"node {i}: bad child {c}")
            seen_child.add(c)
        if "mesh" in nd and nd["mesh"] >= len(j.get("meshes", [])):
            raise GlbError(f"node {i}: bad mesh")
        if "skin" in nd and nd["skin"] >= len(j.get("skins", [])):
            raise GlbError(f"node {i}: bad skin")
        if "rotation" in nd and not math.isclose(sum(x * x for x in nd["rotation"]), 1.0, abs_tol=1e-4):
            raise GlbError(f"node {i}: rotation not unit")
    for s in j.get("skins", []):
        if any(not 0 <= x < nnodes for x in s["joints"]):
            raise GlbError("skin joint out of range")
        if "inverseBindMatrices" in s and accs[s["inverseBindMatrices"]]["count"] != len(s["joints"]):
            raise GlbError("inverseBindMatrices count")
    for a in j.get("animations", []):
        for ch in a["channels"]:
            smp = a["samplers"][ch["sampler"]]
            if accs[smp["input"]]["count"] != accs[smp["output"]]["count"]:
                raise GlbError(f"animation {a.get('name')}: input/output counts differ")
            if "min" not in accs[smp["input"]]:
                raise GlbError("animation input without min/max")
            t = [r[0] for r in vals[smp["input"]]]
            if any(t[k] >= t[k + 1] for k in range(len(t) - 1)):
                raise GlbError(f"animation {a.get('name')}: times not increasing")
            if not 0 <= ch["target"]["node"] < nnodes:
                raise GlbError("animation target node")
    return j


# ---------------------------------------------------------------- reading
_COMP = {5120: ("b", 127.0), 5121: ("B", 255.0), 5122: ("h", 32767.0), 5123: ("H", 65535.0), 5125: ("I", 1.0),
         5126: ("f", 1.0)}


class Doc:
    """A .glb from any writer: its JSON, accessor values, and the nodes' world matrices."""

    def __init__(self, data: bytes):
        if len(data) < 20 or data[:4] != b"glTF":
            raise GlbError("not a .glb file")
        jlen, jtype = struct.unpack_from("<I4s", data, 12)
        if jtype != b"JSON":
            raise GlbError("no JSON chunk")
        self.j = json.loads(data[20:20 + jlen])
        pos = 20 + jlen
        self.bin = b""
        if pos + 8 <= len(data):
            blen, btype = struct.unpack_from("<I4s", data, pos)
            if btype == b"BIN\0":
                self.bin = data[pos + 8:pos + 8 + blen]
        self.nodes = self.j.get("nodes", [])
        self.parent = {c: i for i, n in enumerate(self.nodes) for c in n.get("children", [])}
        self._world: dict = {}

    def values(self, index: int) -> list:
        """An accessor's rows (tuples), normalized integers as floats."""
        a = self.j["accessors"][index]
        if "sparse" in a or "bufferView" not in a:
            raise GlbError(f"accessor {index}: sparse or empty accessors are not supported")
        v = self.j["bufferViews"][a["bufferView"]]
        if self.j["buffers"][v["buffer"]].get("uri"):
            raise GlbError("external buffers are not supported: export a single .glb")
        fmt, top = _COMP[a["componentType"]]
        w = _WIDTH[a["type"]]
        row = struct.Struct(f"<{w}{fmt}")
        stride = v.get("byteStride") or row.size
        base = v.get("byteOffset", 0) + a.get("byteOffset", 0)
        rows = [row.unpack_from(self.bin, base + k * stride) for k in range(a["count"])]
        if a.get("normalized"):
            rows = [tuple(max(x / top, -1.0) for x in r) for r in rows]
        return rows

    def local(self, i: int) -> list:
        """A node's local matrix (4x4 rows, column vectors)."""
        n = self.nodes[i]
        if "matrix" in n:
            m = n["matrix"]
            return [[m[c * 4 + r] for c in range(4)] for r in range(4)]
        m = trs(n.get("translation", (0, 0, 0)), quat_norm(n.get("rotation", (0, 0, 0, 1))))
        s = n.get("scale", (1, 1, 1))
        return [[m[r][c] * (s[c] if c < 3 else 1) for c in range(4)] for r in range(4)]

    def world(self, i: int) -> list:
        if i not in self._world:
            m = self.local(i)
            self._world[i] = mat_mul(self.world(self.parent[i]), m) if i in self.parent else m
        return self._world[i]

    def find(self, name: str) -> int | None:
        return next((i for i, n in enumerate(self.nodes) if n.get("name") == name), None)

    def under(self, i: int) -> list:
        """Every node below node i, parents first."""
        out = []
        for c in self.nodes[i].get("children", []):
            out += [c] + self.under(c)
        return out


def mat_inv(m) -> list:
    """Inverse of an affine matrix (rotation, scale, translation)."""
    a = [r[:3] for r in m[:3]]
    det = (a[0][0] * (a[1][1] * a[2][2] - a[1][2] * a[2][1]) - a[0][1] * (a[1][0] * a[2][2] - a[1][2] * a[2][0])
           + a[0][2] * (a[1][0] * a[2][1] - a[1][1] * a[2][0]))
    if not det:
        raise GlbError("a node with scale 0")
    inv = [[(a[(c + 1) % 3][(r + 1) % 3] * a[(c + 2) % 3][(r + 2) % 3]
             - a[(c + 1) % 3][(r + 2) % 3] * a[(c + 2) % 3][(r + 1) % 3]) / det for c in range(3)] for r in range(3)]
    t = [-sum(inv[r][k] * m[k][3] for k in range(3)) for r in range(3)]
    return [inv[0] + [t[0]], inv[1] + [t[1]], inv[2] + [t[2]], [0.0, 0.0, 0.0, 1.0]]


def mat_scale(m) -> float:
    """The scale of a matrix (the mean of its columns' lengths)."""
    return sum(math.sqrt(sum(m[r][c] ** 2 for r in range(3))) for c in range(3)) / 3


def mat_rotation(m) -> list:
    """The 3x3 rotation (rows) of a matrix, its scale divided out."""
    n = [math.sqrt(sum(m[r][c] ** 2 for r in range(3))) or 1.0 for c in range(3)]
    return [[m[r][c] / n[c] for c in range(3)] for r in range(3)]
