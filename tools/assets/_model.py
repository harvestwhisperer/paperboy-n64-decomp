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
parser would call parseError or read past the end.
"""
from __future__ import annotations

from dataclasses import dataclass, field

import numpy as np

import gol_bin

F32 = np.float32
F127 = F32(127.0)
F32X = F32(32.0)


class FormatError(Exception):
    pass


class _GameReader(gol_bin.Reader):
    """gol_bin.Reader whose float values are the f32 the game's readFloat returns."""

    def _flat(self, tok, raw):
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
    keywords: list = field(default_factory=list)    # top-level keywords in file order


def _read_vertices(p: Parser, kind: str) -> list:
    out = []
    if kind == "position":  # GdbVertexArray::read: beginArray, float triples
        n = p.begin_array()
        for _ in range(n):
            out.append(Vertex(tuple(p.read_float() for _ in range(3))))
        p.expect("}")
        return out
    p.expect("[")
    n = p.read_int()
    if n == 0:
        raise FormatError("empty vertex array (parseError 4)")
    p.expect("]")
    p.expect("{")
    for _ in range(n):
        pos = tuple(s16(p.read_float()) for _ in range(3))
        st = tuple(s16(p.read_float() * F127 * F32X) for _ in range(2))
        v = Vertex(pos, st)
        if kind == "color":
            v.color = tuple(u8(p.read_int()) for _ in range(4))
        elif kind == "lit":
            v.normal = tuple(s8(p.read_float() * F127) for _ in range(3))
        out.append(v)
    p.expect("}")
    return out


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
        if t in (0x31, 0x2D, 0x27) and cur is not None:
            words.append(cur)
            cur = None
        if t == 0x31:
            slot, start, count = p.read_int(), p.read_int(), p.read_int()
            if slot >= 0x20 or slot + count >= 0x21:
                raise FormatError(f"vertex load {slot} {start} {count} (parseError 0x11)")
            words.append((slot & 0x3F) << 22 | ((count - 1) & 0x3F) << 16 | start & 0xFFFF)
        elif t == 0x2D:
            start, count = p.read_int(), p.read_int()
            if count >= 0x100:
                raise FormatError(f"triangle run of {count} (parseError 0x11)")
            words.append(0x10000000 | (count & 0xFFF) << 16 | start & 0xFFFF)
        elif t == 0x2F:
            i = p.read_int()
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
            cur = 0x50000000 | p.read_int() & 0xFFFFFF
        elif t == 0x27:
            words.append(0x40000000 | p.read_int() & 0xFFFFFF)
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
            m.vertices = _read_vertices(p, m.vertex_kind)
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
            m.scale = float(p.read_float())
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
                    b.pos = tuple(float(p.read_float()) for _ in range(3))
                    b.has_pos = True
                elif k == 0x29:
                    b.quat = tuple(float(p.read_float()) for _ in range(4))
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
    pos: tuple = (0.0, 0.0, 0.0)          # 0x32
    keywords: list = field(default_factory=list)


@dataclass
class AnimSet:
    offsets: list = field(default_factory=list)    # 0x28 Vec3f
    rotations: list = field(default_factory=list)  # 0x29 Quat4b: (s8)(f * 127) x4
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
                    a.offsets = [tuple(float(p.read_float()) for _ in range(3)) for _ in range(n)]
                elif k == 0x29:
                    a.rotations = [tuple(s8(p.read_float() * F127) for _ in range(4)) for _ in range(n)]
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
                        an.vel = tuple(float(p.read_float()) for _ in range(3))
                    elif k == 0x31:
                        an.bounds = tuple(float(p.read_float()) for _ in range(4))
                    elif k == 0x32:
                        an.pos = tuple(float(p.read_float()) for _ in range(3))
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


def track_keys(a: AnimSet, tr: Track, which: str) -> list:
    """[(time, value)] of a track's rotation ("rot") or offset ("pos") keys."""
    if which == "rot":
        return [(a.times[tr.rot_time + j], quat_b(a.rotations[tr.rot_start + j])) for j in range(tr.rot_count)]
    return [(a.times[tr.pos_time + j], a.offsets[tr.pos_start + j]) for j in range(tr.pos_count)]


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
    records: list = field(default_factory=list)  # 0x2D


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
                        v = tuple(float(p.read_float()) for _ in range(3))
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
            b.vertices = [tuple(float(p.read_float()) for _ in range(3)) for _ in range(n)]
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
                    vals = [float(p.read_float()) for _ in range(4)]
                    normal, d = tuple(vals[:3]), vals[3]
                else:
                    k30 = F32(1.0) / F32(1 << 30)
                    normal = tuple(float(F32(p.read_int()) * k30) for _ in range(3))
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
        v = [float(p.read_float()) for _ in range(6)]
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
                                 tuple(float(p.read_float()) for _ in range(4)))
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
                v = [float(p.read_float()) for _ in range(6)]
                b.bounds.append((tuple(v[:3]), tuple(v[3:])))
            p.expect("}")
        elif t == 0x2B:
            n = p.begin_array()
            b.vis = [p.read_int() & 0xFFFF for _ in range(n)]
            p.expect("}")
        else:
            raise FormatError(f"unknown BDB keyword {t!r} (parseError 0)")
    return b
