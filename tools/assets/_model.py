"""Readers for the model family's token files, replaying the game's parsers (`docs/resources.md`,
token files; notes in research/assets/models.md):

    GDB  model            GolModelBase::load (src/main/gol_model_base.cpp), N64Model's vertex
                          readers (n64_model.cpp, n64_*vertex_array.cpp), readCommands
    SDB  skeleton         GolSkeletonBase::load / readBlock (src/seg2/gol_skeleton_base.cpp)
    ADB  animations       GolAnimationTable::load (src/main/gol_animation_table.cpp),
                          CmbModelPartTrackData::read, CmbModelPartData::read
    ODB  object database  Odb_Read (src/seg2/odb_reader.cpp)
    BVB  bounding volume  GolBoundingVolume::load (src/seg2/gol_bounding_volume.cpp)
    BBB  part boxes       Bbb_Read (src/seg2/bbb_reader.cpp)
    BDB  BSP tree         BspTree::load (src/seg2/bsp_tree.cpp)

Each `read_<ext>(data)` returns plain dataclasses with the values the game stores (f32 maths
and integer conversions as the reader does them), and raises FormatError where the game's
parser would call parseError or read past the end. What the file says beyond that (a vertex's
floats before the game's s16 conversion, names longer than 8 characters) is kept beside it.

Each `write_<ext>(json)` is the reverse, from the converted JSON (the `models` and `volumes`
kinds), compiled as the original exporter did (`_gamedata.Writer`, gol_bin.STRUCTS).
"""
from __future__ import annotations

from dataclasses import dataclass, field

import numpy as np

import gol_bin
from _gamedata import FormatError, Writer

F32 = np.float32
F127 = F32(127.0)
F32X = F32(32.0)


class _GameReader(gol_bin.Reader):
    """gol_bin.Reader whose float values are the f32 the game's readFloat returns."""

    norm = None  # the signed value / 127 of the last float if it was a NORMB (its writer's number)

    def _flat(self, tok, raw):
        self.norm = round(s8(raw[0]) / 127, 6) if tok == gol_bin.NORMB else None
        if tok == gol_bin.NORMB:
            return ("float", F32(raw[0]) * F32(0.007874015719))
        if tok in (gol_bin.FIX12, gol_bin.FIX5, gol_bin.SHORTF, gol_bin.FLOAT):
            return ("float", F32(gol_bin.value(tok, raw)))
        return super()._flat(tok, raw)


class Parser:
    """The GolFileParser calls the readers use."""

    def __init__(self, data: bytes):
        self.r = _GameReader(data)

    def next(self):
        return self.r.next()

    def token(self):
        """nextToken: a keyword value, a punctuation character, a ("str"/"int"/"float", v)
        pair, or None at the end."""
        k, v = self.r.next()
        if k == "key":
            return v
        if k in ("{", "}", "[", "]"):
            return k
        if k is None:
            return None
        return (k, v)

    def expect(self, want):
        t = self.token()
        if t != want:
            raise FormatError(f"expected {want!r}, got {t!r}")

    def read_int(self) -> int:
        k, v = self.r.next()
        if k != "int":
            raise FormatError(f"expected an int, got {k} {v!r}")
        return v

    def read_float(self) -> F32:
        k, v = self.r.next()
        if k != "float":
            raise FormatError(f"expected a float, got {k} {v!r}")
        return F32(v)

    def read_dec(self) -> float:
        """readFloat, as the shortest decimal that gives the same f32."""
        return float(str(self.read_float()))

    def read_both(self) -> tuple:
        """readFloat's value, and the number the exporter wrote: they differ for a negative
        NORMB, which the game reads unsigned (-3/127 as 253/127)."""
        f = self.read_float()
        dec = float(str(f))
        return f, dec if self.r.norm is None else self.r.norm

    def read_str(self) -> str:
        k, v = self.r.next()
        if k != "str":
            raise FormatError(f"expected a string, got {k} {v!r}")
        return v

    def begin_array(self) -> int:
        """beginArray: [ n ] {"""
        self.expect("[")
        n = self.read_int()
        self.expect("]")
        self.expect("{")
        return n

    def at_end(self) -> bool:
        k = self.r.next()
        if k[0] is None:
            return True
        self.r.push_back(k)
        return False


def s16(x) -> int:
    """(s16) of a float: truncation, then the low 16 bits."""
    v = int(np.trunc(np.float64(x))) & 0xFFFF
    return v - 0x10000 if v & 0x8000 else v


def s8(x) -> int:
    v = int(np.trunc(np.float64(x))) & 0xFF
    return v - 0x100 if v & 0x80 else v


def u8(x) -> int:
    return int(x) & 0xFF


# ================================================================ GDB
# vertex array keywords -> N64Model's array class (n64_model.cpp readTexVertices etc.)
GDB_VERTEX_KINDS = {0x28: "tex", 0x29: "lit", 0x2A: "color", 0x34: "position"}


@dataclass
class Vertex:
    pos: tuple                       # as stored: s16 for the N64 arrays, f32 for 0x34
    st: tuple = (0, 0)               # s10.5 texture coordinates: (s16)(f * 127 * 32)
    color: tuple = (255, 255, 255, 255)
    normal: tuple | None = None      # lit vertices: (s8)(f * 127) x3


@dataclass
class Model:
    materials: list = field(default_factory=list)   # names (8 characters)
    scale: float = 1.0                               # 0x33, GolModelBase::unk40
    has_scale: bool = False
    vertex_kind: str = ""
    vertices: list = field(default_factory=list)
    faces: list = field(default_factory=list)       # (a, b, c) vertex-buffer slots
    commands: list = field(default_factory=list)    # the 32-bit words readCommands stores
    command_count: int = 0                           # the array count in the file
    written: list = field(default_factory=list)     # the vertices' numbers as the file has them
    command_list: list = field(default_factory=list)  # the file's commands: (keyword, int...)
    keywords: list = field(default_factory=list)    # top-level keywords in file order


# a vertex's numbers in the file: how many floats, then ints
VERTEX_FORM = {"tex": (5, 0), "lit": (8, 0), "color": (5, 4), "position": (3, 0)}


def make_vertex(kind: str, v: list) -> Vertex:
    """The vertex the game stores for the numbers `v` (N64*VertexArray::read; GdbVertexArray
    keeps the floats)."""
    if kind == "position":
        return Vertex(tuple(v))
    out = Vertex(tuple(s16(x) for x in v[:3]), tuple(s16(F32(x) * F127 * F32X) for x in v[3:5]))
    if kind == "color":
        out.color = tuple(u8(x) for x in v[5:9])
    elif kind == "lit":
        out.normal = tuple(s8(F32(x) * F127) for x in v[5:8])
    return out


def _read_vertices(p: Parser, kind: str) -> list:
    """The vertices' numbers as written, a list per vertex."""
    n = p.begin_array()
    if n == 0 and kind != "position":
        raise FormatError("empty vertex array (parseError 4)")
    floats, ints = VERTEX_FORM[kind]
    out = [[p.read_dec() for _ in range(floats)] + [p.read_int() for _ in range(ints)] for _ in range(n)]
    p.expect("}")
    return out


# draw commands: keyword -> int arguments
COMMAND_ARGS = {0x31: 3, 0x2D: 2, 0x2F: 1, 0x30: 0, 0x32: 1, 0x27: 1}


def _read_commands(p: Parser, m: Model):
    """GolModelBase::readCommands: the command words. Opcodes (top nibble): 0 load vertices,
    1 triangles, 4 material, 5 bone matrix, 6 end."""
    n = p.begin_array()
    m.command_count = n
    words = []
    cur = None   # a pending bone word (the game's "dirty" slot)
    stack = []
    for _ in range(n):
        t = p.token()
        if t in COMMAND_ARGS:
            args = [p.read_int() for _ in range(COMMAND_ARGS[t])]
            m.command_list.append((t, *args))
        if t in (0x31, 0x2D, 0x27) and cur is not None:
            words.append(cur)
            cur = None
        if t == 0x31:
            slot, start, count = args
            if slot >= 0x20 or slot + count >= 0x21:
                raise FormatError(f"vertex load {slot} {start} {count} (parseError 0x11)")
            words.append((slot & 0x3F) << 22 | ((count - 1) & 0x3F) << 16 | start & 0xFFFF)
        elif t == 0x2D:
            start, count = args
            if count >= 0x100:
                raise FormatError(f"triangle run of {count} (parseError 0x11)")
            words.append(0x10000000 | (count & 0xFFF) << 16 | start & 0xFFFF)
        elif t == 0x2F:
            i = args[0]
            if len(stack) >= 10:
                raise FormatError("bone stack overflow (parseError 0x12)")
            stack.append(i)
            cur = 0x50000000 | i & 0xFFFFFF
        elif t == 0x30:
            if not stack:
                raise FormatError("bone stack underflow (parseError 0x12)")
            stack.pop()
            # the game reloads refStack[depth - 1] after the decrement (the entry below)
            cur = 0x50000000 | (stack[-1] if stack else 0) & 0xFFFFFF
        elif t == 0x32:
            cur = 0x50000000 | args[0] & 0xFFFFFF
        elif t == 0x27:
            words.append(0x40000000 | args[0] & 0xFFFFFF)
        else:
            raise FormatError(f"unknown command {t!r} (parseError 0)")
    if p.token() != "}":
        raise FormatError("command list not closed (parseError 6)")
    m.commands = words


def read_gdb(data: bytes) -> Model:
    """GolModelBase::load with N64Model's vertex readers."""
    p = Parser(data)
    m = Model()
    seen_mat = seen_cmd = False
    while (t := p.token()) is not None:
        m.keywords.append(t)
        if t == 0x27:
            if seen_mat:
                raise FormatError("second material table (parseError 0x12)")
            seen_mat = True
            n = p.begin_array()
            m.materials = [p.read_str()[:8] for _ in range(n)]
            p.expect("}")
        elif t in GDB_VERTEX_KINDS:
            if m.vertex_kind:
                raise FormatError("second vertex array (parseError 0x12)")
            m.vertex_kind = GDB_VERTEX_KINDS[t]
            m.written = _read_vertices(p, m.vertex_kind)
            m.vertices = [make_vertex(m.vertex_kind, v) for v in m.written]
        elif t == 0x2D:
            if m.faces:
                raise FormatError("second index array (parseError 0x12)")
            n = p.begin_array()
            m.faces = [tuple(u8(p.read_int()) for _ in range(3)) for _ in range(n)]
            if p.token() != "}":
                raise FormatError("index array not closed")
        elif t == 0x2E:
            if seen_cmd:
                raise FormatError("second command list (parseError 0x12)")
            seen_cmd = True
            _read_commands(p, m)
        elif t == 0x33:
            m.scale = p.read_dec()
            m.has_scale = True
        else:
            raise FormatError(f"unknown GDB keyword {t!r} (parseError 0)")
    return m


@dataclass
class Draw:
    """One run of triangles: material index, corners as (vertex index, bone or None)."""
    material: int | None
    corners: list


def model_draws(m: Model, bone_count: int | None) -> list:
    """Replays the command words the way N64Model::buildSkinnedDisplayList draws them: a vertex
    load fills buffer slots, a triangle run reads slots, a bone word selects the matrix for later
    loads (ignored when the bone is >= bone_count, as the game skips it), 6 ends the list.
    bone_count None: no skeleton (buildDisplayList, bone words ignored)."""
    slots = [None] * 64
    bone = None
    mat = None
    draws = []
    for w in m.commands:
        op = w & 0x70000000
        if op == 0:
            slot, count, start = (w >> 22) & 0x3F, ((w >> 16) & 0x3F) + 1, w & 0xFFFF
            if start + count > len(m.vertices):
                raise FormatError(f"vertex load {start}+{count} past {len(m.vertices)} vertices")
            for k in range(count):
                slots[slot + k] = (start + k, bone)
        elif op == 0x10000000:
            start, count = w & 0xFFFF, (w >> 16) & 0xFFF
            if start + count > len(m.faces):
                raise FormatError(f"triangles {start}+{count} past {len(m.faces)} faces")
            corners = []
            for f in m.faces[start:start + count]:
                for s in f:
                    if slots[s] is None:
                        raise FormatError(f"triangle uses empty vertex slot {s}")
                    corners.append(slots[s])
            if draws and draws[-1].material == mat:
                draws[-1].corners += corners
            else:
                draws.append(Draw(mat, corners))
        elif op == 0x40000000:
            mat = w & 0xFFFF
            if mat >= len(m.materials):
                raise FormatError(f"material {mat} of {len(m.materials)}")
        elif op == 0x50000000:
            if bone_count is not None and (w & 0xFFFF) < bone_count:
                bone = w & 0xFFFF
        elif op == 0x60000000:
            break
    return draws


# ================================================================ SDB
@dataclass
class Bone:
    name: str
    pos: tuple = (0.0, 0.0, 0.0)
    quat: tuple = (0.0, 0.0, 0.0, 1.0)  # as stored: x, y, z, w (setRotation normalises)
    parent: int | None = None
    parent_name: str | None = None
    has_pos: bool = False
    has_rot: bool = False


def read_sdb(data: bytes) -> list:
    """GolSkeletonBase::load / readBlock. The game reads every 0x27 block into the same
    skeleton (a later one replaces the earlier); the archive's files have one."""
    p = Parser(data)
    bones = []
    while (t := p.token()) is not None:
        if t != 0x27:
            raise FormatError(f"unknown SDB keyword {t!r} (parseError 0)")
        n = p.begin_array()
        bones = []
        names = {}
        for i in range(n):
            p.expect(0x27)
            b = Bone(p.read_str()[:8])
            # GolNameTable: the name -> transform lookup
            names.setdefault(b.name, i)
            p.expect("{")
            while (k := p.token()) != "}":
                if k == 0x28:
                    b.pos = tuple(p.read_dec() for _ in range(3))
                    b.has_pos = True
                elif k == 0x29:
                    b.quat = tuple(p.read_dec() for _ in range(4))
                    b.has_rot = True
                elif k == 0x2A:
                    b.parent_name = p.read_str()[:8]
                    if b.parent_name not in names:
                        raise FormatError(f"bone {b.name}: parent {b.parent_name} not yet defined (parseError 0xE)")
                    b.parent = names[b.parent_name]
                elif k is None:
                    raise FormatError("truncated bone")
                # other tokens: the game's switch has no default
            bones.append(b)
        p.expect("}")
    return bones


# ================================================================ ADB
@dataclass
class Track:
    rot_start: int
    rot_time: int
    rot_count: int
    pos_start: int
    pos_time: int
    pos_count: int


@dataclass
class Anim:
    name: str
    track_base: int = 0        # 0x2B CmbModelPartData::field20
    frames: int = 0            # 0x2D field24: length (non-looping play ends at frames - 1)
    loop_frames: int = 0       # 0x2E field26: loop length (wrapValue)
    speed_raw: int = 0         # 0x2F: speed = raw * 0.001 (time units per update step)
    vel: tuple = (0.0, 0.0, 0.0)          # 0x30
    bounds: tuple = (0.0, 0.0, 0.0, 5e36)  # 0x31 centre, radius
    pos: tuple | None = None              # 0x32 (absent: 0 0 0)
    keywords: list = field(default_factory=list)


@dataclass
class AnimSet:
    offsets: list = field(default_factory=list)    # 0x28 Vec3f
    rotations: list = field(default_factory=list)  # 0x29 Quat4b: (s8)(f * 127) x4
    written: dict = field(default_factory=dict)    # "pos", "rot": both arrays as the exporter wrote them
    times: list = field(default_factory=list)      # 0x2A u16
    tracks: list = field(default_factory=list)     # 0x2B
    anims: list = field(default_factory=list)      # 0x2C


def read_adb(data: bytes) -> AnimSet:
    p = Parser(data)
    a = AnimSet()
    while (t := p.token()) is not None:
        if t == 0x27:  # CmbModelPartTrackData::read
            p.expect("{")
            while (k := p.token()) != "}":
                n = None
                if k in (0x28, 0x29, 0x2A):
                    n = p.begin_array()
                if k == 0x28:
                    vals = [[p.read_both() for _ in range(3)] for _ in range(n)]
                    a.offsets = [tuple(float(str(f)) for f, _ in v) for v in vals]
                    a.written["pos"] = [tuple(w for _, w in v) for v in vals]
                elif k == 0x29:
                    vals = [[p.read_both() for _ in range(4)] for _ in range(n)]
                    a.rotations = [tuple(s8(f * F127) for f, _ in q) for q in vals]
                    a.written["rot"] = [tuple(w for _, w in q) for q in vals]
                elif k == 0x2A:
                    a.times = [p.read_int() & 0xFFFF for _ in range(n)]
                else:
                    raise FormatError(f"unknown track-data keyword {k!r} (parseError 0)")
                p.expect("}")
        elif t == 0x2B:  # GolAnimationTable::readTracks
            n = p.begin_array()
            a.tracks = [Track(*(p.read_int() for _ in range(6))) for _ in range(n)]
            p.expect("}")
        elif t == 0x2C:  # GolAnimationTable::readAnims
            n = p.begin_array()
            a.anims = []
            for _ in range(n):
                if p.token() != 0x2C:
                    raise FormatError("animation without its keyword (parseError 0x13)")
                an = Anim(p.read_str()[:8])
                p.expect("{")
                while (k := p.token()) != "}":
                    an.keywords.append(k)
                    if k == 0x2B:
                        an.track_base = p.read_int()
                    elif k == 0x2D:
                        an.frames = p.read_int() & 0xFFFF
                    elif k == 0x2E:
                        an.loop_frames = p.read_int() & 0xFFFF
                    elif k == 0x2F:
                        an.speed_raw = p.read_int()
                    elif k == 0x30:
                        an.vel = tuple(p.read_dec() for _ in range(3))
                    elif k == 0x31:
                        an.bounds = tuple(p.read_dec() for _ in range(4))
                    elif k == 0x32:
                        an.pos = tuple(p.read_dec() for _ in range(3))
                    else:
                        raise FormatError(f"unknown animation keyword {k!r} (parseError 0)")
                a.anims.append(an)
            p.expect("}")
        else:
            raise FormatError(f"unknown ADB keyword {t!r} (parseError 0)")
    for i, an in enumerate(a.anims):
        if an.track_base < 0:
            raise FormatError(f"animation {an.name}: track base {an.track_base}")
    for i, tr in enumerate(a.tracks):
        if tr.rot_count and (tr.rot_start + tr.rot_count > len(a.rotations) or tr.rot_time + tr.rot_count > len(a.times)):
            raise FormatError(f"track {i}: rotation keys out of range")
        if tr.pos_count and (tr.pos_start + tr.pos_count > len(a.offsets) or tr.pos_time + tr.pos_count > len(a.times)):
            raise FormatError(f"track {i}: offset keys out of range")
    return a


def quat_b(q4) -> tuple:
    """CmbModelPartTrackData::getRotation: four s8 / 127."""
    k = F32(1.0) / F127
    return tuple(float(F32(c) * k) for c in q4)


def game_rot(raw) -> tuple:
    """The bytes the game stores for a rotation key's file bytes: (s8)(f * 127) of the decoded
    floats truncates, so some end one unit nearer to 0."""
    return tuple(s8(F32(x & 0xFF) * F32(0.007874015719) * F127) for x in raw)


def track_keys(a: AnimSet, tr: Track, which: str, written: bool = False) -> list:
    """[(time, value)] of a track's rotation ("rot") or offset ("pos") keys: the game's values,
    or (`written`) the exporter's, which `write_adb` takes."""
    start, time, count = ((tr.rot_start, tr.rot_time, tr.rot_count) if which == "rot" else
                          (tr.pos_start, tr.pos_time, tr.pos_count))
    if written:
        vals = a.written[which]
    else:
        vals = a.rotations if which == "rot" else a.offsets
    return [(a.times[time + j], quat_b(vals[start + j]) if which == "rot" and not written else vals[start + j])
            for j in range(count)]


# ================================================================ ODB
@dataclass
class OdbRecord:
    name: str = ""
    value: int = 0                       # 0x2F OdbRecord::unk8
    pos: tuple = (0.0, 0.0, 0.0)         # 0x30 the part object's position
    dir: tuple = (0.0, 0.0, 0.0)         # 0x31 its forward vector
    up: tuple = (0.0, 0.0, 0.0)          # 0x32 its up vector
    keywords: list = field(default_factory=list)


@dataclass
class Odb:
    table: list | None = None            # 0x2C: the animation-state keyword of each animation index
                                         # (a value token: (its token type, value))
    records: list | None = None          # 0x2D


def read_odb(data: bytes) -> Odb:
    """Odb_Read: 0x2C [n] { keyword ... } (TokenList::setAt(keyword, index)); 0x2D [n] { { 0x2E
    name 0x2F int 0x30 xyz 0x31 xyz 0x32 xyz } ... }; 0x2B ignored, other keywords skipped."""
    p = Parser(data)
    o = Odb()
    while (t := p.token()) is not None:
        if t == 0x2C:
            n = p.begin_array()
            o.table = []
            for _ in range(n):
                k = p.token()
                if isinstance(k, tuple):
                    # nextToken returns the token type for a value: a string stores 2 (TOKEN_STRING)
                    k = {"str": (2, k[1]), "int": (4, k[1]), "float": (3, k[1])}[k[0]]
                elif not isinstance(k, int):
                    raise FormatError(f"animation-state table entry {k!r}")
                o.table.append(k)
            p.expect("}")
        elif t == 0x2D:
            n = p.begin_array()
            o.records = []
            for _ in range(n):
                p.expect("{")
                r = OdbRecord()
                while (k := p.token()) != "}":
                    r.keywords.append(k)
                    if k == 0x2E:
                        r.name = p.read_str()[:8]
                    elif k == 0x2F:
                        r.value = p.read_int()
                    elif k in (0x30, 0x31, 0x32):
                        v = tuple(p.read_dec() for _ in range(3))
                        setattr(r, {0x30: "pos", 0x31: "dir", 0x32: "up"}[k], v)
                    elif k is None:
                        raise FormatError("truncated record")
                o.records.append(r)
            p.expect("}")
        elif t == 0x2B:
            pass
        else:
            raise FormatError(f"unexpected ODB token {t!r}")
    return o


# ================================================================ BVB
@dataclass
class BvNode:
    children: tuple       # front, back: node index, 0xFFFF solid leaf, 0xFFFE empty leaf
    normal: tuple
    face_start: int
    face_count: int
    d: float | None = None  # the float form's fourth value (the game does not keep it)


@dataclass
class Bvb:
    materials: list = field(default_factory=list)
    vertices: list = field(default_factory=list)
    faces: list = field(default_factory=list)   # (v0, v1, v2, material)
    nodes: list = field(default_factory=list)
    node_form: int = 0


def read_bvb(data: bytes) -> Bvb:
    """GolBoundingVolume::load: 0x27 materials, 0x34 vertices, 0x2D faces, 0x8B nodes (float
    normals), 0x8E nodes (normals as ints / 2^30)."""
    p = Parser(data)
    b = Bvb()
    while (t := p.token()) is not None:
        if t == 0x27:
            n = p.begin_array()
            b.materials = [p.read_str()[:8] for _ in range(n)]
            p.expect("}")
        elif t == 0x34:
            n = p.begin_array()
            b.vertices = [tuple(p.read_dec() for _ in range(3)) for _ in range(n)]
            p.expect("}")
        elif t == 0x2D:
            n = p.begin_array()
            b.faces = [tuple(p.read_int() & 0xFFFF for _ in range(4)) for _ in range(n)]
            p.expect("}")
        elif t in (0x8B, 0x8E):
            b.node_form = t
            n = p.begin_array()
            b.nodes = []
            for _ in range(n):
                ch = []
                for _ in range(2):
                    if t == 0x8B:
                        k = p.token()
                        if isinstance(k, tuple) and k[0] == "int":
                            ch.append(k[1] & 0xFFFF)
                        elif k == 0x8C:
                            ch.append(0xFFFF)
                        elif k == 0x8D:
                            ch.append(0xFFFE)
                        else:
                            raise FormatError(f"node child {k!r} (parseError 0)")
                    else:
                        v = p.read_int()
                        if v < -2:
                            raise FormatError(f"node child {v} (parseError 0)")
                        ch.append({-1: 0xFFFF, -2: 0xFFFE}.get(v, v & 0xFFFF))
                if t == 0x8B:
                    vals = [p.read_dec() for _ in range(4)]
                    normal, d = tuple(vals[:3]), vals[3]
                else:
                    # the game keeps (f32)n * 2^-30; n / 2^30 here is exact (a double holds it)
                    normal = tuple(p.read_int() / (1 << 30) for _ in range(3))
                    d = None
                b.nodes.append(BvNode(tuple(ch), normal, p.read_int() & 0xFFFF, p.read_int() & 0xFFFF, d))
            p.expect("}")
        else:
            raise FormatError(f"unknown BVB keyword {t!r} (parseError 0)")
    for i, f in enumerate(b.faces):
        if max(f[:3]) >= len(b.vertices) or f[3] >= len(b.materials):
            raise FormatError(f"face {i} out of range")
    for i, nd in enumerate(b.nodes):
        if nd.face_count and nd.face_start + nd.face_count > len(b.faces):
            raise FormatError(f"node {i}: faces out of range")
        for c in nd.children:
            if c < 0xFFFE and c >= len(b.nodes):
                raise FormatError(f"node {i}: child {c} out of range")
    return b


# ================================================================ BBB
def read_bbb(data: bytes) -> list:
    """Bbb_Read: 0x27 [n] { n x (min xyz, max xyz) } -> [(min, max)]."""
    p = Parser(data)
    p.expect(0x27)
    n = p.begin_array()
    out = []
    for _ in range(n):
        v = [p.read_dec() for _ in range(6)]
        out.append((tuple(v[:3]), tuple(v[3:])))
    p.expect("}")
    if not p.at_end():
        raise FormatError("data after the box list (the game stops reading)")
    return out


# ================================================================ BDB
@dataclass
class BspNode:
    leaf: bool
    parent: int | None
    front: int | None = None         # split: child nodes (None: 0xFFFF)
    back: int | None = None
    plane: tuple = ()                # split: nx ny nz d (front: n.p + d >= 0)
    first: int = 0                   # leaf: the run of the model's command words it draws
    count: int = 0
    bound: int = -1                  # leaf: index into bounds, -1 none
    vis_start: int = 0               # leaf: its run of the visible-leaf list
    vis_count: int = 0


@dataclass
class Bdb:
    nodes: list = field(default_factory=list)
    bounds: list = field(default_factory=list)   # (min xyz, max xyz)
    vis: list = field(default_factory=list)      # node indices
    root: int = 0


def read_bdb(data: bytes) -> Bdb:
    """BspTree::load: 0x27 nodes (0x28 split, 0x29 leaf), 0x2A leaf bounds, 0x2B visible lists."""
    p = Parser(data)
    b = Bdb()
    while (t := p.token()) is not None:
        if t == 0x27:
            n = p.begin_array()
            b.nodes = []
            for i in range(n):
                k = p.token()
                if k == 0x28:
                    par, fr, bk = p.read_int(), p.read_int(), p.read_int()
                    if fr < 0 and bk < 0:
                        raise FormatError(f"node {i}: no child (parseError 0x11)")
                    nd = BspNode(False, None if par < 0 else par & 0xFFFF, None if fr < 0 else fr & 0xFFFF,
                                 None if bk < 0 else bk & 0xFFFF,
                                 tuple(p.read_dec() for _ in range(4)))
                elif k == 0x29:
                    par = p.read_int()
                    vals = [p.read_int() for _ in range(5)]
                    nd = BspNode(True, None if par < 0 else par & 0xFFFF, first=vals[0], count=vals[1],
                                 bound=s16(vals[2]), vis_start=s16(vals[3]), vis_count=s16(vals[4]))
                else:
                    raise FormatError(f"node {i}: {k!r} (parseError 0)")
                if nd.parent is None:
                    b.root = i
                b.nodes.append(nd)
            p.expect("}")
        elif t == 0x2A:
            n = p.begin_array()
            b.bounds = []
            for _ in range(n):
                v = [p.read_dec() for _ in range(6)]
                b.bounds.append((tuple(v[:3]), tuple(v[3:])))
            p.expect("}")
        elif t == 0x2B:
            n = p.begin_array()
            b.vis = [p.read_int() & 0xFFFF for _ in range(n)]
            p.expect("}")
        else:
            raise FormatError(f"unknown BDB keyword {t!r} (parseError 0)")
    return b


# ================================================================ writers: BVB, BBB, BDB
_LEAF = {"solid": -1, "empty": -2}


def _list_block(w: Writer, key: int, items: list, put):
    """`key [ n ] { item ... }`"""
    w.key(key)
    w.begin_array(len(items))
    for it in items:
        put(it)
    w.punct("}")


def write_bvb(j: dict) -> bytes:
    """GolBoundingVolume::load's file from the `volumes` JSON: `materials`, `vertices`, `faces`
    (v0 v1 v2 material), `nodes` in the `nodeForm` (`fixed`: the archive's)."""
    w = Writer("BVB")
    _list_block(w, 0x27, j["materials"], lambda m: w.str(m["name"]))
    _list_block(w, 0x34, j["vertices"], w.vec)
    for i, f in enumerate(j["faces"]):
        if len(f) != 4 or not all(0 <= v < len(j["vertices"]) for v in f[:3]) or not 0 <= f[3] < len(j["materials"]):
            raise FormatError(f"face {i}: {f}")
    _list_block(w, 0x2D, j["faces"], lambda f: [w.int(v) for v in f])
    fixed = {"fixed": True, "float": False}[j["nodeForm"]]

    def node(n):
        for c in (n["front"], n["back"]):
            if c not in _LEAF and not (isinstance(c, int) and 0 <= c < len(j["nodes"])):
                raise FormatError(f"node child {c!r}")
            if fixed:
                w.int(_LEAF.get(c, c))
            elif c in _LEAF:
                w.key({"solid": 0x8C, "empty": 0x8D}[c])
            else:
                w.int(c)
        if fixed:
            for v in n["normal"]:
                w.int(round(v * (1 << 30)))
        else:
            w.vec(list(n["normal"]) + [n["d"]], 4)
        if not 0 <= n["faceStart"] <= n["faceStart"] + n["faceCount"] <= len(j["faces"]):
            raise FormatError(f"node faces {n['faceStart']}+{n['faceCount']} of {len(j['faces'])}")
        w.int(n["faceStart"])
        w.int(n["faceCount"])

    _list_block(w, 0x8E if fixed else 0x8B, j["nodes"], node)
    return w.bytes()


def write_bbb(j: dict) -> bytes:
    """Bbb_Read's file from the `volumes` JSON: `boxes`, each `min` and `max`."""
    w = Writer("BBB")
    _list_block(w, 0x27, j["boxes"], lambda b: (w.vec(b["min"]), w.vec(b["max"])))
    return w.bytes()


def write_bdb(j: dict) -> bytes:
    """BspTree::load's file from the `volumes` JSON: `nodes` (splits with `front`, `back`,
    `plane`; leaves with `first`, `count`, `bound`, `vis_start`, `vis_count`), `bounds`,
    `visibleLeaves`."""
    w = Writer("BDB")

    def link(v):
        if v is not None and not 0 <= v < len(j["nodes"]):
            raise FormatError(f"node {v} of {len(j['nodes'])}")
        w.int(-1 if v is None else v)

    def node(n):
        w.key(0x29 if n["leaf"] else 0x28)
        link(n["parent"])
        if n["leaf"]:
            for k in ("first", "count", "bound", "vis_start", "vis_count"):
                w.int(n[k])
        else:
            link(n["front"])
            link(n["back"])
            w.vec(n["plane"], 4)

    _list_block(w, 0x27, j["nodes"], node)
    _list_block(w, 0x2A, j["bounds"], lambda b: (w.vec(b["min"]), w.vec(b["max"])))
    _list_block(w, 0x2B, j["visibleLeaves"], w.int)
    return w.bytes()


# ================================================================ writers: GDB, SDB, ADB, ODB
def _key_names(ext: str, context: str = "") -> dict:
    return {n: k for k, n in gol_bin.load_keys(ext, context).items()}


def write_gdb(j: dict) -> bytes:
    """GolModelBase::load's file from a model set's `model` JSON: `materials`, `scale` (null:
    absent), `vertices` in the `vertexArray` form (colour: x y z s t r g b a; the game keeps
    (s16)xyz and (s16)(st * 4064)), `faces` (vertex-buffer slots) and `commands`."""
    kind = j["vertexArray"]
    names = _key_names("GDB")
    commands = [(names[c[0]], *c[1:]) for c in j["commands"]]
    _check_commands(commands, j)
    w = Writer("GDB")
    _list_block(w, 0x27, j["materials"], w.str)
    if j["scale"] is not None:
        w.key(0x33)
        w.float(j["scale"])
    floats, ints = VERTEX_FORM[kind]

    def vertex(v):
        if len(v) != floats + ints:
            raise FormatError(f"{kind} vertex with {len(v)} numbers")
        w.vec(v[:floats], floats)
        for x in v[floats:]:
            w.int(x)

    _list_block(w, {v: k for k, v in GDB_VERTEX_KINDS.items()}[kind], j["vertices"], vertex)
    _list_block(w, 0x2D, j["faces"], lambda f: [w.int(v) for v in _three(f)])

    def command(c):
        w.key(c[0])
        for a in c[1:]:
            w.int(a)

    _list_block(w, 0x2E, commands, command)
    return w.bytes()


def _three(f):
    if len(f) != 3:
        raise FormatError(f"face {f!r}")
    return f


def _check_commands(commands: list, j: dict):
    """The limits the reader checks, and the ranges it does not."""
    for c in commands:
        if len(c) - 1 != COMMAND_ARGS.get(c[0], -1):
            raise FormatError(f"command {c!r}")
        if c[0] == 0x31 and (c[1] + c[3] > 32 or c[3] < 1 or c[2] + c[3] > len(j["vertices"])):
            raise FormatError(f"vertex load {c[1:]}: 32 slots, {len(j['vertices'])} vertices")
        if c[0] == 0x2D and (c[2] >= 0x100 or c[1] + c[2] > len(j["faces"])):
            raise FormatError(f"triangles {c[1:]}: at most 255 of {len(j['faces'])} faces")
        if c[0] == 0x27 and c[1] >= len(j["materials"]):
            raise FormatError(f"material {c[1]} of {len(j['materials'])}")


def write_sdb(bones: list) -> bytes:
    """GolSkeletonBase::load's file from the `skeleton` JSON: `name`, `position`, `rotation`
    (x y z w as stored), `parent` (a bone before it, or null)."""
    w = Writer("SDB")
    seen = set()

    def bone(b):
        w.key(0x27)
        w.str(b["name"])
        w.punct("{")
        w.key(0x28)
        w.vec(b["position"])
        w.key(0x29)
        w.vec(b["rotation"], 4)
        if b["parent"] is not None:
            if b["parent"][:8] not in seen:
                raise FormatError(f"bone {b['name']}: parent {b['parent']} is not before it")
            w.key(0x2A)
            w.str(b["parent"])
        seen.add(b["name"][:8])
        w.punct("}")

    _list_block(w, 0x27, bones, bone)
    return w.bytes()


class _Pool:
    """A key array the tracks share: the exporter puts a run of keys where the array already has
    it (its first place), else at the end."""

    def __init__(self):
        self.items = []
        self.at = {}  # item -> its places

    def add(self, run: list, want: int | None = None) -> int:
        """The run's place. `want`: where the file has it when that is not the first place (the
        exporter compared keys before rounding them); used while it still holds or ends there."""
        if not run:
            return 0
        n = len(run)
        if want is not None and want < len(self.items) and self.items[want:want + n] == run:
            return want
        if want != len(self.items):
            for i in self.at.get(run[0], ()):
                if self.items[i:i + n] == run:
                    return i
        start = len(self.items)
        for k, x in enumerate(run):
            self.at.setdefault(x, []).append(start + k)
        self.items += run
        return start


def rot_raw(q) -> tuple:
    """A rotation key's bytes (s8, 1/127 units) from its JSON values. -127 has no NORMB (`_fit`:
    the key would lose its precision); the opposite quaternion is the same rotation."""
    raw = tuple(round(x * 127) for x in q)
    if len(raw) != 4 or any(not -127 <= x <= 127 for x in raw):
        raise FormatError(f"rotation {q!r}")
    return tuple(-x for x in raw) if -127 in raw else raw


def rot_for(q) -> list:
    """JSON values for a rotation: the bytes that come nearest once the game has truncated them
    (`game_rot`)."""
    out = []
    for x in q:
        r = round(x * 127)
        near = [c for c in (r, r - 1, r + 1) if -127 <= c <= 127]
        out.append(round(min(near, key=lambda c: abs(game_rot((c,))[0] - x * 127)) / 127, 6))
    return out


def pool_tracks(anims: list) -> tuple:
    """(rotations, offsets, times, tracks) of the animations' per-bone keys, shared as the
    exporter shares them: per track its rotation keys, their times, its offsets, their times.
    An array with no keys gets one that nothing uses."""
    rots, offs, times = _Pool(), _Pool(), _Pool()
    tracks = []
    for an in anims:
        for tr in an["tracks"]:
            rec = []
            for pool, keys, conv, want in ((rots, tr["rot"], rot_raw, tr.get("rotAt")),
                                           (offs, tr["pos"], lambda v: tuple(map(float, v)), tr.get("posAt"))):
                start = pool.add([conv(v) for _, v in keys], want)
                rec += [start, times.add([t for t, _ in keys]), len(keys)]
            tracks.append(tuple(rec))
    return (rots.items or [(0, 0, 0, 127)], offs.items or [(0.0, 0.0, 0.0)], times.items or [0], tracks)


def write_adb(anims: list, negative_bytes: bool = False) -> bytes:
    """GolAnimationTable::load's file from the `animations` JSON: per animation `name`, `frames`,
    `loopFrames`, `speed`, `velocity`, `position` (null: absent), `bounds`, and `tracks`, one per
    bone in skeleton order: `rot` [[frame, [x, y, z, w]]...], `pos` [[frame, [x, y, z]]...].
    The key arrays, the track list and the track bases follow from those (`pool_tracks`).

    `negative_bytes`: write four offsets in a row that all lie in -1..1 as NORMB bytes even when
    one is negative, as the exporter did; the game reads those wrong (-0.04 as 1.98)."""
    counts = {len(a["tracks"]) for a in anims}
    if len(counts) > 1:
        raise FormatError(f"animations with {sorted(counts)} tracks: each needs one per bone")
    for a in anims:
        for tr in a["tracks"]:
            for keys in (tr["rot"], tr["pos"]):
                ts = [t for t, _ in keys]
                if ts != sorted(ts) or any(not isinstance(t, int) or not 0 <= t <= 0xFFFF for t in ts):
                    raise FormatError(f"animation {a['name']}: bone {tr['bone']}: key frames {ts}")
    rots, offs, times, tracks = pool_tracks(anims)
    w = Writer("ADB")
    w.key(0x27)
    w.punct("{")
    start = len(w.toks)
    _list_block(w, 0x28, offs, w.vec)
    if not negative_bytes:
        w.toks[start:] = [("float+", v) if k == "float" else (k, v) for k, v in w.toks[start:]]
    _list_block(w, 0x29, rots, lambda q: w.vec([x / 127 for x in q], 4))
    _list_block(w, 0x2A, times, w.int)
    w.punct("}")
    _list_block(w, 0x2B, tracks, lambda t: [w.int(x) for x in t])

    def anim(i):
        a = anims[i]
        w.key(0x2C)
        w.str(a["name"])
        w.punct("{")
        for key, v in ((0x2D, a["frames"]), (0x2E, a["loopFrames"]), (0x2F, a["speed"])):
            w.key(key)
            w.int(v)
        w.key(0x30)
        w.vec(a["velocity"])
        if a["position"] is not None:
            w.key(0x32)
            w.vec(a["position"])
        w.key(0x31)
        w.vec(a["bounds"], 4)
        w.key(0x2B)
        w.int(i * len(a["tracks"]))
        w.punct("}")

    _list_block(w, 0x2C, range(len(anims)), anim)
    return w.bytes()


def write_odb(j: dict) -> bytes:
    """Odb_Read's file from the `odb` JSON: `animStates` (null: absent; per animation index its
    `keyword`, or the value token the file has there) and `records` (null: absent)."""
    w = Writer("ODB")
    if j["animStates"] is not None:
        def state(s):
            if "token" in s:
                w.value({2: "str", 3: "float", 4: "int"}[s["token"]], s["value"])
            else:
                w.key(int(s["keyword"], 16))
        _list_block(w, 0x2C, j["animStates"], state)
    if j["records"] is not None:
        def record(r):
            w.punct("{")
            w.key(0x2E)
            w.str(r["name"])
            w.key(0x2F)
            w.int(r["value"])
            for key, f in ((0x30, "position"), (0x31, "forward"), (0x32, "up")):
                w.key(key)
                w.vec(r[f])
            w.punct("}")
        _list_block(w, 0x2D, j["records"], record)
    return w.bytes()
