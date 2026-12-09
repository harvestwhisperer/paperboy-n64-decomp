"""Cinema files: movie sets (.CDB), cinema scenes (.CEB) and world descriptions (.WDB).

Each loader replays the game's reader on the file's tokens (gol_bin.Reader, the values
GolBinParser hands the game) and returns plain dicts/lists (JSON-ready):
- `load_cdb`: GolMovieSet::load (src/seg3/movie_set.cpp), Movie::read (src/seg3/movie.cpp),
  MovieCameraEvent/MovieModelEvent/MoviePlacementEvent/MovieLightEvent::read and
  MovieAmbientEvent::read (src/seg3/movie_*_event.cpp, movie.cpp);
- `load_ceb`: CinemaScene::load (src/seg3/cinema_scene.cpp) and the element parsers
  (CinemaSound::parseSound, CinemaPositionalSound::parsePositional, CinemaParticles::parseParticles,
  CinemaColorRamp::parseRamp, CinemaFade::parseFade, CinemaText::parseText,
  CinemaImage::parseImage, CinemaScreenElement::parseScreenToken, CinemaElement::parseModel);
- `load_wdb`: World::load and its block readers (src/seg3/world.cpp).
A token the game would reject (parseError) or misread raises CinemaError. Keyword names:
keywords/{CDB,CEB,WDB}.tsv. Format notes: research/assets/scripts.md.
"""
from __future__ import annotations

import gol_bin


class CinemaError(Exception):
    pass


class In:
    def __init__(self, data):
        self.r = gol_bin.Reader(data)

    def next(self):
        return self.r.next()

    def key(self):
        k, v = self.r.next()
        if k != "key":
            raise CinemaError(f"expected a keyword, got {k} {v!r}")
        return v

    def expect_key(self, want):
        v = self.key()
        if v != want:
            raise CinemaError(f"expected keyword {want:#x}, got {v:#x}")

    def expect(self, kind):
        k, v = self.r.next()
        if k != kind:
            raise CinemaError(f"expected {kind}, got {k} {v!r}")

    def int(self):
        k, v = self.r.next()
        if k == "float":  # GolFileParser::readInt converts
            return int(v)
        if k != "int":
            raise CinemaError(f"expected an int, got {k} {v!r}")
        return v

    def float(self):
        k, v = self.r.next()
        if k not in ("int", "float"):
            raise CinemaError(f"expected a number, got {k} {v!r}")
        return float(v)

    def string(self):
        k, v = self.r.next()
        if k != "str":
            raise CinemaError(f"expected a string, got {k} {v!r}")
        return v

    def opt_name(self):
        """A record's optional name: a string, else the token is pushed back (World::read*)."""
        t = self.r.next()
        if t[0] == "str":
            return t[1]
        self.r.push_back(t)
        return None

    def array(self):
        """GolFileParser::beginArray: `[ n ] {`."""
        self.expect("[")
        n = self.int()
        self.expect("]")
        self.expect("{")
        return n

    def floats(self, n):
        return [self.float() for _ in range(n)]

    def ints(self, n):
        return [self.int() for _ in range(n)]

    def fields(self):
        """The keywords of a `{ ... }` body up to its `}` (the opening brace already read)."""
        while True:
            k, v = self.r.next()
            if k == "}":
                return
            if k != "key":
                raise CinemaError(f"expected a field keyword, got {k} {v!r}")
            yield v

    def names(self):
        """A name list: `[ n ] { "a" "b" ... }`."""
        n = self.array()
        out = [self.string() for _ in range(n)]
        self.expect("}")
        return out


def _bad(where, tok):
    raise CinemaError(f"{where}: keyword {tok:#x} (parseError)")


# ---------------------------------------------------------------- CDB
def _event(inp, kind, fields):
    """Movie*Event::read: `kind name { fields }`; returns the event with start, end."""
    inp.expect_key(kind)
    ev = {"name": inp.string(), "start": 0, "duration": 0}
    inp.expect("{")
    for t in inp.fields():
        if t == 0x2B:
            ev["start"] = inp.int()
        elif t == 0x2C:
            ev["duration"] = inp.int()
        elif t in fields:
            fields[t](ev)
        # the event readers ignore other keywords (no default case)
        else:
            raise CinemaError(f"event {ev['name']}: keyword {t:#x} (ignored by the game)")
    ev["end"] = ev["start"] + ev["duration"]
    return ev


def load_cdb(data):
    inp = In(data)
    out = {"worlds": [], "movies": []}
    while True:
        k, tok = inp.next()
        if k is None:
            break
        if k != "key":
            raise CinemaError(f"top level: {k} {tok!r}")
        if tok == 0x28:
            out["worlds"] = inp.names()
        elif tok == 0x27:
            for _ in range(inp.array()):
                inp.expect_key(0x27)
                out["movies"].append(_movie(inp, inp.string()))
            inp.expect("}")
        else:
            _bad("movie set", tok)
    return out


def _movie(inp, name):
    m = {"name": name, "rate": None, "length": 0, "cameras": [], "models": [], "placements": [],
         "ambients": [], "lights": []}

    def s(key, k):
        return lambda ev: ev.__setitem__(key, inp.string() if k == "s" else None)

    def setv(key, fn):
        return lambda ev: ev.__setitem__(key, fn())

    def model(kind):
        def f(ev):
            ev["kind"] = kind
            ev["model"] = inp.string()
        return f

    def tracks(ev):
        n = inp.array()
        ev["tracks"] = [dict(zip(("world", "maf", "track", "material", "slot"), inp.ints(5))) for _ in range(n)]
        inp.expect("}")

    def flicker(ev):
        ev["flicker"] = inp.ints(2)

    camera = {0x2A: setv("camera", inp.string), 0x2D: setv("anim", inp.int)}
    place = {0x33: setv("position", lambda: inp.floats(3)), 0x34: setv("orientation", lambda: inp.floats(6))}
    models = dict(place)
    models.update({0x2F: model("entity"), 0x30: model("anim_entity"), 0x31: model("bsp_entity"),
                   0x2D: setv("anim", inp.int), 0x36: tracks})
    models[0x32] = lambda ev: ev.update(kind="billboard", billboard=inp.ints(2))
    color = {0x38: setv("color", lambda: inp.ints(3)), 0x3C: flicker}
    light = dict(color)
    light[0x39] = setv("direction", lambda: inp.floats(3))
    lists = {0x29: ("cameras", 0x29, camera), 0x2E: ("models", 0x2E, models),
             0x37: ("placements", 0x37, place), 0x35: ("ambients", 0x35, color), 0x3A: ("lights", 0x3A, light)}
    inp.expect("{")
    for t in inp.fields():
        if t in lists:
            key, kind, fields = lists[t]
            n = inp.array()
            m[key] = [_event(inp, kind, fields) for _ in range(n)]
            inp.expect("}")
        elif t == 0x3B:
            m["rate"] = inp.int()
        elif t == 0x2C:
            m["length"] = inp.int()
        else:
            _bad(f"movie {name}", t)
    m["length_from_file"] = m["length"]
    if m["length"] == 0:  # Movie::read: the cameras' last end
        m["length"] = max([c["end"] for c in m["cameras"]], default=0)
    return m


# ---------------------------------------------------------------- CEB
EFFECT_TOKENS = {0x50 + i: name for i, name in enumerate(
    ("event_start", "event_stop", "camera_start", "camera_stop", "model_start", "model_stop",
     "placement_start", "placement_stop", "ambient_start", "ambient_stop", "light_start", "light_stop"))}
ELEMENT_TOKENS = {0x2B: "color_ramps", 0x2F: "sounds", 0x36: "positional_sounds", 0x3C: "particles",
                  0x60: "fades", 0x3F: "texts", 0x4D: "images"}
LIST_TOKENS = {0x27: "emb_sets", 0x28: "string_tables", 0x29: "fonts", 0x2A: "image_sets", 0x5C: "sound_banks"}
ATTACH = {0x5D: "anim_entity", 0x5E: "entity", 0x5F: "bsp_entity"}


def _attach(inp, el, t, where):
    """CinemaElement::parseModel: the world object an element follows."""
    if t not in ATTACH:
        _bad(where, t)
    el["attach"] = {"kind": ATTACH[t], "name": inp.string()}


def _sound_field(inp, el, t):
    """CinemaSound::parseSoundToken; False for a keyword it does not take."""
    if t == 0x30:
        el["bank"], el["effect"] = inp.ints(2)
    elif t == 0x31:
        el["priority"] = inp.int()
    elif t == 0x32:
        el["volume"] = inp.float()
    elif t == 0x33:
        el["pitch"] = inp.float()
    elif t == 0x34:
        el["pan"] = inp.float()
    elif t == 0x35:
        el["loop"] = True
    else:
        return False
    return True


def _screen_field(inp, el, t, where):
    """CinemaScreenElement::parseScreenToken."""
    names = {0x43: "x", 0x44: "y", 0x47: "width", 0x48: "height", 0x49: "velocity_x",
             0x4A: "velocity_y", 0x4B: "grow_x", 0x4C: "grow_y"}
    if t in names:
        el[names[t]] = inp.float()
    elif t == 0x45:
        el["center_x"] = True
    elif t == 0x46:
        el["center_y"] = True
    elif t == 0x66:
        el["color"] = inp.ints(3)
    else:
        _bad(where, t)


def _element(inp, kind, scene):
    el = {"name": inp.string()}
    where = f"{ELEMENT_TOKENS[kind]} {el['name']}"
    inp.expect("{")
    for t in inp.fields():
        if kind == 0x2F:
            if not _sound_field(inp, el, t):
                _bad(where, t)
        elif kind == 0x36:
            if t == 0x37:
                el["min_distance"] = inp.float()
            elif t == 0x38:
                el["max_distance"] = inp.float()
            elif t == 0x39:
                el["position"] = inp.floats(3)
            elif t == 0x3A:
                el["follow_object"] = True
            elif t == 0x3B:
                el["joint"] = inp.int()
            elif not _sound_field(inp, el, t):
                _attach(inp, el, t, where)
        elif kind == 0x3C:
            if t == 0x3D:
                el["emb_set"] = inp.int()
                el["emitter"] = inp.string()
            elif t == 0x39:
                el["position"] = inp.floats(3)
            elif t == 0x3E:
                el["orientation"] = inp.floats(6)
            elif t == 0x3A:
                el["follow_object"] = True
            elif t == 0x3B:
                el["joint"] = inp.int()
            else:
                _attach(inp, el, t, where)
        elif kind == 0x2B:
            if t == 0x2C:
                el["constants"] = inp.ints(3)
            elif t == 0x2D:
                el["start"] = inp.ints(3)
            elif t == 0x2E:
                el["rate"] = inp.floats(3)
            else:
                _attach(inp, el, t, where)
        elif kind == 0x60:
            if t == 0x61:
                el["duration_ms"] = inp.int()
            elif t == 0x62:
                d = inp.key()
                if d not in (0x63, 0x64):
                    _bad(where, d)
                el["direction"] = "in" if d == 0x63 else "out"
            elif t == 0x65:
                el["material"] = inp.string()
            elif t == 0x66:
                el["color"] = inp.ints(3)
            else:
                _attach(inp, el, t, where)
        elif kind == 0x3F:
            if t == 0x40:
                el["string_table"], el["string_entry"] = inp.ints(2)
            elif t == 0x41:
                el["text"] = inp.string()
            elif t == 0x42:
                el["font"] = inp.string()
            else:
                _screen_field(inp, el, t, where)
        elif kind == 0x4D:
            if t == 0x4D:
                el["image"] = inp.string()
            else:
                _screen_field(inp, el, t, where)
    if kind in (0x2F, 0x36) and "bank" not in el:
        raise CinemaError(f"{where}: no sound bank (parseError 0x13)")
    if kind == 0x4D and not el.get("image"):
        raise CinemaError(f"{where}: no image (parseError 0x13)")
    if kind == 0x3F and not el.get("font"):
        raise CinemaError(f"{where}: no font (parseError 0x13)")
    if kind in (0x2F, 0x36) and el["bank"] >= len(scene["sound_banks"]):
        raise CinemaError(f"{where}: sound bank {el['bank']} out of range")
    return el


def load_ceb(data):
    inp = In(data)
    scene = {k: [] for k in LIST_TOKENS.values()}
    scene.update({k: [] for k in ELEMENT_TOKENS.values()})
    scene["effects"] = {k: [] for k in EFFECT_TOKENS.values()}
    while True:
        k, tok = inp.next()
        if k is None:
            break
        if k != "key":
            raise CinemaError(f"top level: {k} {tok!r}")
        if tok in LIST_TOKENS:
            scene[LIST_TOKENS[tok]] = inp.names()
        elif tok in ELEMENT_TOKENS:
            n = inp.array()
            for _ in range(n):
                inp.expect_key(tok)
                scene[ELEMENT_TOKENS[tok]].append(_element(inp, tok, scene))
            inp.expect("}")
        elif tok in EFFECT_TOKENS:
            n = inp.array()
            for _ in range(n):
                inp.expect_key(tok)
                name = inp.string()
                inp.expect("{")
                kind = inp.key()
                state = inp.key()
                if state not in (0x4E, 0x4F):
                    raise CinemaError(f"effect {name}: state {state:#x} (parseError 0x13)")
                target = inp.string()
                inp.expect("}")
                if kind not in ELEMENT_TOKENS:
                    raise CinemaError(f"effect {name}: element kind {kind:#x} (parseError)")
                if not any(e["name"][:8] == target[:8] for e in scene[ELEMENT_TOKENS[kind]]):
                    raise CinemaError(f"effect {name}: {target}: Unable to find effect")
                scene["effects"][EFFECT_TOKENS[tok]].append(
                    {"name": name, "element": ELEMENT_TOKENS[kind], "target": target, "on": state == 0x4E})
            inp.expect("}")
        else:  # CinemaScene::load ignores other keywords
            raise CinemaError(f"top level: keyword {tok:#x} (ignored by the game)")
    return scene


# ---------------------------------------------------------------- WDB
NAME_LISTS = {0x27: "textures", 0x28: "material_sets", 0x29: "anim_sets", 0x2A: "models",
              0x2B: "material_tables", 0x2C: "skeletons", 0x2D: "bsp_trees", 0x40: "bounding_volumes",
              0x3D: "mafs"}
# the extension N64Scene appends (binary files: the parser's own extension, see RESOURCE_EXT)
NAME_EXT = {"textures": ".tdf", "material_sets": ".mdf", "anim_sets": ".adf", "models": ".gdf",
            "material_tables": ".gdf", "skeletons": ".sdf", "bsp_trees": ".bdf", "mafs": ".maf"}
RESOURCE_EXT = {".tdf": "TDB", ".mdf": "MDB", ".adf": "ADB", ".gdf": "GDB", ".sdf": "SDB", ".bdf": "BDB",
                ".maf": "MAB"}
OBJECT_BLOCKS = {0x2E: "entities", 0x2F: "anim_entities", 0x30: "bsp_entities", 0x41: "bounded_entities"}


def _lod(dist):
    return None if dist < 0 else dist  # < 0: unlimited (1e37)


def _object(inp, block, w):
    inp.expect_key(block)
    o = {"name": inp.opt_name(), "lods": [], "position": [0.0, 0.0, 0.0],
         "orientation": [1.0, 0.0, 0.0, 0.0, 0.0, 1.0]}
    if block != 0x41:
        o["scale"] = 1.0
    inp.expect("{")
    where = f"{OBJECT_BLOCKS[block]} {o['name']}"
    for t in inp.fields():
        if t == 0x31:
            o["position"] = inp.floats(3)
        elif t == 0x32:
            o["orientation"] = inp.floats(6)
        elif t == 0x2B and block != 0x41:
            table, slot = inp.ints(2)
            o.setdefault("material_tables", {})[slot] = table
        elif t == 0x2B:
            o["material_table"] = inp.int()
        elif t == 0x2A and block == 0x2E:
            o["lods"].append({"model": inp.int(), "distance": _lod(inp.float())})
        elif t == 0x33 and block == 0x2F:
            o["lods"].append(dict(zip(("model", "skeleton", "anim_set"), inp.ints(3)), distance=_lod(inp.float())))
        elif t == 0x2C and block == 0x2F:
            o["lods"].append(dict(zip(("skeleton", "anim_set"), inp.ints(2)), distance=_lod(inp.float())))
        elif t == 0x34 and block == 0x30:
            o["lods"].append(dict(zip(("model", "bsp_tree"), inp.ints(2)), distance=_lod(inp.float())))
        elif t == 0x40 and block == 0x41:
            o["bounding_volume"] = inp.int()
        elif t == 0x35 and block == 0x2F:
            k, v = inp.next()
            if k not in ("str", "int"):
                raise CinemaError(f"{where}: anim {k}")
            o["anim"] = v
        elif t == 0x36 and block != 0x41:
            o["scale"] = inp.float()
        elif t == 0x3E and block != 0x41:
            n = inp.array()
            o["tracks"] = [dict(zip(("maf", "track", "frame", "slot"), inp.ints(4))) for _ in range(n)]
            inp.expect("}")
        elif t == 0x3F and block != 0x41:
            o["spin"] = inp.floats(2)
        elif t == 0x42 and block != 0x41:
            o["flag2"] = True
        elif t == 0x4C and block in (0x2E, 0x2F):
            o["rotated"] = True
        else:
            _bad(where, t)
    if block == 0x41:
        del o["lods"]
    return o


def load_wdb(data):
    inp = In(data)
    w = {k: [] for k in NAME_LISTS.values()}
    w.update({k: [] for k in OBJECT_BLOCKS.values()})
    w.update(billboards=[], cameras=[], ambient_lights=[], directional_lights=[])
    while True:
        k, tok = inp.next()
        if k is None:
            break
        if k != "key":
            raise CinemaError(f"top level: {k} {tok!r}")
        if tok in NAME_LISTS:
            w[NAME_LISTS[tok]] = inp.names()
        elif tok in OBJECT_BLOCKS:
            n = inp.array()
            w[OBJECT_BLOCKS[tok]] = [_object(inp, tok, w) for _ in range(n)]
            inp.expect("}")
        elif tok == 0x37:
            n = inp.array()
            for _ in range(n):
                inp.expect_key(0x37)
                inp.expect("{")
                b = {"radius": None}
                for t in inp.fields():
                    if t == 0x2B:
                        b["frame_table"], b["frame"] = inp.ints(2)
                    elif t == 0x31:
                        b["position"] = inp.floats(3)
                    elif t == 0x38:
                        b["axis"] = inp.floats(3)
                    elif t == 0x39:
                        b["material"] = inp.string()
                    elif t == 0x3A:
                        b["width"] = inp.float()
                    elif t == 0x3B:
                        b["height"] = inp.float()
                    elif t == 0x3C:
                        b["radius"] = inp.float()
                    elif t == 0x3E:
                        b["maf"], b["track"] = inp.ints(2)
                    else:
                        _bad("billboard", t)
                w["billboards"].append(b)
            inp.expect("}")
        elif tok == 0x43:
            n = inp.array()
            for _ in range(n):
                inp.expect_key(0x43)
                c = {"name": inp.opt_name(), "target": None, "position": [0.0, 0.0, 0.0],
                     "near": 1.0, "far": 100.0, "fov": 65.0}
                inp.expect("{")
                for t in inp.fields():
                    if t == 0x2F:
                        c["target"], c["target_node"] = inp.ints(2)
                    elif t == 0x35:
                        k2, v = inp.next()
                        if k2 not in ("str", "int"):
                            raise CinemaError(f"camera {c['name']}: anim {k2}")
                        c["anim"] = v
                    elif t == 0x31:
                        c["position"] = inp.floats(3)
                    elif t == 0x44:
                        c["look_at"] = inp.floats(3)
                    elif t == 0x32:
                        c["orientation"] = inp.floats(6)
                    elif t == 0x45:
                        c["near"] = inp.float()
                    elif t == 0x46:
                        c["far"] = inp.float()
                    elif t == 0x47:
                        c["fov"] = inp.float()
                    else:
                        _bad(f"camera {c['name']}", t)
                w["cameras"].append(c)
            inp.expect("}")
        elif tok in (0x48, 0x49):
            key = "ambient_lights" if tok == 0x48 else "directional_lights"
            n = inp.array()
            for _ in range(n):
                inp.expect_key(tok)
                lt = {"name": inp.opt_name()}
                inp.expect("{")
                for t in inp.fields():
                    if t == 0x4A:
                        lt["color"] = inp.ints(3)
                    elif t == 0x4B and tok == 0x49:
                        lt["direction"] = inp.floats(3)
                    else:
                        _bad(key, t)
                w[key].append(lt)
            inp.expect("}")
        else:  # World::load's switch skips other keywords
            raise CinemaError(f"top level: keyword {tok:#x} (skipped by the game)")
    return w
