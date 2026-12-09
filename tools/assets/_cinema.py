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
A token the game would reject (parseError) or misread (readInt of a float, readFloat of an
int) raises CinemaError. Keyword names: keywords/{CDB,CEB,WDB}.tsv. Format notes:
research/assets/scripts.md.

`write_cdb`/`write_ceb` are the reverse (plain tokens compiled by _gamedata.Writer). The CDB/CEB
JSON is lossless: a block or record holds only the fields its file has, in the file's order,
and the writers follow that order; values a reader derives (an event's `end`, a movie's
`frames`) are ignored. WDB has no writer yet (11 of 16 use struct definitions; its JSON fills
in defaults and folds negative LOD distances to null).
"""
from __future__ import annotations

import gol_bin
from _gamedata import Writer, round_f32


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
        """GolFileParser::readInt: an integer token (another kind leaves the last int)."""
        k, v = self.r.next()
        if k != "int":
            raise CinemaError(f"expected an int, got {k} {v!r}")
        return v

    def float(self):
        """GolFileParser::readFloat: a float token (another kind leaves the last float)."""
        k, v = self.r.next()
        if k != "float":
            raise CinemaError(f"expected a float, got {k} {v!r}")
        return round_f32(v)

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


# ---------------------------------------------------------------- shared field tables
# A record's fields: {keyword: (field, how)}. how: "i"/"f"/"s" one int/float/string, "3f" ...
# that many, "flag" the keyword alone (True); a tuple of fields with a tuple of hows reads
# several values after one keyword into several fields; the rest are per-format specials.
# The JSON keeps a record's fields in the file's order and only those the file has, so the
# writers put them back in that order.


def _get(inp, how):
    if how == "i":
        return inp.int()
    if how == "f":
        return inp.float()
    if how == "s":
        return inp.string()
    if how == "flag":
        return True
    n, h = int(how[:-1]), how[-1]
    return [_get(inp, h) for _ in range(n)]


def _put(w, how, v):
    if how == "i":
        w.int(v)
    elif how == "f":
        w.float(v)
    elif how == "s":
        w.str(v)
    elif how != "flag":
        n, h = int(how[:-1]), how[-1]
        if not isinstance(v, list) or len(v) != n:
            raise CinemaError(f"expected {n} values, got {v!r}")
        for x in v:
            _put(w, h, x)


def _read_field(inp, rec, field, how):
    """One table field (the specials are the caller's)."""
    if isinstance(field, tuple):
        for f, h in zip(field, how):
            rec[f] = _get(inp, h)
    else:
        rec[field] = _get(inp, how)


def _writer_table(table):
    """{field: (keyword, how)} from a reader table, and the fields written with another one."""
    out, rest = {}, set()
    for tok, (field, how) in table.items():
        if isinstance(field, tuple):
            out[field[0]] = (tok, field, how)
            rest |= set(field[1:])
        else:
            out[field] = (tok, field, how)
    return out, rest


def _write_fields(w, rec, table, special=None, derived=(), where=""):
    """A record's fields in the JSON's order; `special(w, field, v)` writes the fields outside
    the table (False for a field it does not know)."""
    by_field, rest = _writer_table(table)
    for field, v in rec.items():
        if field in derived or field in rest:
            continue
        if field in by_field:
            tok, f, how = by_field[field]
            if how == "flag" and not v:
                continue
            w.key(tok)
            if isinstance(f, tuple):
                for ff, h in zip(f, how):
                    _put(w, h, rec[ff])
            else:
                _put(w, how, v)
        elif special is None or not special(w, field, v):
            raise CinemaError(f"{where}: unknown field {field!r}")


def _write_names(w, names):
    """`[ n ] { "a" "b" ... }` (In.names)."""
    w.begin_array(len(names))
    for n in names:
        w.str(n)
    w.punct("}")


# ---------------------------------------------------------------- CDB
_PLACE = {0x33: ("position", "3f"), 0x34: ("orientation", "6f")}
_COLOR = {0x38: ("color", "3i"), 0x3C: ("flicker", "2i")}
MODEL_KINDS = {0x2F: "entity", 0x30: "anim_entity", 0x31: "bsp_entity", 0x32: "billboard"}
# Movie::read's event lists: keyword -> (movie field, the event's fields); every event also
# takes Start/Duration (Movie*Event::read)
EVENT_COMMON = {0x2B: ("start", "i"), 0x2C: ("duration", "i")}
CDB_LISTS = {
    0x29: ("cameras", {0x2A: ("camera", "s"), 0x2D: ("anim", "i")}),
    0x2E: ("models", {**_PLACE, **{t: ("kind", "kind") for t in MODEL_KINDS}, 0x2D: ("anim", "i"),
                      0x36: ("tracks", "tracks")}),
    0x37: ("placements", _PLACE),
    0x35: ("ambients", _COLOR),
    0x3A: ("lights", {**_COLOR, 0x39: ("direction", "3f")}),
}
MOVIE_FIELDS = {0x3B: ("rate", "i"), 0x2C: ("length", "i")}
TRACK = ("world", "maf", "track", "material", "slot")
# derived on load, ignored by the writer: an event's end, the world objects resolve_cdb finds
# (cinema.py); a movie's frames (Movie::read: the length, else the cameras' last end)
EVENT_DERIVED = ("end", "world_camera", "world_object")
MOVIE_DERIVED = ("frames",)


def _event(inp, kind, fields):
    """Movie*Event::read: `kind name { fields }`. The event has the fields the file gives, in
    its order; `end` (start + duration, each 0 when absent) is derived."""
    inp.expect_key(kind)
    ev = {"name": inp.string()}
    inp.expect("{")
    for t in inp.fields():
        if t in EVENT_COMMON:
            _read_field(inp, ev, *EVENT_COMMON[t])
        elif t in fields:
            field, how = fields[t]
            if how == "kind":  # MovieModelEvent::read: the world object's kind and name
                ev["kind"] = MODEL_KINDS[t]
                if t == 0x32:
                    ev["billboard"] = inp.ints(2)
                else:
                    ev["model"] = inp.string()
            elif how == "tracks":
                n = inp.array()
                ev["tracks"] = [dict(zip(TRACK, inp.ints(5))) for _ in range(n)]
                inp.expect("}")
            else:
                _read_field(inp, ev, field, how)
        # the event readers ignore other keywords (no default case)
        else:
            raise CinemaError(f"event {ev['name']}: keyword {t:#x} (ignored by the game)")
    ev["end"] = ev.get("start", 0) + ev.get("duration", 0)
    return ev


def load_cdb(data):
    """GolMovieSet::load: `worlds` and `movies`, in the file's order."""
    inp = In(data)
    out = {}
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
                out.setdefault("movies", []).append(_movie(inp, inp.string()))
            inp.expect("}")
        else:
            _bad("movie set", tok)
    return out


def _movie(inp, name):
    """Movie::read: rate, length and the event lists the file gives, in its order; `frames`
    (the length, else the cameras' last end) is derived."""
    m = {"name": name}
    inp.expect("{")
    for t in inp.fields():
        if t in CDB_LISTS:
            key, fields = CDB_LISTS[t]
            n = inp.array()
            m[key] = [_event(inp, t, fields) for _ in range(n)]
            inp.expect("}")
        elif t in MOVIE_FIELDS:
            _read_field(inp, m, *MOVIE_FIELDS[t])
        else:
            _bad(f"movie {name}", t)
    m["frames"] = m.get("length", 0) or max([c["end"] for c in m.get("cameras", [])], default=0)
    return m


def write_cdb(d):
    """load_cdb's JSON back to the file (the reverse of GolMovieSet::load): the fields as the
    JSON orders them; the derived ones (EVENT_DERIVED, MOVIE_DERIVED) are ignored."""
    w = Writer()
    lists = {key: (t, fields) for t, (key, fields) in CDB_LISTS.items()}
    for k, v in d.items():
        if k == "worlds":
            w.key(0x28)
            _write_names(w, v)
        elif k == "movies":
            w.key(0x27)
            w.begin_array(len(v))
            for m in v:
                w.key(0x27)
                w.str(m["name"])
                w.punct("{")
                for field, x in m.items():
                    if field in ("name",) + MOVIE_DERIVED:
                        continue
                    if field in lists:
                        t, fields = lists[field]
                        w.key(t)
                        w.begin_array(len(x))
                        for ev in x:
                            _write_event(w, t, ev, fields)
                        w.punct("}")
                    else:
                        _write_fields(w, {field: x}, MOVIE_FIELDS, where=f"movie {m['name']}")
                w.punct("}")
            w.punct("}")
        else:
            raise CinemaError(f"movie set: unknown field {k!r}")
    return w.bytes()


def _write_event(w, kind, ev, fields):
    w.key(kind)
    w.str(ev["name"])
    w.punct("{")
    table = {t: f for t, f in {**EVENT_COMMON, **fields}.items() if f[1] not in ("kind", "tracks")}
    kinds = {v: t for t, v in MODEL_KINDS.items()}

    def special(w, field, v):
        if field == "kind" and kind == 0x2E:
            if v not in kinds:
                raise CinemaError(f"event {ev['name']}: model kind {v!r}")
            w.key(kinds[v])
            if v == "billboard":
                _put(w, "2i", ev["billboard"])
            else:
                w.str(ev["model"])
        elif field in ("model", "billboard") and kind == 0x2E:
            if "kind" not in ev:
                raise CinemaError(f"event {ev['name']}: {field} without kind")
        elif field == "tracks" and kind == 0x2E:
            w.key(0x36)
            w.begin_array(len(v))
            for tr in v:
                for f in TRACK:
                    w.int(tr[f])
            w.punct("}")
        else:
            return False
        return True

    _write_fields(w, {k: v for k, v in ev.items() if k != "name"}, table, special, EVENT_DERIVED,
                  f"event {ev['name']}")
    w.punct("}")


# ---------------------------------------------------------------- CEB
EFFECT_TOKENS = {0x50 + i: name for i, name in enumerate(
    ("event_start", "event_stop", "camera_start", "camera_stop", "model_start", "model_stop",
     "placement_start", "placement_stop", "ambient_start", "ambient_stop", "light_start", "light_stop"))}
ELEMENT_TOKENS = {0x2B: "color_ramps", 0x2F: "sounds", 0x36: "positional_sounds", 0x3C: "particles",
                  0x60: "fades", 0x3F: "texts", 0x4D: "images"}
LIST_TOKENS = {0x27: "emb_sets", 0x28: "string_tables", 0x29: "fonts", 0x2A: "image_sets", 0x5C: "sound_banks"}
ATTACH = {0x5D: "anim_entity", 0x5E: "entity", 0x5F: "bsp_entity"}
FADE_DIRECTION = {0x63: "in", 0x64: "out"}

# CinemaSound::parseSoundToken
_SOUND = {0x30: (("bank", "effect"), ("i", "i")), 0x31: ("priority", "i"), 0x32: ("volume", "f"),
          0x33: ("pitch", "f"), 0x34: ("pan", "f"), 0x35: ("loop", "flag")}
# CinemaScreenElement::parseScreenToken
_SCREEN = {0x43: ("x", "f"), 0x44: ("y", "f"), 0x47: ("width", "f"), 0x48: ("height", "f"),
           0x49: ("velocity_x", "f"), 0x4A: ("velocity_y", "f"), 0x4B: ("grow_x", "f"),
           0x4C: ("grow_y", "f"), 0x45: ("center_x", "flag"), 0x46: ("center_y", "flag"),
           0x66: ("color", "3i")}
# CinemaElement::parseModel: the world object an element follows ({"kind", "name"})
_ATTACH = {t: ("attach", "attach") for t in ATTACH}
# each element parser's keywords (the order they are tested in does not matter: no overlaps)
ELEMENT_FIELDS = {
    0x2F: _SOUND,  # CinemaSound::parseSound
    0x36: {0x37: ("min_distance", "f"), 0x38: ("max_distance", "f"), 0x39: ("position", "3f"),
           0x3A: ("follow_object", "flag"), 0x3B: ("joint", "i"), **_SOUND, **_ATTACH},
    0x3C: {0x3D: (("emb_set", "emitter"), ("i", "s")), 0x39: ("position", "3f"),
           0x3E: ("orientation", "6f"), 0x3A: ("follow_object", "flag"), 0x3B: ("joint", "i"), **_ATTACH},
    0x2B: {0x2C: ("constants", "3i"), 0x2D: ("start", "3i"), 0x2E: ("rate", "3f"), **_ATTACH},
    0x60: {0x61: ("duration_ms", "i"), 0x62: ("direction", "direction"), 0x65: ("material", "s"),
           0x66: ("color", "3i"), **_ATTACH},
    0x3F: {0x40: (("string_table", "string_entry"), ("i", "i")), 0x41: ("text", "s"), 0x42: ("font", "s"),
           **_SCREEN},
    0x4D: {0x4D: ("image", "s"), **_SCREEN},
}


def _element(inp, kind, scene):
    """The element parsers (ELEMENT_FIELDS): `kind name { fields }`, the fields in the file's
    order."""
    el = {"name": inp.string()}
    where = f"{ELEMENT_TOKENS[kind]} {el['name']}"
    fields = ELEMENT_FIELDS[kind]
    inp.expect("{")
    for t in inp.fields():
        if t not in fields:
            _bad(where, t)
        field, how = fields[t]
        if how == "attach":
            el["attach"] = {"kind": ATTACH[t], "name": inp.string()}
        elif how == "direction":
            d = inp.key()
            if d not in FADE_DIRECTION:
                _bad(where, d)
            el["direction"] = FADE_DIRECTION[d]
        else:
            _read_field(inp, el, field, how)
    if kind in (0x2F, 0x36) and "bank" not in el:
        raise CinemaError(f"{where}: no sound bank (parseError 0x13)")
    if kind == 0x4D and not el.get("image"):
        raise CinemaError(f"{where}: no image (parseError 0x13)")
    if kind == 0x3F and not el.get("font"):
        raise CinemaError(f"{where}: no font (parseError 0x13)")
    if kind in (0x2F, 0x36) and el["bank"] >= len(scene.get("sound_banks", [])):
        raise CinemaError(f"{where}: sound bank {el['bank']} out of range")
    return el


def load_ceb(data):
    """CinemaScene::load: the lists, element blocks and effect blocks the file has, in its
    order; `effects` holds the effect blocks by kind (EFFECT_TOKENS)."""
    inp = In(data)
    scene = {}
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
            els = scene.setdefault(ELEMENT_TOKENS[tok], [])
            for _ in range(n):
                inp.expect_key(tok)
                els.append(_element(inp, tok, scene))
            inp.expect("}")
        elif tok in EFFECT_TOKENS:
            n = inp.array()
            effects = scene.setdefault("effects", {}).setdefault(EFFECT_TOKENS[tok], [])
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
                if not any(e["name"][:8] == target[:8] for e in scene.get(ELEMENT_TOKENS[kind], [])):
                    raise CinemaError(f"effect {name}: {target}: Unable to find effect")
                effects.append({"name": name, "element": ELEMENT_TOKENS[kind], "target": target,
                                "on": state == 0x4E})
            inp.expect("}")
        else:  # CinemaScene::load ignores other keywords
            raise CinemaError(f"top level: keyword {tok:#x} (ignored by the game)")
    return scene


def write_ceb(s):
    """load_ceb's JSON back to the file: a block per list, element kind and effect kind, in
    the JSON's order (`effects` expands in place)."""
    w = Writer()
    lists = {v: t for t, v in LIST_TOKENS.items()}
    elements = {v: t for t, v in ELEMENT_TOKENS.items()}
    effects = {v: t for t, v in EFFECT_TOKENS.items()}
    attach = {v: t for t, v in ATTACH.items()}
    direction = {v: t for t, v in FADE_DIRECTION.items()}
    for key, v in s.items():
        if key in lists:
            w.key(lists[key])
            _write_names(w, v)
        elif key in elements:
            kind = elements[key]
            fields = {t: f for t, f in ELEMENT_FIELDS[kind].items() if f[1] not in ("attach", "direction")}

            def special(w, field, x, kind=kind):
                if field == "attach" and kind in (0x36, 0x3C, 0x2B, 0x60):
                    w.key(attach[x["kind"]])
                    w.str(x["name"])
                elif field == "direction" and kind == 0x60:
                    w.key(0x62)
                    w.key(direction[x])
                else:
                    return False
                return True

            w.key(kind)
            w.begin_array(len(v))
            for el in v:
                w.key(kind)
                w.str(el["name"])
                w.punct("{")
                _write_fields(w, {f: x for f, x in el.items() if f != "name"}, fields, special,
                              where=f"{key} {el['name']}")
                w.punct("}")
            w.punct("}")
        elif key == "effects":
            for ek, lst in v.items():
                tok = effects[ek]
                w.key(tok)
                w.begin_array(len(lst))
                for e in lst:
                    w.key(tok)
                    w.str(e["name"])
                    w.punct("{")
                    w.key(elements[e["element"]])
                    w.key(0x4E if e["on"] else 0x4F)
                    w.str(e["target"])
                    w.punct("}")
                w.punct("}")
        else:
            raise CinemaError(f"scene: unknown field {key!r}")
    return w.bytes()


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
