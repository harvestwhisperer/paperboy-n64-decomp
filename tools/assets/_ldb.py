"""`.LDB` level databases: Ldb_Read (src/seg2/ldb_reader.cpp) replayed into JSON.

A file is a LevelDb section: header strings, an optional camera placement, the UI's colour
and command tables (UI files), and the object list (ObjectRecord, object_record.h) that ends
the file. Field names follow keywords/LDB.tsv; fields the code stores without a known use keep
the struct member's name (`unk4B`). Notes: research/assets/levels.md.
"""
from __future__ import annotations

from _gamedata import FormatError, Keys, Parser

KEYS = Keys("LDB")

# ObjectRecord_Props slots: keyword -> slot (Ldb_ReadObject's 0x56..0x93 cases)
PROP_SLOT = {0x56: 0, 0x57: 1, 0x58: 2, 0x5A: 3, 0x5B: 4, 0x5C: 5, 0x5E: 6, 0x5D: 7, 0x5F: 8,
             0x82: 9, 0x59: 10, 0x61: 12, 0x64: 13, 0x65: 14, 0x92: 15, 0x6D: 16, 0x93: 17}
# names of the link slots 0..10 (UiElement::getLink users: ui_manager, ui_element)
LINK_NAMES = ("uiName", "next", "select", "child", "up", "down", "left", "right", "list",
              "link9", "back")
# makeProps type by the first slot read (Ldb_ReadProps)
PROPS_TYPE = {12: 2, 13: 3, 14: 4, 16: 5, 15: 6, 17: 7}
# the element classes that read each type (ui_manager, ui_option_item, ui_scroll_list,
# level_sign, ui_caption, menu_text_scroller, ui_background_item)
PROPS_KIND = {1: "links", 2: "options", 3: "scrollList", 4: "levelSign", 5: "caption",
              6: "textLines", 7: "clearColor"}

# ObjectRecord::unk48 (GameObject::unkCC) bits: house_events/route (day flags),
# game_object_manager (difficulty, subscriber count)
USE_BITS = ((0x1, "subscriberDay1"), (0x2, "subscriberDay2"), (0x4, "subscriberDay3"),
            (0x10, "otherDay1"), (0x20, "otherDay2"), (0x40, "otherDay3"),
            (0x100, "easy"), (0x200, "medium"), (0x400, "hard"),
            (0x1000, "moreSubscribersThan"), (0x2000, "fewerSubscribersThan"), (0x4000, "bit14"))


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


def _path(p):
    """Ldb_ReadPaths, one path."""
    out = {}
    k = p.key()
    out["anchor"] = {0x4A: "relative", 0x4B: "absolute"}.get(k, f"{k:#x}")  # Path::setRelative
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
    # Path::type: 1 a polyline, 2 a cardinal spline (path.h)
    out["type"] = {0x45: "type0", 0x46: "polyline", 0x47: "spline", 0x48: "type3"}.get(k, f"{k:#x}")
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


def _sphere(p):
    k = p.key()
    return {"anchor": {0x4A: "relative", 0x4B: "absolute"}.get(k, f"{k:#x}"),  # Region::setAttached
            "radius": p.read_float(), "pos": p.read_vec()}


def _data_block(p):
    name = p.read_str()
    n = p.begin_array()
    data = [p.read_int() & 0xFF for _ in range(n)]
    p.expect("}")
    return {"name": name, "data": data}


def _props(rec):
    return rec.setdefault("props", {"kind": None, "links": {}})


def _read_props(p, slot, rec):
    """Ldb_ReadProps: link names (slots 0..10) or the type block of the special slots."""
    props = _props(rec)
    if props["kind"] is None:
        t = PROPS_TYPE.get(slot, 1)
        props["kind"] = PROPS_KIND[t]
        props["type"] = t
    t = props["type"]
    special = {2: 12, 3: 13, 6: 15, 7: 17, 4: 14, 5: 16}.get(t)
    if slot != special:
        if slot > 10:
            # the game writes names[slot] past the links; never in the files
            raise FormatError(f"properties slot {slot} on a type-{t} block")
        props["links"][LINK_NAMES[slot]] = p.read_str()  # "NULL": none
        return
    if t == 2:
        n = p.counted()
        p.expect("{")
        props["options"] = [p.read_str() for _ in range(n)]
        p.expect("}")
    elif t == 3:
        p.expect("{")
        p.next()
        props["rowSpacing"] = p.read_float()
        p.next()
        props["rowsShown"] = p.read_int()
        p.expect("}")
    elif t == 6:
        p.expect("{")
        p.next()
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
        p.next()
        props["mapEye"] = p.read_vec()
        p.next()
        props["mapAngle"] = p.read_float()
        p.next()
        props["mapOffset"] = [p.read_float(), p.read_float()]
        p.next()
        props["unk94"] = p.read_vec()
        p.next()
        props["mapScreenEye"] = p.read_vec()
        p.expect("}")
    elif t == 5:
        p.expect("{")
        k = p.key()
        if k == 0x6E:
            props["mode"] = "blink"
            props["blinks"] = p.read_int()
            props["onTime"] = p.read_int()
            props["offTime"] = p.read_int()
            props["duration"] = p.read_int()
            p.next()
            props["caption"] = p.read_str()
            p.next()
            props["delay"] = p.read_float()
        elif k == 0x6F:
            props["mode"] = "scroll"
            props["scrolls"] = p.read_int()
            props["scrollStep"] = p.read_float()
            props["direction"] = p.read_int()
            props["bottom"] = p.read_float()
            props["top"] = p.read_float()
            props["start"] = p.read_float()
            p.next()
            props["caption"] = p.read_str()
            p.next()
            props["delay"] = p.read_float()
        elif k == 0x78:
            props["mode"] = "static"
            p.next()
            props["caption"] = p.read_str()
        else:
            props["mode"] = f"{k:#x}"
        p.expect("}")


def _object(p):
    """Ldb_ReadObject: one `{ ... }` record of the object list."""
    rec = {}
    while True:
        k = p.key()
        if k == 6:
            break
        if k == 0x34:
            rec["id"] = [p.read_str(), p.read_int()]  # the name is skipped; the number -> unk9
        elif k == 0x35:
            rec["unk35"] = p.next()[1]
        elif k == 0x36:
            rec["desc"] = p.read_str()
        elif k == 0x37:
            rec["pos"] = p.read_vec()
        elif k == 0x38:
            rec["up"] = p.read_vec()
        elif k == 0x39:
            rec["dir"] = p.read_vec()
        elif k == 0x3A:
            rec["pos"] = p.read_vec()
            rec["dir"] = p.read_vec()
            rec["up"] = p.read_vec()
        elif k == 0x3B:
            rec["script"] = p.read_str()
        elif k == 0x3C:
            rec["unk4B"] = p.read_int()
        elif k == 0x3D:
            rec["poseAnim"] = p.read_int()
        elif k == 0x3E:
            rec["poseSeconds"] = p.read_int()
        elif k == 0x3F:
            rec["scale"] = p.read_float()
        elif k == 0x40:
            p.next()
            rec["unk40"] = p.read_int()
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
        elif k == 0x50:
            rec["variant"] = p.read_int()
        elif k == 0x51:
            p.next()
            rec["unk51"] = p.read_int()
        elif k == 0x4E:
            rec["unk4E"] = p.read_int()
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
    return rec


def read(data: bytes) -> dict:
    """Ldb_Read: the whole file as a dict."""
    p = Parser(data)
    out = {}
    while True:
        k = p.key()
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
        elif k in (0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C):
            field = {0x27: "sourceFile", 0x28: "levelName", 0x29: "description", 0x2A: "date",
                     0x2B: "unused2B", 0x2C: "textureFile"}[k]
            out[field] = p.read_str()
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
    return out
