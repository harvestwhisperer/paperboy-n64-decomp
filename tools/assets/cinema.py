"""Cinematics: movie sets (.CDB), cinema scenes (.CEB) and world descriptions (.WDB) as JSON,
with a readable timeline per movie set.

CinemaState::enter (src/seg2/cinema_state.cpp) pushes MOVIES\\<cinema>, loads the movie set
PBOY.CDB or PGRL.CDB (by the player's sex; GolMovieSet::load), which names its worlds
(<world>.WDB, World::load) and holds the movies; then the cinema scene PBOY/PGRL.CEB
(CinemaScene::load), whose effects run when movie events of the same name start or stop.
The loaders replay that code (helper _cinema.py). Writes:
- `cinema/<archive path>.json` for every CDB, CEB and WDB: what the game reads, with the
  files each name refers to (`refs`: archive paths; the formats are the models', images' and
  audio workers'), and for a CDB each event's world object;
- `cinema/<dir>/<SET>.timeline.txt` per movie set: each movie's events by start frame, the
  world objects they use and the scene's effects they trigger;
- `cinema/index.json`: per cinema directory, the sets, worlds, scenes, movies and every
  referenced file (missing ones are reported as problems).
Rebuild (`tools/assets/rebuild.py cinema`): an edited JSON is written back by
_cinema.write_cdb/write_ceb/write_wdb from its `movie_set`/`scene`/`world` (rules there).
Format: research/assets/scripts.md.
"""
from __future__ import annotations

import json
from pathlib import Path

import _cinema
import gol_bin
import jamfs
from _gamedata import FormatError, same_json
from extract import Result

KIND = "cinema"
ORDER = 31
DOC = "cinema/GAMEDATA/MOVIES/<m>/<file>.json, <SET>.timeline.txt: movie sets, scenes, worlds; index.json"

# the extension each WDB name list's files have in the archive (N64Scene appends .tdf ...;
# the binary parsers replace it with their own)
WDB_FILES = {"textures": "TDB", "material_sets": "MDB", "anim_sets": "ADB", "models": "GDB",
             "material_tables": "GDB", "skeletons": "SDB", "bsp_trees": "BDB",
             "bounding_volumes": "BVB", "mafs": "MAB"}
# CEB lists: image sets (GolImageDatabase .idb), sound banks (MusSoundBank: .ptr, .wbk, .bfx),
# .emb sets (ParticleEffectSet .emb + MaterialAnim .mab), string tables (.srf), fonts
CEB_FILES = {"image_sets": ("IDB",), "sound_banks": ("PTR", "WBK", "BFX"), "emb_sets": ("EMB", "MAB"),
             "string_tables": ("SRF",), "fonts": ("FDB",)}


def _file(d, name, ext):
    return jamfs.find(f"{d}/{name}.{ext}".upper())


class Refs:
    def __init__(self, d):
        self.d = d
        self.missing = []

    def __call__(self, name, ext, what):
        p = _file(self.d, name, ext)
        if p is None:
            self.missing.append(f"{what} {name!r}: no {name.upper()}.{ext} in {self.d}")
        return p


def wdb_refs(w, refs):
    out = {}
    for key, ext in WDB_FILES.items():
        out[key] = [refs(n, ext, key) for n in w.get(key, [])]
    return out


def ceb_refs(s, refs):
    out = {}
    for key, exts in CEB_FILES.items():
        out[key] = [{ext: refs(n, ext, key) for ext in exts} for n in s.get(key, [])]
    # images by name: the image set's entries (GolImageDatabase); the BMP of that name here
    out["images"] = [_file(refs.d, e["image"], "BMP") for e in s.get("images", [])]
    return out


def _secs(frames, rate):
    return f"{frames / rate:.2f}s" if rate else f"{frames}f"


def _find(worlds, key, name):
    """GolMovieSet::find*: the first world whose objects of `key` have that name."""
    for wname, w in worlds:
        if w is None:
            continue
        for i, o in enumerate(w.get(key, [])):
            if o.get("name") and o["name"][:8] == name[:8]:
                return wname, i, o
    return None


def _object_files(w, o, refs_of_world):
    """The files a world object's first LOD uses."""
    files = {}
    lods = o.get("lods") or []
    if lods:
        lod = lods[0]
        for k, key in (("model", "models"), ("skeleton", "skeletons"), ("anim_set", "anim_sets"),
                       ("bsp_tree", "bsp_trees")):
            if k in lod and 0 <= lod[k] < len(w.get(key, [])):
                files[k] = refs_of_world[key][lod[k]] or w[key][lod[k]]
    return files


def resolve_cdb(cdb, worlds, wrefs, problems):
    """Each event's world object (GolMovieSet::findCamera/findModel/...)."""
    kinds = {"entity": "entities", "anim_entity": "anim_entities", "bsp_entity": "bsp_entities"}
    for m in cdb.get("movies", []):
        for c in m.get("cameras", []):
            hit = _find(worlds, "cameras", c.get("camera", ""))
            if hit is None:
                problems.append(f"movie {m['name']}: camera event {c['name']}: {c.get('camera')}: Unable to find named camera")
                continue
            wname, i, cam = hit
            c["world_camera"] = {"world": wname, "index": i}
            t = cam.get("target")
            w = dict(worlds)[wname]
            if t is not None and 0 <= t < len(w.get("anim_entities", [])):
                c["world_camera"]["target"] = w["anim_entities"][t].get("name")
        for e in m.get("models", []):
            if e.get("kind") in kinds:
                hit = _find(worlds, kinds[e["kind"]], e["model"])
                if hit is None:
                    problems.append(f"movie {m['name']}: model event {e['name']}: {e['model']}: Unable to find model")
                    continue
                wname, i, o = hit
                e["world_object"] = {"world": wname, "index": i,
                                     "files": _object_files(dict(worlds)[wname], o, wrefs[wname])}


def timeline(path, cdb, ceb, scene_path, worlds):
    lines = [f"# {path}: movie set (GolMovieSet::load); scene {scene_path or '-'} (CinemaScene::load)", ""]
    lines.append("worlds: " + ", ".join(
        f"{n} ({'missing' if w is None else 'empty' if not any(w.values()) else 'ok'})" for n, w in worlds))
    effects = {}
    if ceb:
        for kind, lst in ceb.get("effects", {}).items():
            for e in lst:
                effects.setdefault((kind, e["name"][:8]), []).append(e)
    elements = {}
    if ceb:
        for key in _cinema.ELEMENT_TOKENS.values():
            for el in ceb.get(key, []):
                elements.setdefault((key, el["name"][:8]), el)

    def fx(cls, name, when):
        out = []
        for e in effects.get((f"{cls}_{when}", name[:8]), []) + effects.get((f"event_{when}", name[:8]), []):
            el = elements.get((e["element"], e["target"][:8]), {})
            what = f"{e['element'][:-1]} {e['target']!r} {'on' if e['on'] else 'off'}"
            if "bank" in el:
                banks = ceb.get("sound_banks", [])
                bank = banks[el["bank"]] if el["bank"] < len(banks) else "?"
                what += f" (bank {bank} effect {el['effect']}{', loop' if el.get('loop') else ''})"
            if "direction" in el:
                what += f" (fade {el['direction']} {el.get('duration_ms')} ms)"
            if "image" in el:
                what += f" (image {el['image']})"
            out.append(f"{when}: {what}")
        return out

    for mi, m in enumerate(cdb.get("movies", [])):
        rate = m.get("rate") or 30
        lines += ["", f"movie {mi} {m['name']!r}: {m.get('rate')} frames/s, {m['frames']} frames "
                      f"({_secs(m['frames'], rate)}){'' if m.get('length') else ', length from the cameras'}"]
        evs = []
        for c in m.get("cameras", []):
            wc = c.get("world_camera", {})
            d = f"camera {c['name']!r}: {c.get('camera')!r}"
            if wc:
                d += f" (world {wc['world']}" + (f", follows {wc['target']!r}" if wc.get("target") else "") + ")"
            if "anim" in c:
                d += f", anim {c['anim']}"
            evs.append((c, "camera", d))
        for e in m.get("models", []):
            kind = e.get("kind", "?")
            if kind == "billboard":
                d = f"model {e['name']!r}: billboard {e['billboard']}"
            else:
                d = f"model {e['name']!r}: {kind} {e.get('model')!r}"
                wo = e.get("world_object")
                if wo:
                    files = ", ".join(Path(f).name for f in wo["files"].values())
                    d += f" (world {wo['world']}{': ' + files if files else ''})"
            if "anim" in e:
                d += f", anim {e['anim']}"
            if "tracks" in e:
                d += f", {len(e['tracks'])} material tracks"
            evs.append((e, "model", d))
        for e in m.get("placements", []):
            evs.append((e, "placement", f"placement {e['name']!r}"))
        for e in m.get("ambients", []):
            evs.append((e, "ambient", f"ambient {e['name']!r}: colour {e.get('color')}"))
        for e in m.get("lights", []):
            evs.append((e, "light", f"light {e['name']!r}: colour {e.get('color')}, direction {e.get('direction')}"))
        evs.sort(key=lambda x: (x[0].get("start", 0), x[0]["end"]))
        for e, cls, d in evs:
            start = e.get("start", 0)
            span = f"{start:>4}-{e['end']:<4} {_secs(start, rate):>7}"
            lines.append(f"  {span}  {d}")
            for f in fx(cls, e["name"], "start") + fx(cls, e["name"], "stop"):
                lines.append(" " * 23 + f)
    return "\n".join(lines) + "\n"


def _convert(r):
    """Everything extract writes, by path under the kind's directory: JSON documents as
    objects, text as str."""
    loaders = {"CDB": _cinema.load_cdb, "CEB": _cinema.load_ceb, "WDB": _cinema.load_wdb}
    loaded = {}
    for ext, fn in loaders.items():
        for path in jamfs.by_ext(ext):
            try:
                loaded[path] = fn(jamfs.read(path))
            except (_cinema.CinemaError, gol_bin.DecodeError, ValueError, IndexError) as e:
                r.problems.append(f"{path}: {e}")
    out = {}
    index = {}
    dirs = sorted({p.rpartition("/")[0] for p in loaded})
    for d in dirs:
        refs = Refs(d)
        entry = {"sets": {}, "scenes": {}, "worlds": {}}
        wrefs = {}
        for p in jamfs.by_ext("WDB"):
            if p.startswith(d + "/") and p in loaded:
                w = loaded[p]
                stem = Path(p).stem.lower()
                wrefs[stem] = wdb_refs(w, refs)
                doc = {"file": p, "world": w, "refs": wrefs[stem]}
                if not jamfs.read(p):
                    doc["note"] = "empty file: a world with nothing in it"
                out[f"{p}.json"] = doc
                entry["worlds"][Path(p).name] = {k: len(v) for k, v in w.items() if v}
        for p in jamfs.by_ext("CEB"):
            if p.startswith(d + "/") and p in loaded:
                s = loaded[p]
                out[f"{p}.json"] = {"file": p, "scene": s, "refs": ceb_refs(s, refs)}
                entry["scenes"][Path(p).name] = {k: len(v) for k, v in s.items() if v and k != "effects"}
        for p in jamfs.by_ext("CDB"):
            if p.startswith(d + "/") and p in loaded:
                cdb = loaded[p]
                worlds = []
                for wn in cdb.get("worlds", []):
                    wp = _file(d, wn, "WDB")
                    if wp is None:
                        r.problems.append(f"{p}: world {wn!r}: no {wn.upper()}.WDB")
                    worlds.append((wn, loaded.get(wp)))
                    wrefs.setdefault(wn, wrefs.get(wn.lower(), {}))
                    if wn != wn.lower():
                        wrefs[wn] = wrefs.get(wn.lower(), {})
                probs = []
                resolve_cdb(cdb, worlds, wrefs, probs)
                r.problems += [f"{p}: {x}" for x in probs]
                scene = _file(d, Path(p).stem, "CEB")
                out[f"{p}.json"] = {"file": p, "scene": scene, "movie_set": cdb}
                out[f"{d}/{Path(p).stem}.timeline.txt"] = timeline(p, cdb, loaded.get(scene), scene, worlds)
                entry["sets"][Path(p).name] = {
                    "worlds": cdb.get("worlds", []), "scene": scene,
                    "movies": [{"name": m["name"], "rate": m.get("rate"), "frames": m["frames"],
                                **{k: len(m.get(k, [])) for k in ("cameras", "models", "placements", "ambients",
                                                                   "lights")}}
                               for m in cdb.get("movies", [])]}
        entry["missing"] = sorted(set(refs.missing))
        used = set(loaded) | set(_walk(out[f"{x}.json"] for x in loaded if x.startswith(d + "/")))
        entry["unreferenced"] = sorted(p for p in jamfs.files() if p.rpartition("/")[0] == d and p not in used
                                       and jamfs.ext(p) != "BMP")
        r.problems += [f"{d}: {x}" for x in entry["missing"]]
        index[d] = entry
    out["index.json"] = index
    return out


def extract(out: Path) -> Result:
    r = Result()
    files = _convert(r)
    for rel, doc in files.items():
        if isinstance(doc, str):
            (out / rel).parent.mkdir(parents=True, exist_ok=True)
            (out / rel).write_text(doc)
        else:
            _write(out / rel, doc)
    n = sum(rel.endswith((".CDB.json", ".CEB.json", ".WDB.json")) for rel in files)
    r.summary = f"{n} files ({len(files['index.json'])} cinemas)"
    return r


def _walk(docs):
    """Every archive path named in the JSON documents written for a directory."""
    def strings(o):
        if isinstance(o, dict):
            for v in o.values():
                yield from strings(v)
        elif isinstance(o, list):
            for v in o:
                yield from strings(v)
        elif isinstance(o, str) and o.startswith("GAMEDATA/"):
            yield o
    for doc in docs:
        yield from strings(doc)


def _write(path, doc):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(doc, indent=1) + "\n")


# the formats rebuild writes, and the document field holding the reader's JSON
WRITERS = {"CDB": (_cinema.write_cdb, "movie_set"), "CEB": (_cinema.write_ceb, "scene"),
           "WDB": (_cinema.write_wdb, "world")}


def rebuild(src: Path, every: bool) -> tuple:
    """CDB, CEB and WDB files from `src/<archive path>.json`: those whose JSON differs from the
    archive file's conversion (every=True: all). Only the reader's part counts (`movie_set`,
    `scene`, `world`); `file`, the scene path, `refs` and the resolved world objects are derived."""
    r = Result()
    fresh = _convert(Result())
    files = {}
    paths = [p for ext in WRITERS for p in jamfs.by_ext(ext)]
    for path in paths:
        f = src / f"{path}.json"
        if not f.exists() or (not every and same_json(f, fresh.get(f"{path}.json"))):
            continue
        fn, field = WRITERS[jamfs.ext(path)]
        try:
            files[path] = fn(json.loads(f.read_text())[field])
        except (_cinema.CinemaError, FormatError, KeyError, TypeError, ValueError, AttributeError) as e:
            r.problems.append(f"{path}: {type(e).__name__}: {e}")
    r.summary = f"{len(paths)} CDB/CEB/WDB files"
    return r, files
