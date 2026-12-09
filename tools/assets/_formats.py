"""The small game-data token formats replayed into JSON: OCB, SCB, UDB, PGB, DMB, EDB, HDB, HLB.

Each `read_<ext>(data)` follows its reader in src/ call for call (cited per function); fields
the code stores without a known use keep the struct member's name (`unk7C`). Keyword names:
tools/assets/keywords/<EXT>.tsv. Notes: research/assets/levels.md.
"""
from __future__ import annotations

import re

import gol_bin
from _gamedata import FormatError, Keys, Parser, Writer

OCB_KEYS, UDB_KEYS, DMB_KEYS, EDB_KEYS, HDB_KEYS = (Keys(e) for e in ("OCB", "UDB", "DMB", "EDB", "HDB"))
YES, NO = 0x76, 0x43


def _end(p, what):
    if not p.at_end():
        raise FormatError(f"{what}: data after the end")


# ------------------------------------------------------------------ OCB
class KeyNames(Keys):
    """A format's keyword names both ways, for the writers. `order(ids)` is a record's keywords
    in file order as the text its JSON keeps (`"order": "Name Model0 Kind ..."`), `parse_order`
    its reverse; a keyword without a name is `k<hex>`/`x<hex4>` (Keys.name)."""

    def __init__(self, ext):
        super().__init__(ext)
        self._inv = {}

    def id(self, name, context=""):
        for ctx in (context, ""):
            if ctx not in self._inv:
                self.name(0, ctx)  # loads the context
                self._inv[ctx] = {n: v for v, n in self._ctx[ctx].items()}
            if name in self._inv[ctx]:
                return self._inv[ctx][name]
        if isinstance(name, str) and len(name) in (3, 5) and name[0] in "kx":
            try:
                return int(name[1:], 16)
            except ValueError:
                pass
        raise FormatError(f"{self.ext}: no keyword named {name!r}")

    def order(self, ids):
        return " ".join(self.name(k) for k in ids)

    def parse_order(self, text, what):
        if not isinstance(text, str):
            raise FormatError(f"{what}: no `order` (its keywords in file order)")
        return [self.id(w) for w in text.split()]


class Fields:
    """A record's JSON fields as a writer takes them: a missing one is an error, and so is a
    field of the format's `source` set that no keyword of the record's order took (`done`)."""

    def __init__(self, d, what):
        self.d, self.what, self.used = d, what, set()

    def __getitem__(self, f):
        if f not in self.d:
            raise FormatError(f"{self.what}: a keyword of its order needs the field {f!r}")
        self.used.add(f)
        return self.d[f]

    def done(self, source):
        extra = [f for f in self.d if f in source and f not in self.used]
        if extra:
            raise FormatError(f"{self.what}: no keyword in its order for {', '.join(extra)}")


def any_value(tok):
    """A token the reader skips unread, as JSON: its value; a keyword as {"key": id}."""
    k, v = tok
    if k == "key" or v is None:
        return {"key": v} if k == "key" else {"punct": k}
    return v


def write_any(w, v):
    if isinstance(v, dict) and "key" in v:
        w.key(v["key"])
    elif isinstance(v, dict) and "punct" in v:
        w.punct(v["punct"])
    elif isinstance(v, str):
        w.str(v)
    elif isinstance(v, float):
        w.float(v)
    else:
        w.int(v)


def from_map(m, v, what):
    """The keyword a reader mapped to `v` (m: keyword -> value); `"0x.. (ignored)"` as written."""
    if isinstance(v, str):
        try:
            return int(v.split()[0], 16)
        except ValueError:
            pass
    for k, x in m.items():
        if x == v and not isinstance(v, bool):
            return k
    raise FormatError(f"{what}: no keyword for {v!r}")


# ObjectDesc::unk64, the class makeObject (game_object_manager) and buildElements (ui_manager)
# build; Ocb_Read's 0x2B switch
OCB_CLASS = {0x2C: 20, 0x51: 9, 0x77: 18, 0x65: 13, 0x6E: 15, 0x42: 4, 0x6A: 14, 0x70: 16,
             0x5E: 11, 0x62: 12, 0x2D: 1, 0x54: 10, 0x4A: 6, 0x30: 2, 0x41: 3, 0x72: 17,
             0x7E: 21, 0x49: 5, 0x71: 22, 0x4F: 8, 0x32: 23, 0x33: 24, 0x81: 7, 0x82: 25,
             0x83: 26, 0x84: 27, 0x74: 28, 0x57: 29, 0x3F: 30, 0x2A: 31, 0x56: 32}
# ObjectDesc::kind (0x3E) and unk60 (0x78)
OCB_KIND = {0x29: 1, 0x36: 2, 0x5D: 4, 0x7D: 8, 0x73: 5, 0x4C: 3, 0x42: 9}
OCB_UNK60 = {0x27: 1, 0x67: 6, 0x48: 5, 0x40: 3, 0x7F: 9, 0x31: 2, 0x75: 7, 0x79: 8, 0x46: 4,
             0x80: 10}
# ObjectDesc::flags bits the file sets (game_object, track_obj, scripted_object, forward_motion,
# static_world_object)
DESC_FLAGS = ((0x1, "followsGround"), (0x2, "notUpright"), (0x400, "hasBbb"), (0x800, "flag800"),
              (0x1000, "house"), (0x2000, "noGroundTilt"), (0x4000, "fewParts"),
              (0x8000, "fullSize"))
OCB_NAMES = KeyNames("OCB")
# Ocb_Read's fields by keyword: names[variant][part]; strings; ints; tokens it skips; Yes/No
# fields (the JSON keeps the value keyword's name: "Yes", "No")
OCB_MODELS = {0x58: (0, 0), 0x59: (0, 1), 0x68: (1, 0), 0x69: (1, 1), 0x63: (2, 0), 0x64: (2, 1)}
OCB_STRS = {0x6C: "spawn", 0x5B: "script", 0x5C: "soundBank", 0x44: "comment", 0x3D: "unused3D"}
OCB_INTS = {0x6B: "spawnCount", 0x52: "unk7C", 0x53: "unk7D", 0x55: "unk70", 0x6D: "unk78",
            0x2F: "unk74", 0x60: "points", 0x45: "brightness"}
OCB_ANY = {0x38: "unused38", 0x4E: "unused4E"}
OCB_YESNO = {0x4D: "unk80", 0x5F: "passThrough", 0x28: "unk88", 0x61: "unk8C",
             0x37: "followsGround", 0x5A: "upright", 0x50: "fullSize", 0x66: "hasBbb",
             0x3A: "unk3A", 0x3B: "house", 0x3C: "noGroundTilt"}
OCB_SOURCE = {*OCB_STRS.values(), *OCB_INTS.values(), *OCB_ANY.values(), *OCB_YESNO.values(),
              "kind", "unk60", "class"}


def desc_flags(v):
    out = [n for b, n in DESC_FLAGS if v & b]
    rest = v & ~sum(b for b, _ in DESC_FLAGS)
    if rest:
        out.append(f"{rest:#x}")
    return out


def _ocb_yesno(k, t, flags):
    """Ocb_Read's Yes/No cases: flags after keyword k with value t."""
    if k == 0x5A:
        return flags | 2 if t == NO else flags & ~2
    if k == 0x50:
        return flags & ~0x8000 if t == NO else flags | 0x8000
    bit = {0x37: 0x1, 0x66: 0x400, 0x3A: 0x800, 0x3B: 0x1000, 0x3C: 0x2000}.get(k, 0)
    return flags | bit if t == YES else flags


def read_ocb(data, load_flags=0x4100):
    """Ocb_Read (src/seg2/ocb_reader.cpp): `0x35 [n] {` descriptions `}`. `load_flags` is what
    the caller ORs into every description (GameSession::create: 0x4100 for the level's or
    CHARDEFS, 0x200 for the UI's). Each description keeps its keywords in file order (`order`);
    `models` (filled from the name), `className` and `flags` are what the game makes of them."""
    p = Parser(data)
    p.expect(0x35)
    n = p.begin_array()
    descs = []
    for _ in range(n):
        p.expect("{")
        d = {"name": "", "models": [["", ""], ["", ""], ["", ""]]}
        flags = load_flags
        fields = {}
        order = []
        while (k := p.key()) != 6:
            order.append(k)
            if k == 0x4B:
                name = p.read_str()
                if not d["name"]:  # ObjectDesc::setName: unset model names take it
                    d["name"] = name
                    for v in d["models"]:
                        if not v[0]:
                            v[0] = name
            elif k in OCB_MODELS:
                v, part = OCB_MODELS[k]
                d["models"][v][part] = p.read_str()
            elif k == 0x3E:
                t = p.key()
                fields["kind"] = OCB_KIND.get(t, f"{t:#x} (ignored)")
            elif k in OCB_STRS:
                fields[OCB_STRS[k]] = p.read_str()  # 0x44, 0x3D: skipped by the reader
            elif k in OCB_INTS:
                fields[OCB_INTS[k]] = p.read_int()
            elif k == 0x78:
                t = p.key()
                if t not in OCB_UNK60:
                    raise FormatError(f"OCB 0x78: value {t:#x} (parseError)")
                fields["unk60"] = OCB_UNK60[t]
            elif k == 0x2B:
                t = p.key()
                if t not in OCB_CLASS:
                    raise FormatError(f"OCB 0x2B: value {t:#x} (parseError)")
                fields["class"] = OCB_CLASS[t]
                cname = OCB_KEYS.name(t, "class")
                fields["className"] = f"Class{OCB_CLASS[t]}" if cname.startswith("k") else cname
            elif k == 0x7A:
                fields["unk20"] = 1
            elif k == 0x7B:
                flags &= ~0x4000
            elif k in OCB_YESNO:
                # 0x4D Yes: unk80 = 0; 0x5F Yes: passThrough; 0x28 Yes: unk88 = 1; 0x61: unk8C
                t = p.key()
                fields[OCB_YESNO[k]] = OCB_NAMES.name(t)
                flags = _ocb_yesno(k, t, flags)
            elif k in OCB_ANY:
                fields[OCB_ANY[k]] = any_value(p.next())
            elif k == YES:
                pass  # after 0x7B (which takes no operand): the loop skips it
            else:
                raise FormatError(f"OCB: keyword {k:#x} the reader ignores")
        d.update(fields)
        d["flags"] = {"value": f"{flags:#06x}", "names": desc_flags(flags)}
        d["order"] = OCB_NAMES.order(order)
        descs.append(d)
    p.expect("}")
    _end(p, "OCB")
    return {"descriptions": descs}


def write_ocb(obj):
    """read_ocb's output back to the file: each description's `order` keywords, each with its
    field's value (models from `models`); `className`, `flags` and `unk20` are derived."""
    w = Writer()
    w.key(0x35)
    descs = obj["descriptions"]
    w.begin_array(len(descs))
    for i, d in enumerate(descs):
        what = f"description {i} ({d.get('name')})"
        f = Fields(d, what)
        w.punct("{")
        for k in OCB_NAMES.parse_order(d.get("order"), what):
            w.key(k)
            if k == 0x4B:
                w.str(f["name"])
            elif k in OCB_MODELS:
                v, part = OCB_MODELS[k]
                w.str(f["models"][v][part])
            elif k == 0x3E:
                w.key(from_map(OCB_KIND, f["kind"], what))
            elif k in OCB_STRS:
                w.str(f[OCB_STRS[k]])
            elif k in OCB_INTS:
                w.int(f[OCB_INTS[k]])
            elif k == 0x78:
                w.key(from_map(OCB_UNK60, f["unk60"], what))
            elif k == 0x2B:
                w.key(from_map(OCB_CLASS, f["class"], what))
            elif k in OCB_YESNO:
                w.key(OCB_NAMES.id(f[OCB_YESNO[k]]))
            elif k in OCB_ANY:
                write_any(w, f[OCB_ANY[k]])
            elif k not in (0x7A, 0x7B, YES):
                raise FormatError(f"{what}: keyword {k:#x} the reader ignores")
        f.done(OCB_SOURCE)
        w.punct("}")
    w.punct("}")
    return w.bytes()


# ------------------------------------------------------------------ SCB
def read_scb(data):
    """Scb_Read (src/seg2/pgb_scb_reader.cpp): the route's houses (gRoute)."""
    p = Parser(data)
    out = {}
    k = p.key()
    if k == 0x2F:
        out["unk2F"] = p.read_vec()  # read and dropped
        k = p.key()
    if k != 0x27:
        raise FormatError(f"SCB: {k:#x} where the house list starts")
    n = p.counted()
    p.expect("{")
    houses = []
    for _ in range(n):
        for want in (0x28, 0x2B):
            if p.key() != want:
                raise FormatError(f"SCB: house without {want:#x}")
        m = p.counted()
        h = {"name": p.read_str(), "keys": []}
        p.expect("{")
        for _ in range(m):
            h["keys"].append([p.read_str(), p.read_int()])
        k = p.key()
        if k == 0x2E:
            h["pos"] = p.read_vec()  # House::unk14
            p.expect("}")
        elif k != 6:
            raise FormatError(f"SCB: house ends with {k:#x}")
        houses.append(h)
    p.expect("}")
    _end(p, "SCB")
    out["houses"] = houses
    return out


def write_scb(obj):
    """read_scb's output back to the file (the layout is fixed: no order to keep)."""
    w = Writer()
    if "unk2F" in obj:
        w.key(0x2F)
        w.vec(obj["unk2F"])
    w.key(0x27)
    w.counted(len(obj["houses"]))
    w.punct("{")
    for h in obj["houses"]:
        w.key(0x28)
        w.key(0x2B)
        w.counted(len(h["keys"]))
        w.str(h["name"])
        w.punct("{")
        for name, num in h["keys"]:
            w.str(name)
            w.int(num)
        if "pos" in h:
            w.key(0x2E)
            w.vec(h["pos"])
        w.punct("}")
    w.punct("}")
    return w.bytes()


# ------------------------------------------------------------------ PGB
PGB_NAMES = KeyNames("PGB")
PGB_FLOATS = {0x2B: "unk4", 0x2A: "unk8", 0x2C: "unkC", 0x2E: "unk24", 0x2F: "unk28"}
PGB_SOURCE = {"name", "id", "effect", *PGB_FLOATS.values()}


def read_pgb(data):
    """Pgb_Read (src/seg2/pgb_scb_reader.cpp): gGroundTable's GroundType entries, each with its
    keywords in file order (`order`)."""
    p = Parser(data)
    p.expect(0x27)
    n = p.begin_array()
    out = []
    for _ in range(n):
        p.expect("{")
        g = {}
        order = []
        while (k := p.key()) != 6:
            order.append(k)
            if k == 0x28:
                g["name"] = p.read_str()
                g["id"] = p.key()  # GroundType::unk0: the keyword's value itself
            elif k == 0x29:
                g["effect"] = p.read_str()  # name2: an effect of MASTER.EDB
            elif k in PGB_FLOATS:
                g[PGB_FLOATS[k]] = p.read_float()
            elif k == 0x2D:
                g["unk20"] = 1
            else:
                g.setdefault("ignored", []).append(f"{k:#x}")
        g["order"] = PGB_NAMES.order(order)
        out.append(g)
    p.expect("}")
    _end(p, "PGB")
    return {"grounds": out}


def write_pgb(obj):
    """read_pgb's output back to the file; `unk20` and `ignored` are derived from `order`."""
    w = Writer()
    w.key(0x27)
    w.begin_array(len(obj["grounds"]))
    for i, g in enumerate(obj["grounds"]):
        what = f"ground {i} ({g.get('name')})"
        f = Fields(g, what)
        w.punct("{")
        for k in PGB_NAMES.parse_order(g.get("order"), what):
            w.key(k)
            if k == 0x28:
                w.str(f["name"])
                w.key(f["id"])
            elif k == 0x29:
                w.str(f["effect"])
            elif k in PGB_FLOATS:
                w.float(f[PGB_FLOATS[k]])
        f.done(PGB_SOURCE)
        w.punct("}")
    w.punct("}")
    return w.bytes()


# ------------------------------------------------------------------ UDB
# LevelInfo::unk24, the level's kind (Udb_Read's 0x33 switch)
UDB_KIND = {0x39: 0, 0x3A: 1, 0x3B: 3, 0x3C: 2, 0x3D: 4, 0x3E: 5, 0x3F: 7, 0x40: 6}
UDB_NAMES = KeyNames("UDB")
UDB_STRS = {0x28: "title", 0x29: "name", 0x2A: "track"}
# 0x2C: 0 when GameSubContext::unk10 is set; 0x31: 1 then
UDB_INTS = {0x2B: "number", 0x2C: "unlockScore", 0x31: "unk1C", 0x2D: "unk2C",
            0x32: "startSubscribers", 0x34: "unk28"}
UDB_COLORS = {0x35: "bgColor1", 0x36: "bgColor2", 0x37: "bgColor3", 0x38: "bgColor4"}
UDB_SOURCE = {*UDB_STRS.values(), *UDB_INTS.values(), *UDB_COLORS.values(), "kind", "grades",
              "picks"}


def read_udb(data):
    """Udb_Read (src/seg2/udb_reader.cpp): gRoute's settings, the round timings and the levels
    (LevelInfo, level_table.h). The route and each level keep their keywords in file order
    (`order`)."""
    p = Parser(data)
    out = {}
    p.expect(0x47)
    p.expect("{")
    route = {}
    order = []
    while (k := p.key()) != 6:
        order.append(k)
        if k == 0x48:
            route["mode"] = 1
        elif k == 0x49:
            route["mode"] = 0
        elif 0x4A <= k <= 0x4E:
            route.setdefault("thresholds", [None] * 5)[k - 0x4A] = p.read_int()
        else:
            raise FormatError(f"UDB route: keyword {k:#x}")
    route["order"] = UDB_NAMES.order(order)
    out["route"] = route
    p.expect(0x30)
    out["secondsPerSubscriber"] = p.read_int()
    p.expect(0x2F)
    out["perfectTimeBonus"] = p.read_int()
    p.expect(0x2E)
    out["deliveryTimeBonus"] = p.read_int()
    p.expect(0x27)
    n = p.begin_array()
    levels = []
    for i in range(n):
        p.expect("{")
        lv = {"index": i}
        order = []
        while (k := p.key()) != 6:
            order.append(k)
            if k in UDB_STRS:
                lv[UDB_STRS[k]] = p.read_str()
            elif k in UDB_INTS:
                lv[UDB_INTS[k]] = p.read_int()
            elif k == 0x33:
                t = p.key()
                lv["kind"] = UDB_KIND.get(t, f"{t:#x} (ignored)")
                kname = UDB_KEYS.name(t, "kind")
                lv["kindName"] = f"Kind{lv['kind']}" if kname.startswith("k") else kname
            elif k in UDB_COLORS:
                lv[UDB_COLORS[k]] = [p.read_int(), p.read_int(), p.read_int()]
            elif k == 0x45:
                lv["unk54"] = 1
            elif k == 0x44:
                lv["unk58"] = 1
            elif k in (0x41, 0x42, 0x43):
                lv.setdefault("grades", [None] * 3)[k - 0x41] = p.read_int()
            elif k == 0x46:
                m = p.begin_array()
                lv["picks"] = [p.read_int() for _ in range(m)]
                p.expect("}")
            else:
                raise FormatError(f"UDB level: keyword {k:#x}")
        lv["order"] = UDB_NAMES.order(order)
        levels.append(lv)
    p.expect("}")
    _end(p, "UDB")
    out["levels"] = levels
    return out


def write_udb(obj):
    """read_udb's output back to the file. The route's mode keyword follows `mode` (0x48 for 1,
    0x49 for 0); a level's `index`, `kindName`, `unk54` and `unk58` are derived."""
    w = Writer()
    w.key(0x47)
    w.punct("{")
    route = obj["route"]
    f = Fields(route, "route")
    for k in UDB_NAMES.parse_order(route.get("order"), "route"):
        if k in (0x48, 0x49):
            w.key(0x48 if f["mode"] == 1 else 0x49)
        elif 0x4A <= k <= 0x4E:
            w.key(k)
            w.int(f["thresholds"][k - 0x4A])
        else:
            raise FormatError(f"UDB route: keyword {k:#x}")
    f.done({"mode", "thresholds"})
    w.punct("}")
    for k, field in ((0x30, "secondsPerSubscriber"), (0x2F, "perfectTimeBonus"),
                     (0x2E, "deliveryTimeBonus")):
        w.key(k)
        w.int(obj[field])
    w.key(0x27)
    w.begin_array(len(obj["levels"]))
    for i, lv in enumerate(obj["levels"]):
        what = f"level {i} ({lv.get('name')})"
        f = Fields(lv, what)
        w.punct("{")
        for k in UDB_NAMES.parse_order(lv.get("order"), what):
            w.key(k)
            if k in UDB_STRS:
                w.str(f[UDB_STRS[k]])
            elif k in UDB_INTS:
                w.int(f[UDB_INTS[k]])
            elif k == 0x33:
                w.key(from_map(UDB_KIND, f["kind"], what))
            elif k in UDB_COLORS:
                for v in f[UDB_COLORS[k]]:
                    w.int(v)
            elif k in (0x41, 0x42, 0x43):
                w.int(f["grades"][k - 0x41])
            elif k == 0x46:
                w.begin_array(len(f["picks"]))
                for v in f["picks"]:
                    w.int(v)
                w.punct("}")
            elif k not in (0x44, 0x45):
                raise FormatError(f"{what}: keyword {k:#x}")
        f.done(UDB_SOURCE)
        w.punct("}")
    w.punct("}")
    return w.bytes()


# ------------------------------------------------------------------ DMB, EDB, HDB, HLB writers
# Each write_<ext> mirrors its read_<ext>: it takes the reader's JSON and gives the file's
# bytes (plain tokens compiled by _gamedata.Writer). Fields are written in the JSON's order
# (the reader keeps the file's); keyword names count, the numbers derived from them do not.


def _key_of(keys, name, context=""):
    """A keyword id from its name as `Keys.name` gives it (context first, then the plain
    rows; `k<hex>`/`x<hex4>` for unnamed ones)."""
    if not isinstance(name, str):
        raise FormatError(f"expected a keyword name, got {name!r}")
    for ctx in dict.fromkeys((context, "")):
        for v, n in gol_bin.load_keys(keys.ext, ctx).items():
            if n == name:
                return v
    if re.fullmatch(r"k[0-9a-f]{2}|x[0-9a-f]{4}", name):
        return int(name[1:], 16)
    raise FormatError(f"{keys.ext}: no keyword named {name!r}")


def _fields(d, known, derived=()):
    """The JSON's fields in order, failing on a field the writer does not know."""
    for k, v in d.items():
        if k in derived:
            continue
        if k not in known:
            raise FormatError(f"unknown field {k!r}")
        yield k, v


# ------------------------------------------------------------------ DMB
def read_dmb(data):
    """Dmb_Read (src/seg2/dmb_reader.cpp): the attract-mode demo (gDemoRecording)."""
    p = Parser(data)
    out = {}
    while True:
        k = p.key()
        if k == 0x27:
            p.expect(0x28)
            out["level"] = p.read_int()  # unk28 -> GameSubContext::unkE4
            p.expect(0x29)
            out["seed"] = p.read_int()  # unk2C -> srand
        elif k == 0x2A:
            out["eventPool"] = p.read_int()
        elif k == 0x2B:
            out["unk0"] = p.read_int()
        elif k == 0x2C:
            n = p.begin_array()
            frames = []
            for _ in range(n):
                p.expect("{")
                f = {}
                while (t := p.key()) != 6:
                    if t == 0x2D:
                        f["hold"] = p.read_int()  # DemoFrame::unkC: frames it lasts beyond the first
                    elif t == 0x2E:
                        f.setdefault("stick", []).append(p.read_float())
                    elif t == 0x2F:
                        m = p.begin_array()
                        ev = []
                        for _ in range(m):
                            p.expect(0x30)
                            code = p.key() - 0x33
                            p.expect(0x31)
                            ev.append({"event": code, "eventName": DMB_KEYS.name(code + 0x33, "event"),
                                       "time": p.read_int()})
                        p.expect("}")
                        f["events"] = ev
                    else:
                        raise FormatError(f"DMB frame: keyword {t:#x}")
                frames.append(f)
            p.expect("}")
            out["frames"] = frames
            break
        else:
            raise FormatError(f"DMB: keyword {k:#x}")
    _end(p, "DMB")
    return out


def write_dmb(d):
    """read_dmb's JSON back to the file. Counts: level/seed (one `Header` block), eventPool,
    unk0, frames (last: Dmb_Read stops after them); per frame hold, stick (one `Stick` per
    axis), events by eventName (the code `event` is derived)."""
    w = Writer()
    top = ("level", "seed", "eventPool", "unk0", "frames")
    for k, v in _fields(d, top):
        if k == "level":
            w.key(0x27)
            w.key(0x28)
            w.int(v)
            w.key(0x29)
            w.int(d["seed"])
        elif k == "seed":
            if "level" not in d:
                raise FormatError("DMB: seed without level (both are in the header)")
        elif k == "eventPool":
            w.key(0x2A)
            w.int(v)
        elif k == "unk0":
            w.key(0x2B)
            w.int(v)
        elif k == "frames":
            if list(d)[-1] != "frames":
                raise FormatError("DMB: frames must come last (Dmb_Read stops after them)")
            w.key(0x2C)
            w.begin_array(len(v))
            for f in v:
                w.punct("{")
                for fk, fv in _fields(f, ("hold", "stick", "events")):
                    if fk == "hold":
                        w.key(0x2D)
                        w.int(fv)
                    elif fk == "stick":
                        for x in fv:
                            w.key(0x2E)
                            w.float(x)
                    else:
                        w.key(0x2F)
                        w.begin_array(len(fv))
                        for e in fv:
                            w.key(0x30)
                            w.key(_key_of(DMB_KEYS, e["eventName"], "event"))
                            w.key(0x31)
                            w.int(e["time"])
                        w.punct("}")
                w.punct("}")
            w.punct("}")
    return w.bytes()


# ------------------------------------------------------------------ EDB
EDB_SECTIONS = {0x27: "particle", 0x37: "type1", 0x3A: "type2", 0x3F: "type4", 0x42: "model",
                0x44: "paletteCycle", 0x49: "trail"}
# record fields per section: keyword -> (field, reader) (Edb_Read's inner switches)
_F, _I, _V, _S, _K = "f", "i", "v", "s", "k"
EDB_FIELDS = {
    "particle": {0x2A: ("width", _F), 0x2B: ("widthGrowth", _F), 0x2C: ("height", _F),
                 0x2D: ("heightGrowth", _F), 0x2E: ("radius", _F), 0x2F: ("unk3C", _I),
                 0x33: ("emitPeriod", _I), 0x34: ("count", _I), 0x30: ("acceleration", _V),
                 0x31: ("velocity", _V), 0x32: ("spread", "spread"), 0x35: ("resource", _S),
                 0x29: ("offset", _V), 0x3D: ("mode", _K), 0x3C: ("unk24", _K),
                 0x36: ("steer", "steer")},
    "type1": {0x38: ("unk24", _F), 0x39: ("unk28", _F), 0x2F: ("unk2C", _I),
              0x35: ("resource", _S), 0x29: ("offset", _V)},
    "type2": {0x3B: ("unk20", _I), 0x3C: ("unk24", _K), 0x3D: ("mode", _K), 0x3E: ("unk34", _F),
              0x35: ("resource", _S), 0x29: ("offset", _V)},
    "type4": {0x40: ("unk28", _V), 0x41: ("unk34", _V), 0x3D: ("mode", _K),
              0x35: ("resource", _S)},
    "model": {0x43: ("model", _S), 0x3E: ("unk28", _F), 0x3D: ("mode", _K), 0x29: ("offset", _V)},
    "paletteCycle": {0x45: ("first", _I), 0x46: ("last", _I), 0x47: ("rate", _I),
                     0x48: ("texture", _I)},
    "trail": {0x4A: ("sections", _I), 0x4B: ("width", _I), 0x4C: ("steps", _I), 0x39: ("scale", _F),
              0x4D: ("offsets", "pairs"), 0x4E: ("unk68", "two"), 0x35: ("resource", _S),
              0x29: ("offset", _V)},
}
# sections whose `[n]` is not followed by an expectToken(5): the section's `{` passes as the
# first record's, and each record's own `{` is a token the field loop ignores
EDB_NO_BRACE = {0x27, 0x44, 0x49}


def read_edb(data):
    """Edb_Read (src/seg2/edb_reader.cpp): the effect records of gEffectDatabase."""
    p = Parser(data)
    out = {}
    while not p.at_end():
        k = p.key()
        if k not in EDB_SECTIONS:
            continue  # the reader's outer switch ignores other tokens
        sec = EDB_SECTIONS[k]
        spec = EDB_FIELDS[sec]
        n = p.counted()
        if k not in EDB_NO_BRACE:
            p.expect("{")
        recs = []
        rec = None
        for i in range(n):
            p.expect("{")
            run = None  # the field holding the current run of skipped tokens
            while True:
                kind, t = p.next()
                if kind == "}":
                    break
                if kind == "{" and k in EDB_NO_BRACE and i == 0:
                    continue
                if kind != "key" or (t != 0x28 and t not in spec):
                    # the switch has no case: skipped. Kept in place as `ignored` (`ignored2`
                    # ... for later runs): keyword names, {"str": s}, numbers, {"punct": p}
                    if rec is None:
                        raise FormatError(f"EDB {sec}: {kind} {t!r} before the name")
                    if run is None:
                        run = "ignored" + (str(sum(f.startswith("ignored") for f in rec) + 1)
                                           if "ignored" in rec else "")
                        rec[run] = []
                    rec[run].append(EDB_KEYS.name(t) if kind == "key" else
                                    {"str": t} if kind == "str" else {"punct": kind} if t is None else t)
                    continue
                run = None
                if t == 0x28:
                    rec = {"name": p.read_str()}
                    recs.append(rec)
                    continue
                if rec is None:
                    raise FormatError(f"EDB {sec}: field before the name")
                field, how = spec[t]
                if how == _F:
                    rec[field] = p.read_float()
                elif how == _I:
                    rec[field] = p.read_int()
                elif how == _V:
                    rec[field] = p.read_vec()
                elif how == _S:
                    rec[field] = p.read_str()
                elif how == _K:
                    rec[field] = EDB_KEYS.name(p.key(), "mode")
                elif how == "spread":
                    # the file's value: Edb_Read keeps it x 1/256 and ParticleEffect::emit
                    # multiplies by -256..255, so a velocity varies by about +-value
                    rec[field] = p.read_vec()
                elif how == "steer":
                    rec["steer"] = 1
                    rec["steerA"] = p.read_float()
                    rec["steerB"] = p.read_float()
                elif how == "pairs":
                    rec[field] = [[p.read_float(), p.read_float()] for _ in range(rec.get("width", 0))]
                elif how == "two":
                    rec[field] = [p.read_float(), p.read_float()]
        p.expect("}")
        out.setdefault(sec, []).extend(recs)
    return out


def write_edb(d):
    """read_edb's JSON back to the file: a `[n] {` block per section in the JSON's order, each
    record `{ Name ... }` with its fields in order. Counts: every field, `mode` by name, the
    `ignored*` runs as written; derived: none (`steerA`/`steerB` go with `steer`)."""
    w = Writer()
    by_name = {sec: tok for tok, sec in EDB_SECTIONS.items()}
    for sec, recs in d.items():
        if sec not in by_name:
            raise FormatError(f"EDB: unknown section {sec!r}")
        spec = {field: (t, how) for t, (field, how) in EDB_FIELDS[sec].items()}
        w.key(by_name[sec])
        w.begin_array(len(recs))
        for rec in recs:
            w.punct("{")
            for field, v in rec.items():
                if field == "name":
                    w.key(0x28)
                    w.str(v)
                elif re.fullmatch(r"ignored\d*", field):
                    for t in v:
                        if isinstance(t, dict) and "str" in t:
                            w.str(t["str"])
                        elif isinstance(t, dict):
                            w.punct(t["punct"])
                        elif isinstance(t, str):
                            w.key(_key_of(EDB_KEYS, t))
                        else:
                            w.value("float" if isinstance(t, float) else "int", t)
                elif field in ("steerA", "steerB"):
                    if "steer" not in rec:
                        raise FormatError(f"EDB {rec.get('name')}: {field} without steer")
                elif field in spec:
                    t, how = spec[field]
                    w.key(t)
                    if how == _F:
                        w.float(v)
                    elif how == _I:
                        w.int(v)
                    elif how in (_V, "spread"):
                        w.vec(v)
                    elif how == _S:
                        w.str(v)
                    elif how == _K:
                        w.key(_key_of(EDB_KEYS, v, "mode"))
                    elif how == "steer":
                        w.float(rec["steerA"])
                        w.float(rec["steerB"])
                    elif how == "pairs":
                        if len(v) != rec.get("width", 0):
                            raise FormatError(f"EDB {rec.get('name')}: {len(v)} offsets, width {rec.get('width', 0)}"
                                              " (Edb_Read reads width pairs)")
                        for pair in v:
                            w.vec(pair, 2)
                    elif how == "two":
                        w.vec(v, 2)
                else:
                    raise FormatError(f"EDB {sec} {rec.get('name')}: unknown field {field!r}")
            w.punct("}")
        w.punct("}")
    return w.bytes()


# ------------------------------------------------------------------ HDB / HLB
# HeadlineEntry::key from the token after a kind (headline_lists.cpp keyIndex)
def _key_index(tok, with11):
    if 0x31 <= tok <= 0x3A:
        return tok - 0x30
    if tok == 0x3B and with11:
        return 11
    if tok == 0x3C:
        return 0
    return None


def read_hdb(data):
    """Headline_LoadLists (src/main/headline_lists.cpp): headline.hdb, the per-level lists."""
    p = Parser(data)
    lists = []
    while not p.at_end():
        k = p.key()
        if k != 0x27:
            raise FormatError(f"HDB: keyword {k:#x} at the top")
        n = p.begin_array()
        for _ in range(n):
            p.expect("{")
            if p.key() == 6:  # an empty item; the game then takes one more token as its `}`
                p.expect("}")
                continue
            name = p.read_str()
            p.expect(0x29)
            m = p.read_int()
            entries = []
            for _ in range(m & 0xFF):
                kind = p.key()
                e = {"kind": HDB_KEYS.name(kind), "kindValue": f"{kind:#x}"}
                if kind in (0x101, 0x102, 0x104, 0x105, 0x106):
                    e["headline"] = p.read_int()
                    tok = p.key()
                    e["condition"] = _key_index(tok, False)
                    e["conditionName"] = HDB_KEYS.name(tok, "condition")
                elif kind == 0x103:
                    tok = p.key()
                    key = _key_index(tok, True)
                    if key is not None:
                        e["condition"] = key
                        e["headline"] = p.read_int()
                    e["conditionName"] = HDB_KEYS.name(tok, "condition")
                    e["operand"] = p.read_int()
                entries.append(e)
            p.expect("}")
            lists.append({"name": name, "entries": entries})
        p.expect("}")
    return {"lists": lists}


def write_hdb(d):
    """read_hdb's JSON back to the file: one `Lists [n] {` block. Counts: each list's name and
    entries; per entry kind and conditionName (names), headline, operand; derived: kindValue,
    condition (the key index HeadlineEntry keeps)."""
    w = Writer()
    w.key(0x27)
    w.begin_array(len(d["lists"]))
    for lst in d["lists"]:
        w.punct("{")
        w.key(0x28)
        w.str(lst["name"])
        w.key(0x29)
        w.int(len(lst["entries"]))
        for e in lst["entries"]:
            kind = _key_of(HDB_KEYS, e["kind"])
            w.key(kind)
            if kind in (0x101, 0x102, 0x104, 0x105, 0x106):
                w.int(e["headline"])
                w.key(_key_of(HDB_KEYS, e["conditionName"], "condition"))
            elif kind == 0x103:
                tok = _key_of(HDB_KEYS, e["conditionName"], "condition")
                w.key(tok)
                if _key_index(tok, True) is not None:
                    w.int(e["headline"])
                w.int(e["operand"])
        w.punct("}")
    w.punct("}")
    return w.bytes()


def read_hlb(data):
    """Headline_LoadPage (src/main/headline_page.cpp): (number, title, page) triples."""
    p = Parser(data)
    out = []
    while not p.at_end():
        k = p.key()
        if k != 0x27:
            raise FormatError(f"HLB: keyword {k:#x} at the top")
        n = p.begin_array()
        for _ in range(n):
            out.append({"number": p.read_int() & 0xFF, "title": p.read_str(), "page": p.read_str()})
        p.expect("}")
    return {"headlines": out}


def write_hlb(d):
    """read_hlb's JSON back to the file: one `Headlines [n] {` block. Counts: number, title (the
    game's Windows-1252 bytes as latin-1 characters), page; other fields are ignored."""
    w = Writer()
    w.key(0x27)
    w.begin_array(len(d["headlines"]))
    for h in d["headlines"]:
        w.int(h["number"])
        w.str(h["title"])
        w.str(h["page"])
    w.punct("}")
    return w.bytes()
