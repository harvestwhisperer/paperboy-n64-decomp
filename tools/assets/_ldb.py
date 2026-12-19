"""`.LDB` level databases: Ldb_Read (src/seg2/ldb_reader.cpp) replayed into JSON, and back.

A file is a LevelDb section: header strings, an optional camera placement, the UI's colour
and command tables (UI files), and the object list (ObjectRecord, object_record.h) that ends
the file. Field names follow keywords/LDB.tsv; fields the code stores without a known use keep
the struct member's name (`unk4B`). The file and each object keep their keywords in file order
(`order`, keyword names), so `write` gives the file back; the values come from the fields.
Notes: research/assets/levels.md.
"""
from __future__ import annotations

from _formats import Fields, KeyNames, any_value, write_any
from _gamedata import FormatError, Parser, Writer

KEYS = KeyNames("LDB")

# ObjectRecord_Props slots: keyword -> slot (Ldb_ReadObject's 0x56..0x93 cases)
PROP_SLOT = {0x56: 0, 0x57: 1, 0x58: 2, 0x5A: 3, 0x5B: 4, 0x5C: 5, 0x5E: 6, 0x5D: 7, 0x5F: 8,
             0x82: 9, 0x59: 10, 0x61: 12, 0x64: 13, 0x65: 14, 0x92: 15, 0x6D: 16, 0x93: 17}
# names of the link slots 0..10 (UiElement::getLink users: ui_manager, ui_element)
LINK_NAMES = ("uiName", "next", "select", "child", "up", "down", "left", "right", "list",
              "link9", "back")
# makeProps type by the first slot read (Ldb_ReadProps)
PROPS_TYPE = {12: 2, 13: 3, 14: 4, 16: 5, 15: 6, 17: 7}
# each type's own slot (the block), the others take link names
PROPS_SPECIAL = {2: 12, 3: 13, 6: 15, 7: 17, 4: 14, 5: 16}
# the element classes that read each type (ui_manager, ui_option_item, ui_scroll_list,
# level_sign, ui_caption, menu_text_scroller, ui_background_item)
PROPS_KIND = {1: "links", 2: "options", 3: "scrollList", 4: "levelSign", 5: "caption",
              6: "textLines", 7: "clearColor"}
# the marker keywords inside the blocks (skipped by nextToken; the files' own)
MARKERS = {3: (0x62, 0x63), 6: (0x94,), 4: (0x72, 0x73, 0x74, 0x90, 0x9A),
           "blink": (0x70, 0x71), "scroll": (0x70, 0x71), "static": (0x70,)}
CAPTION_MODE = {0x6E: "blink", 0x6F: "scroll", 0x78: "static"}
ANCHOR = {0x4A: "relative", 0x4B: "absolute"}  # Path::setRelative, Region::setAttached
# Path::type: 1 a polyline, 2 a cardinal spline (path.h)
PATH_TYPE = {0x45: "type0", 0x46: "polyline", 0x47: "spline", 0x48: "type3"}
HEADER = {0x27: "sourceFile", 0x28: "levelName", 0x29: "description", 0x2A: "date",
          0x2B: "unused2B", 0x2C: "textureFile"}

# ObjectRecord::useFlags (GameObject::useFlags) bits: house/route (day flags),
# game_object_manager (difficulty, subscriber count)
USE_BITS = ((0x1, "subscriberDay1"), (0x2, "subscriberDay2"), (0x4, "subscriberDay3"),
            (0x10, "otherDay1"), (0x20, "otherDay2"), (0x40, "otherDay3"),
            (0x100, "easy"), (0x200, "medium"), (0x400, "hard"),
            (0x1000, "moreSubscribersThan"), (0x2000, "fewerSubscribersThan"), (0x4000, "bit14"))

# Ldb_ReadObject's simple fields: keyword -> (field, operand)
OBJ_FIELDS = {0x36: ("desc", "str"), 0x37: ("pos", "vec"), 0x38: ("up", "vec"),
              0x39: ("dir", "vec"), 0x3B: ("script", "str"), 0x3C: ("unk4B", "int"),
              0x3D: ("poseAnim", "int"), 0x3E: ("poseSeconds", "int"), 0x3F: ("scale", "float"),
              0x50: ("variant", "int"), 0x4E: ("unk4E", "int"), 0x35: ("unk35", "any")}
OBJ_LISTS = {0x41: "paths", 0x49: "spheres", 0x4C: "dataBlocks", 0x4D: "values"}
OBJ_SOURCE = {f for f, _ in OBJ_FIELDS.values()} | set(OBJ_LISTS.values()) | {
    "id", "unk40", "unk51", "use", "props"}


def _signed(v):
    v &= 0xFFFFFFFF
    return v - (1 << 32) if v & 0x80000000 else v


def _from(names, v, what):
    """The keyword a reader named `v` (names: keyword -> name); `"0x.."` as written."""
    for k, n in names.items():
        if n == v:
            return k
    try:
        return int(v, 16)
    except (TypeError, ValueError):
        raise FormatError(f"{what}: no keyword for {v!r}") from None


def use_flags(v):
    names = [n for b, n in USE_BITS if v & b]
    rest = v & ~sum(b for b, _ in USE_BITS)
    if rest:
        names.append(f"{rest:#x}")
    return names


def _masked_list(p, read_item):
    """`[n] [mask] {` items `}`: an item per entry whose mask bit is clear (LdbMask, testFlag)."""
    n = p.counted()
    mask = p.counted() & 0xFFFFFFFF
    p.expect("{")
    items = []
    for i in range(n):
        if i < 32 and mask >> i & 1:
            items.append(None)  # skipped: the object's script supplies it
            continue
        items.append(read_item())
    p.expect("}")
    return {"count": n, "mask": f"{mask:#010x}", "items": items}


def _write_masked_list(w, lst, write_item, what):
    """`count` is the items' number; a masked entry is null."""
    items = lst["items"]
    mask = int(lst["mask"], 16)
    w.counted(len(items))
    w.counted(_signed(mask))
    w.punct("{")
    for i, item in enumerate(items):
        if i < 32 and mask >> i & 1:
            if item is not None:
                raise FormatError(f"{what}: item {i} is masked (mask {lst['mask']}) but not null")
            continue
        if item is None:
            raise FormatError(f"{what}: item {i} is null but its mask bit is clear")
        write_item(item)
    w.punct("}")


def _path(p):
    """Ldb_ReadPaths, one path."""
    out = {}
    k = p.key()
    out["anchor"] = ANCHOR.get(k, f"{k:#x}")
    flags = []
    while True:
        k = p.key()
        if k == 0x42:
            flags.append("flag42")  # Path::unk1C = 1
        elif k == 0x43:
            out["closed"] = True
            break
        elif k == 0x44:
            out["closed"] = False
            break
        else:
            raise FormatError(f"path: unexpected keyword {k:#x} before its closure")
    if flags:
        out["flags"] = flags
    k = p.key()
    out["type"] = PATH_TYPE.get(k, f"{k:#x}")
    if k == 0x47:
        out["tension"] = p.read_float()
    n = p.begin_array()
    nodes = []
    for _ in range(n):
        flag = p.read_int()
        nodes.append({"flag": flag, "pos": p.read_vec()})
    p.expect("}")
    out["nodes"] = nodes
    return out


def _write_path(w, path):
    w.key(_from(ANCHOR, path["anchor"], "path anchor"))
    for _ in path.get("flags", []):
        w.key(0x42)
    w.key(0x43 if path["closed"] else 0x44)
    k = _from(PATH_TYPE, path["type"], "path type")
    w.key(k)
    if k == 0x47:
        w.float(path["tension"])
    w.begin_array(len(path["nodes"]))
    for node in path["nodes"]:
        w.int(node["flag"])
        w.vec(node["pos"])
    w.punct("}")


def _sphere(p):
    k = p.key()
    return {"anchor": ANCHOR.get(k, f"{k:#x}"), "radius": p.read_float(), "pos": p.read_vec()}


def _write_sphere(w, s):
    w.key(_from(ANCHOR, s["anchor"], "sphere anchor"))
    w.float(s["radius"])
    w.vec(s["pos"])


def _data_block(p):
    name = p.read_str()
    n = p.begin_array()
    data = [p.read_int() & 0xFF for _ in range(n)]
    p.expect("}")
    return {"name": name, "data": data}


def _write_data_block(w, b):
    w.str(b["name"])
    w.begin_array(len(b["data"]))
    for v in b["data"]:
        w.int(v)
    w.punct("}")


def _props(rec):
    return rec.setdefault("props", {"kind": None, "links": {}})


def _marker(p, marks):
    marks.append(p.next())


def _read_props(p, slot, rec):
    """Ldb_ReadProps: link names (slots 0..10) or the type block of the special slots."""
    props = _props(rec)
    if props["kind"] is None:
        t = PROPS_TYPE.get(slot, 1)
        props["kind"] = PROPS_KIND[t]
        props["type"] = t
    t = props["type"]
    if slot != PROPS_SPECIAL.get(t):
        if slot > 10:
            # the game writes names[slot] past the links; never in the files
            raise FormatError(f"properties slot {slot} on a type-{t} block")
        props["links"][LINK_NAMES[slot]] = p.read_str()  # "NULL": none
        return
    marks = []
    kind = t
    if t == 2:
        n = p.counted()
        p.expect("{")
        props["options"] = [p.read_str() for _ in range(n)]
        p.expect("}")
    elif t == 3:
        p.expect("{")
        _marker(p, marks)
        props["rowSpacing"] = p.read_float()
        _marker(p, marks)
        props["rowsShown"] = p.read_int()
        p.expect("}")
    elif t == 6:
        p.expect("{")
        _marker(p, marks)
        n = p.read_int()
        props["lines"] = [p.read_str() for _ in range(n)]
        p.expect("}")
    elif t == 7:
        p.expect("{")
        props["clearColor"] = [p.read_int() for _ in range(4)]
        p.expect("}")
    elif t == 4:
        # RouteMap::applyLevelPlacement takes the map camera from these
        p.expect("{")
        props["level"] = p.read_str()
        _marker(p, marks)
        props["mapEye"] = p.read_vec()
        _marker(p, marks)
        props["mapAngle"] = p.read_float()
        _marker(p, marks)
        props["mapOffset"] = [p.read_float(), p.read_float()]
        _marker(p, marks)
        props["miniMapOffset"] = p.read_vec()
        _marker(p, marks)
        props["mapScreenEye"] = p.read_vec()
        p.expect("}")
    elif t == 5:
        p.expect("{")
        k = p.key()
        kind = props["mode"] = CAPTION_MODE.get(k, f"{k:#x}")
        if k == 0x6E:
            props["blinks"] = p.read_int()
            props["onTime"] = p.read_int()
            props["offTime"] = p.read_int()
            props["duration"] = p.read_int()
        elif k == 0x6F:
            props["scrolls"] = p.read_int()
            props["scrollStep"] = p.read_float()
            props["direction"] = p.read_int()
            props["bottom"] = p.read_float()
            props["top"] = p.read_float()
            props["start"] = p.read_float()
        if k in CAPTION_MODE:
            _marker(p, marks)
            props["caption"] = p.read_str()
        if k in (0x6E, 0x6F):
            _marker(p, marks)
            props["delay"] = p.read_float()
        p.expect("}")
    if [("key", m) for m in MARKERS.get(kind, ())] != marks:
        props["markers"] = [any_value(m) for m in marks]  # not the usual keywords


def _write_block(w, props, t):
    """The block of a type-t properties slot, from `props`."""
    kind = props.get("mode") if t == 5 else t
    marks = list(props.get("markers") or ({"key": m} for m in MARKERS.get(kind, ())))

    def marker():
        if not marks:
            raise FormatError("properties block: too few markers")
        write_any(w, marks.pop(0))

    if t == 2:
        w.counted(len(props["options"]))
        w.punct("{")
        for s in props["options"]:
            w.str(s)
        w.punct("}")
        return
    w.punct("{")
    if t == 3:
        marker()
        w.float(props["rowSpacing"])
        marker()
        w.int(props["rowsShown"])
    elif t == 6:
        marker()
        w.int(len(props["lines"]))
        for s in props["lines"]:
            w.str(s)
    elif t == 7:
        for v in props["clearColor"]:
            w.int(v)
    elif t == 4:
        w.str(props["level"])
        marker()
        w.vec(props["mapEye"])
        marker()
        w.float(props["mapAngle"])
        marker()
        w.vec(props["mapOffset"], 2)
        marker()
        w.vec(props["miniMapOffset"])
        marker()
        w.vec(props["mapScreenEye"])
    elif t == 5:
        k = _from(CAPTION_MODE, props["mode"], "caption mode")
        w.key(k)
        if k == 0x6E:
            for f in ("blinks", "onTime", "offTime", "duration"):
                w.int(props[f])
        elif k == 0x6F:
            w.int(props["scrolls"])
            w.float(props["scrollStep"])
            w.int(props["direction"])
            for f in ("bottom", "top", "start"):
                w.float(props[f])
        if k in CAPTION_MODE:
            marker()
            w.str(props["caption"])
        if k in (0x6E, 0x6F):
            marker()
            w.float(props["delay"])
    w.punct("}")


def _object(p):
    """Ldb_ReadObject: one `{ ... }` record of the object list."""
    rec = {}
    order = []
    while True:
        k = p.key()
        if k == 6:
            break
        order.append(k)
        if k in OBJ_FIELDS:
            field, kind = OBJ_FIELDS[k]
            rec[field] = any_value(p.next()) if kind == "any" else getattr(p, f"read_{kind}")()
        elif k == 0x34:
            rec["id"] = [p.read_str(), p.read_int()]  # the name is skipped; the number -> id
        elif k == 0x3A:
            rec["pos"] = p.read_vec()
            rec["dir"] = p.read_vec()
            rec["up"] = p.read_vec()
        elif k == 0x40:
            skipped = any_value(p.next())
            rec["unk40"] = [skipped, p.read_int()]  # [the token skipped, the value]
            if p.key() != 0x53:
                raise FormatError("object: 0x40 not followed by 0x53")
        elif k == 0x41:
            rec["paths"] = _masked_list(p, lambda: _path(p))
        elif k == 0x49:
            rec["spheres"] = _masked_list(p, lambda: _sphere(p))
        elif k == 0x4C:
            rec["dataBlocks"] = _masked_list(p, lambda: _data_block(p))
        elif k == 0x4D:
            rec["values"] = _masked_list(p, p.read_int)
        elif k == 0x4F:
            v = p.read_int() & 0xFFFF
            rec["use"] = {"value": f"{v:#06x}", "flags": use_flags(v)}
            if v & 0x7000:
                rec["use"]["subscribers"] = p.read_int()
        elif k == 0x51:
            skipped = any_value(p.next())
            rec["unk51"] = [skipped, p.read_int()]
        elif k == 0x52:
            rec["coin"] = True
        elif k in PROP_SLOT:
            _read_props(p, PROP_SLOT[k], rec)
        elif k == 0x60:
            _props(rec)["text"] = p.read_str()
        elif k == 0x6C:
            _props(rec)["color"] = [p.read_int() for _ in range(4)]
        elif k == 0x77:
            _props(rec)["hidden"] = p.read_int()
        else:
            raise FormatError(f"object: keyword {k:#x} the reader ignores")
    if "props" in rec and rec["props"]["kind"] is None:
        # text/colour/hidden without a block: the game drops them (no props yet)
        rec["props"]["kind"] = "none (dropped)"
    rec["order"] = KEYS.order(order)
    return rec


def _write_object(w, rec, what):
    """An object from its `order` and fields; `coin`, `use.flags` and `props.kind/type` are
    derived (the properties type is the first slot's, as Ldb_ReadProps decides it)."""
    f = Fields(rec, what)
    t = None
    w.punct("{")
    for k in KEYS.parse_order(rec.get("order"), what):
        w.key(k)
        if k in OBJ_FIELDS:
            field, kind = OBJ_FIELDS[k]
            if kind == "any":
                write_any(w, f[field])
            else:
                getattr(w, kind)(f[field])
        elif k == 0x34:
            name, num = f["id"]
            w.str(name)
            w.int(num)
        elif k == 0x3A:
            for field in ("pos", "dir", "up"):
                w.vec(f[field])
        elif k in (0x40, 0x51):
            skipped, v = f["unk40" if k == 0x40 else "unk51"]
            write_any(w, skipped)
            w.int(v)
            if k == 0x40:
                w.key(0x53)
        elif k in OBJ_LISTS:
            item = {0x41: lambda x: _write_path(w, x), 0x49: lambda x: _write_sphere(w, x),
                    0x4C: lambda x: _write_data_block(w, x), 0x4D: w.int}[k]
            _write_masked_list(w, f[OBJ_LISTS[k]], item, f"{what} {OBJ_LISTS[k]}")
        elif k == 0x4F:
            use = f["use"]
            v = int(use["value"], 16)
            w.int(v)
            if v & 0x7000:
                w.int(use["subscribers"])
        elif k in PROP_SLOT:
            slot = PROP_SLOT[k]
            props = f["props"]
            if t is None:
                t = PROPS_TYPE.get(slot, 1)
            if slot == PROPS_SPECIAL.get(t):
                _write_block(w, props, t)
            elif slot <= 10:
                w.str(props["links"][LINK_NAMES[slot]])
            else:
                raise FormatError(f"{what}: properties slot {slot} on a type-{t} block")
        elif k == 0x60:
            w.str(f["props"]["text"])
        elif k == 0x6C:
            for v in f["props"]["color"]:
                w.int(v)
        elif k == 0x77:
            w.int(f["props"]["hidden"])
        elif k != 0x52:
            raise FormatError(f"{what}: keyword {k:#x} the reader ignores")
    f.done(OBJ_SOURCE)
    w.punct("}")


def read(data: bytes) -> dict:
    """Ldb_Read: the whole file as a dict; `order` first (the top-level keywords)."""
    p = Parser(data)
    out = {"order": ""}
    order = []
    while True:
        k = p.key()
        order.append(k)
        if k == 0x91:
            n = p.begin_array()
            out["colors"] = [[p.read_int(), p.read_int(), p.read_int()] for _ in range(n)]
            p.expect("}")
        elif k == 0x66:
            n = p.begin_array()
            cmds = []
            for _ in range(n):
                name = p.read_str()
                event = p.key()
                key = p.key()
                cmds.append({"name": name, "event": KEYS.name(event, "event"),
                             "command": KEYS.name(key, "command")})
            p.expect("}")
            out["commands"] = cmds
        elif k == 0x95:
            p.expect("{")
            out["placement"] = {"pos": p.read_vec(), "dir": p.read_vec(), "up": p.read_vec()}
            p.expect("}")
        elif k in HEADER:
            out[HEADER[k]] = p.read_str()
        elif k == 0x2D:
            n = p.begin_array()
            skipped = []
            for _ in range(n):
                p.expect("{")
                rec = []
                while (t := p.key()) != 6:
                    if 0x2E <= t < 0x32:
                        rec.append(f"{t:#x}")
                    elif t == 0x32:
                        rec.append([p.read_str(), p.read_int()])
                    else:
                        raise FormatError(f"skipped records: keyword {t:#x}")
                skipped.append(rec)
            p.expect("}")
            out["skipped"] = skipped
        elif k == 0x33:
            n = p.begin_array()
            out["objects"] = []
            for _ in range(n):
                p.expect("{")
                out["objects"].append(_object(p))
            p.expect("}")
            break
        else:
            raise FormatError(f"keyword {k:#x} at the top level")
    if not p.at_end():
        raise FormatError("data after the object list")
    out["order"] = KEYS.order(order)
    return out


def write(obj: dict) -> bytes:
    """`read`'s output back to the file (Ldb_Read's order: the object list ends it)."""
    w = Writer()
    f = Fields(obj, "file")
    for k in KEYS.parse_order(obj.get("order"), "file"):
        w.key(k)
        if k == 0x91:
            w.begin_array(len(f["colors"]))
            for c in f["colors"]:
                for v in c:
                    w.int(v)
            w.punct("}")
        elif k == 0x66:
            w.begin_array(len(f["commands"]))
            for c in f["commands"]:
                w.str(c["name"])
                w.key(KEYS.id(c["event"], "event"))
                w.key(KEYS.id(c["command"], "command"))
            w.punct("}")
        elif k == 0x95:
            w.punct("{")
            for field in ("pos", "dir", "up"):
                w.vec(f["placement"][field])
            w.punct("}")
        elif k in HEADER:
            w.str(f[HEADER[k]])
        elif k == 0x2D:
            w.begin_array(len(f["skipped"]))
            for rec in f["skipped"]:
                w.punct("{")
                for item in rec:
                    if isinstance(item, str):
                        w.key(int(item, 16))
                    else:
                        w.key(0x32)
                        w.str(item[0])
                        w.int(item[1])
                w.punct("}")
            w.punct("}")
        elif k == 0x33:
            objs = f["objects"]
            w.begin_array(len(objs))
            for i, rec in enumerate(objs):
                _write_object(w, rec, f"object {i} ({rec.get('desc')})")
            w.punct("}")
        else:
            raise FormatError(f"keyword {k:#x} at the top level")
    f.done({*HEADER.values(), "colors", "commands", "placement", "skipped", "objects"})
    return w.bytes()
