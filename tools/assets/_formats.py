"""The small game-data token formats replayed into JSON: OCB, SCB, UDB, PGB, DMB, EDB, HDB, HLB.

Each `read_<ext>(data)` follows its reader in src/ call for call (cited per function); fields
the code stores without a known use keep the struct member's name (`unk7C`). Keyword names:
tools/assets/keywords/<EXT>.tsv. Notes: research/assets/levels.md.
"""
from __future__ import annotations

from _gamedata import FormatError, Keys, Parser

OCB_KEYS, UDB_KEYS, DMB_KEYS, EDB_KEYS, HDB_KEYS = (Keys(e) for e in ("OCB", "UDB", "DMB", "EDB", "HDB"))
YES, NO = 0x76, 0x43


def _end(p, what):
    if not p.at_end():
        raise FormatError(f"{what}: data after the end")


# ------------------------------------------------------------------ OCB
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


def desc_flags(v):
    out = [n for b, n in DESC_FLAGS if v & b]
    rest = v & ~sum(b for b, _ in DESC_FLAGS)
    if rest:
        out.append(f"{rest:#x}")
    return out


def read_ocb(data, load_flags=0x4100):
    """Ocb_Read (src/seg2/ocb_reader.cpp): `0x35 [n] {` descriptions `}`. `load_flags` is what
    the caller ORs into every description (GameSession::create: 0x4100 for the level's or
    CHARDEFS, 0x200 for the UI's)."""
    p = Parser(data)
    p.expect(0x35)
    n = p.begin_array()
    descs = []
    for _ in range(n):
        p.expect("{")
        d = {"name": "", "models": [["", ""], ["", ""], ["", ""]]}
        flags = load_flags
        fields = {}
        while (k := p.key()) != 6:
            if k == 0x4B:
                name = p.read_str()
                if not d["name"]:  # ObjectDesc::setName: unset model names take it
                    d["name"] = name
                    for v in d["models"]:
                        if not v[0]:
                            v[0] = name
            elif k in (0x58, 0x59, 0x68, 0x69, 0x63, 0x64):
                v, part = {0x58: (0, 0), 0x59: (0, 1), 0x68: (1, 0), 0x69: (1, 1), 0x63: (2, 0),
                           0x64: (2, 1)}[k]
                d["models"][v][part] = p.read_str()
            elif k == 0x3E:
                t = p.key()
                fields["kind"] = OCB_KIND.get(t, f"{t:#x} (ignored)")
            elif k == 0x6C:
                fields["spawn"] = p.read_str()
            elif k == 0x6B:
                fields["spawnCount"] = p.read_int()
            elif k == 0x5B:
                fields["script"] = p.read_str()
            elif k == 0x5C:
                fields["soundBank"] = p.read_str()
            elif k == 0x78:
                t = p.key()
                if t not in OCB_UNK60:
                    raise FormatError(f"OCB 0x78: value {t:#x} (parseError)")
                fields["unk60"] = OCB_UNK60[t]
            elif k == 0x52:
                fields["unk7C"] = p.read_int()
            elif k == 0x53:
                fields["unk7D"] = p.read_int()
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
            elif k == 0x4D:
                if p.key() == YES:
                    fields["unk80"] = 0
            elif k in (0x38, 0x4E):
                fields[f"unused{k:02X}"] = p.next()[1]
            elif k == 0x44:
                fields["comment"] = p.read_str()  # skipped by the reader
            elif k == 0x3D:
                fields["unused3D"] = p.read_str()
            elif k == 0x55:
                fields["unk70"] = p.read_int()
            elif k == 0x6D:
                fields["unk78"] = p.read_int()
            elif k == 0x2F:
                fields["unk74"] = p.read_int()
            elif k == 0x5F:
                if p.key() == YES:
                    fields["passThrough"] = 1
            elif k == 0x50:
                flags = flags & ~0x8000 if p.key() == NO else flags | 0x8000
            elif k == 0x28:
                if p.key() == YES:
                    fields["unk88"] = 1
            elif k == 0x5A:
                flags = flags | 2 if p.key() == NO else flags & ~2
            elif k == 0x37:
                if p.key() == YES:
                    flags |= 1
            elif k == 0x61:
                t = p.key()
                if t in (YES, NO):
                    fields["unk8C"] = int(t == YES)
            elif k == 0x60:
                fields["points"] = p.read_int()
            elif k in (0x66, 0x3A, 0x3B, 0x3C):
                if p.key() == YES:
                    flags |= {0x66: 0x400, 0x3A: 0x800, 0x3B: 0x1000, 0x3C: 0x2000}[k]
            elif k == 0x45:
                fields["brightness"] = p.read_int()
            elif k == YES:
                fields.setdefault("strayYes", 0)
                fields["strayYes"] += 1  # after 0x7B / 0x7A: the reader skips it
            else:
                raise FormatError(f"OCB: keyword {k:#x} the reader ignores")
        d.update(fields)
        d["flags"] = {"value": f"{flags:#06x}", "names": desc_flags(flags)}
        descs.append(d)
    p.expect("}")
    _end(p, "OCB")
    return {"descriptions": descs}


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


# ------------------------------------------------------------------ PGB
def read_pgb(data):
    """Pgb_Read (src/seg2/pgb_scb_reader.cpp): gGroundTable's GroundType entries."""
    p = Parser(data)
    p.expect(0x27)
    n = p.begin_array()
    out = []
    for _ in range(n):
        p.expect("{")
        g = {}
        while (k := p.key()) != 6:
            if k == 0x28:
                g["name"] = p.read_str()
                g["id"] = p.key()  # GroundType::unk0: the keyword's value itself
            elif k == 0x29:
                g["effect"] = p.read_str()  # name2: an effect of MASTER.EDB
            elif k == 0x2B:
                g["unk4"] = p.read_float()
            elif k == 0x2A:
                g["unk8"] = p.read_float()
            elif k == 0x2C:
                g["unkC"] = p.read_float()
            elif k == 0x2D:
                g["unk20"] = 1
            elif k == 0x2E:
                g["unk24"] = p.read_float()
            elif k == 0x2F:
                g["unk28"] = p.read_float()
            else:
                g.setdefault("ignored", []).append(f"{k:#x}")
        out.append(g)
    p.expect("}")
    _end(p, "PGB")
    return {"grounds": out}


# ------------------------------------------------------------------ UDB
# LevelInfo::unk24, the level's kind (Udb_Read's 0x33 switch)
UDB_KIND = {0x39: 0, 0x3A: 1, 0x3B: 3, 0x3C: 2, 0x3D: 4, 0x3E: 5, 0x3F: 7, 0x40: 6}


def read_udb(data):
    """Udb_Read (src/seg2/udb_reader.cpp): gRoute's settings, the round timings and the levels
    (LevelInfo, level_table.h)."""
    p = Parser(data)
    out = {}
    p.expect(0x47)
    p.expect("{")
    route = {}
    while (k := p.key()) != 6:
        if k == 0x48:
            route["mode"] = 1
        elif k == 0x49:
            route["mode"] = 0
        elif 0x4A <= k <= 0x4E:
            route.setdefault("thresholds", [None] * 5)[k - 0x4A] = p.read_int()
        else:
            raise FormatError(f"UDB route: keyword {k:#x}")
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
        while (k := p.key()) != 6:
            if k == 0x28:
                lv["title"] = p.read_str()
            elif k == 0x29:
                lv["name"] = p.read_str()
            elif k == 0x2A:
                lv["track"] = p.read_str()
            elif k == 0x2B:
                lv["number"] = p.read_int()
            elif k == 0x2C:
                lv["unlockScore"] = p.read_int()  # 0 when GameSubContext::unk10 is set
            elif k == 0x31:
                lv["unk1C"] = p.read_int()  # 1 when GameSubContext::unk10 is set
            elif k == 0x2D:
                lv["unk2C"] = p.read_int()
            elif k == 0x32:
                lv["startSubscribers"] = p.read_int()
            elif k == 0x33:
                t = p.key()
                lv["kind"] = UDB_KIND.get(t, f"{t:#x} (ignored)")
                kname = UDB_KEYS.name(t, "kind")
                lv["kindName"] = f"Kind{lv['kind']}" if kname.startswith("k") else kname
            elif k == 0x34:
                lv["unk28"] = p.read_int()
            elif k in (0x35, 0x36, 0x37, 0x38):
                field = {0x35: "bgColor1", 0x36: "bgColor2", 0x37: "bgColor3", 0x38: "bgColor4"}[k]
                lv[field] = [p.read_int(), p.read_int(), p.read_int()]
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
        levels.append(lv)
    p.expect("}")
    _end(p, "UDB")
    out["levels"] = levels
    return out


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
            while True:
                kind, t = p.next()
                if kind == "}":
                    break
                if kind == "{" and k in EDB_NO_BRACE and i == 0:
                    continue
                if kind != "key":
                    if rec is None:
                        raise FormatError(f"EDB {sec}: {kind} before the name")
                    rec.setdefault("ignored", []).append(t)  # the switch has no case: skipped
                    continue
                if t == 0x28:
                    rec = {"name": p.read_str()}
                    recs.append(rec)
                    continue
                if t not in spec:
                    if rec is None:
                        raise FormatError(f"EDB {sec}: keyword {t:#x} before the name")
                    rec.setdefault("ignored", []).append(EDB_KEYS.name(t))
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
                    key = _key_index(p.key(), False)
                    e["condition"] = key
                elif kind == 0x103:
                    key = _key_index(p.key(), True)
                    if key is not None:
                        e["condition"] = key
                        e["headline"] = p.read_int()
                    e["operand"] = p.read_int()
                if e.get("condition") is not None:
                    e["conditionName"] = HDB_KEYS.name(
                        {0: 0x3C, 11: 0x3B}.get(e["condition"], 0x30 + (e["condition"] or 0)), "condition")
                entries.append(e)
            p.expect("}")
            lists.append({"name": name, "entries": entries})
        p.expect("}")
    return {"lists": lists}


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
