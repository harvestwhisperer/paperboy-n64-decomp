"""Levels and their databases as JSON, a level index and per-level overviews.

Every `.LDB` (Ldb_Read; tools/assets/_ldb.py), `.OCB` (Ocb_Read), `.SCB` (Scb_Read), `.UDB`
(Udb_Read) and `.PGB` (Pgb_Read) file becomes `levels/<archive path>.json`, shaped the way its
loader builds its objects (tools/assets/_formats.py cites each reader). Then:

- `levels/index.tsv` (and `index.json`): the level list of the UDBs (LevelTable::load) tied to
  each level's `LEVELS\\<name>.LDB/.OCB/.SCB`, its `TRACKS\\<track>\\` directory, the UI HUD
  database (UiLevelDb::loadHudDb, gLevelHudTypes), its headline list (HEADLINE.HDB) and counts;
  then the headline scenes (`LEVELS\\Z*`, PaperState::enter) and the UI databases.
- `levels/overview/<NAME>.txt`: per level its files, its objects by description (model, script
  and sound-bank names, whether the files exist), its houses and the scripts it names.
- `levels/ui/<NAME>.txt`: per UI database its elements (UI name, class, links, captions) and
  its command table.

OBB scripts and models are only named here (their kinds convert them). Formats:
research/assets/levels.md.

Rebuild (`tools/assets/rebuild.py levels`): an edited JSON is written back by the writer next to
its reader (`_ldb.write`, `_formats.write_ocb/scb/udb/pgb`). A record's `order` (its keywords
in file order, by keyword name, repeats included) says what is written and in which order;
each keyword takes its operand from its field. Derived fields (OCB `models` slots no keyword
names, `className`, `flags`; LDB `use.flags`, `props.kind/type`, `count`; UDB `index`,
`kindName`) are ignored. All 260 files round-trip.
"""
from __future__ import annotations

import json
from collections import Counter, defaultdict
from functools import lru_cache
from pathlib import Path

import _formats
import _ldb
import jamfs
from _gamedata import same_json
from extract import Result

KIND = "levels"
ORDER = 40
DOC = "levels/<path>.json for LDB/OCB/SCB/UDB/PGB, index.tsv, overview/<level>.txt, ui/<screen db>.txt"

DIFFICULTIES = ("EASY", "MEDIUM", "HARD")  # GameSession::create, GameSettings (gGameSettings->difficulty)
# gLevelHudTypes (level_table .data), the UI database UiLevelDb::loadHudDb loads per level index;
# type 8 (the tutorial) has no case there, so TUTOR.LDB is never read
LEVEL_HUD_TYPES = (8, 9, 4, 9, 4, 9, 5, 9, 8, 9, 2, 0, 9, 8, 9, 7, 9, 10, 0, 9, 4, 9, 6, 9, 3, 9, 1,
                 0, 0, 0, 0, 0)
HUD_LDB = {1: "ALIEN", 2: "BRAIN", 3: "DYNAMITE", 4: "FLAG", 5: "FIRE", 6: "ZOMBIE", 7: "FROG",
              9: "MBOX", 10: "ANIMAL"}
# gLevelPrerequisites (level_table .data): the level that must be finished first, -1 none
LEVEL_PREREQ = (-1,) * 12 + (11,) * 6 + (-1,) + (18,) * 8 + (-1,)
# the UI databases and who loads them (directory UI)
UI_LOADERS = {
    "UI.LDB": "FrontEndState::enter",
    "MT.LDB": "LevelState::enter",
    "PREGAME.LDB": "PregameState::enter",
    "PAPER.LDB": "PaperState::enter",
    "CINEMA.LDB": "CinemaState::enter",
    "MEMCARD.LDB": "MemcardState::enter",
}
UI_OCB_LOADERS = {  # GameSession::create, by game state
    "IGUIDEFS.OCB": "GameSession::create (state 5)", "LEVELMAP.OCB": "GameSession::create (state 4)",
    "PAPER.OCB": "GameSession::create (state 3)", "CINEMA.OCB": "GameSession::create (state 6)",
    "MEMCARD.OCB": "GameSession::create (state 7)", "UIDEFS.OCB": "GameSession::create (other states)",
}

EXTS = ("LDB", "OCB", "SCB", "UDB", "PGB")
READERS = {"LDB": _ldb.read, "SCB": _formats.read_scb, "UDB": _formats.read_udb,
           "PGB": _formats.read_pgb}
WRITERS = {"LDB": _ldb.write, "OCB": _formats.write_ocb, "SCB": _formats.write_scb,
           "UDB": _formats.write_udb, "PGB": _formats.write_pgb}


def _read(path):
    """A file's JSON form. An OCB's flags include its loader's (0x200 for the UI's)."""
    ext = jamfs.ext(path)
    if ext == "OCB":
        return _formats.read_ocb(jamfs.read(path), 0x200 if "/UI/" in path else 0x4100)
    return READERS[ext](jamfs.read(path))


def _read_all(out, r):
    files = {}
    for ext in EXTS:
        for path in jamfs.by_ext(ext):
            try:
                d = _read(path)
            except Exception as e:  # noqa: BLE001 - every failure is reported
                r.problems.append(f"{path}: {type(e).__name__}: {e}")
                continue
            files[path] = d
            dest = out / f"{path}.json"
            dest.parent.mkdir(parents=True, exist_ok=True)
            dest.write_text(json.dumps(d, indent=1, ensure_ascii=False) + "\n")
    return files


def _model_files(name, track=None):
    """Archive files of a model's base name: TRACKOBJ\\<letter>\\ (makeObject), UI\\, the track."""
    if not name or name == "NULL":
        return []
    dirs = [f"GAMEDATA/TRACKOBJ/{name[0].upper()}", "GAMEDATA/UI", "GAMEDATA/FX"]
    if track:
        dirs.append(f"GAMEDATA/TRACKS/{track.upper()}")
    for d in dirs:
        found = _by_dir().get((d.upper(), name.upper()))
        if found:
            return found
    return []


@lru_cache(maxsize=None)
def _by_dir():
    """(directory, base name) -> the archive files."""
    out = defaultdict(list)
    for p in jamfs.files():
        d, _, fn = p.rpartition("/")
        out[(d.upper(), fn.rpartition(".")[0].upper())].append(p)
    return out


def _obb(name):
    return jamfs.find(f"OBF/{name}.OBB") if name else None


def _scripts(ldb, ocb):
    """OBB names the level uses: the descriptions' scripts and the objects' overrides."""
    descs = {d["name"].upper(): d for d in (ocb or {}).get("descriptions", [])}
    used = Counter()
    for o in (ldb or {}).get("objects", []):
        s = o.get("script") or descs.get(o.get("desc", "").upper(), {}).get("script")
        if s:
            used[s.upper()] += 1
    return used


def _overview(name, rows, files, ldb_path, ocb_path, scb_path, track, extra):
    ldb, ocb, scb = files.get(ldb_path), files.get(ocb_path), files.get(scb_path)
    lines = [f"# {name}", ""]
    for row in rows:
        lines.append(f"{row['difficulty']:7} level {row['index']:2}: {row['title']!r} kind "
                     f"{row['kindName']}, track {row['track']}")
    lines += ["", "Files:"]
    for p in (ldb_path, ocb_path, scb_path):
        lines.append(f"  {p}: {'yes' if p in files else 'missing'}")
    if track:
        tfiles = [p for p in jamfs.files() if p.upper().startswith(f"GAMEDATA/TRACKS/{track.upper()}/")]
        lines.append(f"  GAMEDATA/TRACKS/{track.upper()}/: {len(tfiles)} files")
    for k, v in extra:
        lines.append(f"  {k}: {v}")
    if ldb:
        lines += ["", f"Header: {ldb.get('levelName')!r} {ldb.get('description')!r} {ldb.get('date')!r} "
                      f"(source {ldb.get('sourceFile')!r})"]
    descs = {d["name"].upper(): d for d in (ocb or {}).get("descriptions", [])}
    objs = (ldb or {}).get("objects", [])
    by_desc = Counter(o.get("desc", "?").upper() for o in objs)
    lines += ["", f"Objects: {len(objs)} records of {len(by_desc)} descriptions"]
    for dname, n in sorted(by_desc.items()):
        d = descs.get(dname)
        if d is None:
            lines.append(f"  {n:4} x {dname}: (no description in the OCB)")
            continue
        models = sorted({m for v in d["models"] for m in v if m})
        missing = [m for m in models if not _model_files(m, track)]
        script = d.get("script")
        bits = [f"class {d.get('className', d.get('class', '-'))}", f"models {', '.join(models)}"]
        if missing:
            bits.append(f"no files for {', '.join(missing)}")
        if script:
            bits.append(f"script {script}{'' if _obb(script) else ' (no OBB)'}")
        if d.get("soundBank"):
            bits.append(f"sounds {d['soundBank']}")
        lines.append(f"  {n:4} x {dname}: " + "; ".join(bits))
    unused = sorted(set(descs) - set(by_desc))
    if unused:
        lines.append(f"  descriptions not placed: {', '.join(unused)}")
    overrides = Counter(o["script"] for o in objs if o.get("script"))
    if overrides:
        lines.append("  script overrides: " + ", ".join(f"{s} x{n}" for s, n in sorted(overrides.items())))
    scripts = _scripts(ldb, ocb)
    lines += ["", "Scripts (OBF\\<name>.OBB): " + (", ".join(
        f"{s}{'' if _obb(s) else ' (missing)'} x{n}" for s, n in sorted(scripts.items())) or "none")]
    if scb:
        lines += ["", f"Houses: {len(scb['houses'])}"]
        for h in scb["houses"]:
            keys = " ".join(f"{k}#{v}" for k, v in h["keys"])
            lines.append(f"  {h['name']!r}: {keys}")
    return "\n".join(lines) + "\n"


def _ui_overview(path, ldb, ocb_descs):
    """A UI database as its screens' elements: name, class, links, text; then its commands."""
    lines = [f"# {path}", ""]
    for o in ldb.get("objects", []):
        props = o.get("props", {})
        d = ocb_descs.get(o.get("desc", "").upper(), {})
        links = " ".join(f"{k}={v}" for k, v in props.get("links", {}).items() if k != "uiName" and v != "NULL")
        name = props.get("links", {}).get("uiName", "")
        bits = [f"{name or '-':6}", f"{o.get('desc', '?'):9}", f"{d.get('className', '?'):13}"]
        if props.get("kind") and props["kind"] != "links":
            bits.append(props["kind"])
        for key in ("caption", "label"):
            if props.get(key):
                bits.append(repr(props[key]))
        if props.get("text"):
            bits.append(f"label {props['text']!r}")
        if props.get("options"):
            bits.append("options " + " | ".join(props["options"]))
        if props.get("level"):
            bits.append(f"level {props['level']}")
        if props.get("lines"):
            bits.append(f"{len(props['lines'])} lines")
        if props.get("hidden"):
            bits.append("hidden")
        if links:
            bits.append(links)
        lines.append("  " + "  ".join(bits))
    if ldb.get("commands"):
        lines += ["", "Commands (element, event -> handler key):"]
        for c in ldb["commands"]:
            lines.append(f"  {c['name']:6} {c['event']:8} -> {c['command']}")
    return "\n".join(lines) + "\n"


def extract(out: Path) -> Result:
    r = Result()
    files = _read_all(out, r)
    udbs = {d: files.get(f"GAMEDATA/LEVELS/{d}.UDB") for d in DIFFICULTIES}
    hdb = None
    try:
        hdb = _formats.read_hdb(jamfs.read("GAMEDATA/UI/HEADLINE.HDB"))
    except Exception as e:  # noqa: BLE001
        r.problems.append(f"GAMEDATA/UI/HEADLINE.HDB: {e}")
    hlists = {lst["name"].upper(): lst for lst in (hdb or {}).get("lists", [])}

    # the level list: one row per (level name), with the difficulties that use it
    levels = defaultdict(list)
    for diff, udb in udbs.items():
        if udb is None:
            r.problems.append(f"GAMEDATA/LEVELS/{diff}.UDB: not converted")
            continue
        for lv in udb["levels"]:
            row = {"difficulty": diff, "index": lv["index"], "title": lv.get("title", ""),
                   "name": lv.get("name", ""), "track": lv.get("track", ""),
                   "kind": lv.get("kind"), "kindName": lv.get("kindName", "")}
            levels[row["name"].upper()].append(row)

    index = []
    referenced = set()
    ov = out / "overview"
    ov.mkdir(parents=True, exist_ok=True)
    for name, rows in sorted(levels.items(), key=lambda kv: kv[1][0]["index"]):
        first = rows[0]
        base = f"GAMEDATA/LEVELS/{name}"
        ldb_p, ocb_p, scb_p = f"{base}.LDB", f"{base}.OCB", f"{base}.SCB"
        referenced |= {ldb_p, ocb_p, scb_p}
        track = first["track"]
        hz = LEVEL_HUD_TYPES[first["index"]] if first["index"] < len(LEVEL_HUD_TYPES) else 0
        hz_ldb = f"GAMEDATA/UI/{HUD_LDB[hz]}.LDB" if hz in HUD_LDB else ""
        if hz_ldb:
            referenced.add(hz_ldb)
        hl = hlists.get(name)
        ldb, ocb, scb = files.get(ldb_p), files.get(ocb_p), files.get(scb_p)
        tfiles = [p for p in jamfs.files() if p.upper().startswith(f"GAMEDATA/TRACKS/{track.upper()}/")]
        entry = {
            "index": first["index"], "name": name, "title": first["title"], "track": track.upper(),
            "kind": first["kindName"], "difficulties": [r_["difficulty"] for r_ in rows],
            "ldb": ldb_p if ldb_p in files else "", "ocb": ocb_p if ocb_p in files else "",
            "scb": scb_p if scb_p in files else "",
            "trackDir": f"GAMEDATA/TRACKS/{track.upper()}" if tfiles else "", "trackFiles": len(tfiles),
            "hudType": hz, "hudLdb": hz_ldb,
            "prerequisite": LEVEL_PREREQ[first["index"]] if first["index"] < len(LEVEL_PREREQ) else -1,
            "objects": len((ldb or {}).get("objects", [])),
            "descriptions": len((ocb or {}).get("descriptions", [])),
            "houses": len((scb or {}).get("houses", [])),
            "scripts": sorted(_scripts(ldb, ocb)),
            "headlines": len(hl["entries"]) if hl else 0,
        }
        if any(r_["title"] != first["title"] or r_["index"] != first["index"] for r_ in rows):
            entry["differs"] = [{k: r_[k] for k in ("difficulty", "index", "title")} for r_ in rows]
        index.append(entry)
        (ov / f"{name}.txt").write_text(_overview(
            name, rows, files, ldb_p, ocb_p, scb_p, track,
            [("HUD database", hz_ldb or f"none (type {hz})"),
             ("headline list", f"{len(hl['entries'])} entries" if hl else "none")]))

    # headline scenes: LEVELS\<page>.LDB/.OCB (PaperState::enter, GameSession::create state 3)
    pages = Counter()
    for f in ("HEADLINE", "GENERAL"):
        try:
            for h in _formats.read_hlb(jamfs.read(f"GAMEDATA/UI/{f}.HLB"))["headlines"]:
                pages[h["page"].upper()] += 1
        except Exception as e:  # noqa: BLE001
            r.problems.append(f"GAMEDATA/UI/{f}.HLB: {e}")
    scenes = []
    for page, n in sorted(pages.items()):
        base = f"GAMEDATA/LEVELS/{page}"
        referenced |= {f"{base}.LDB", f"{base}.OCB"}
        ldb, ocb = files.get(f"{base}.LDB"), files.get(f"{base}.OCB")
        scenes.append({"name": page, "headlines": n, "ldb": f"{base}.LDB" if ldb else "",
                       "ocb": f"{base}.OCB" if ocb else "",
                       "objects": len((ldb or {}).get("objects", [])),
                       "descriptions": len((ocb or {}).get("descriptions", [])),
                       "scripts": sorted(_scripts(ldb, ocb))})
        (ov / f"{page}.txt").write_text(_overview(
            page, [], files, f"{base}.LDB", f"{base}.OCB", f"{base}.SCB", None,
            [("headlines showing it", n), ("loaded by", "PaperState::enter (WorldLevelDb)")]))

    # other databases: UI screens, EMPTY, the level lists and ground table
    others = []
    for p in sorted(files):
        if p in referenced:
            continue
        fn = p.rpartition("/")[2]
        who = UI_LOADERS.get(fn) or UI_OCB_LOADERS.get(fn)
        if fn in ("EASY.UDB", "MEDIUM.UDB", "HARD.UDB"):
            who = "GameSession::create, GameSettings (Udb_Read)"
        elif fn == "GROUND.PGB":
            who = "GameSession::create (GroundTable::load)"
        elif fn == "EMPTY.OCB":
            who = "GameSession::create (no level name)"
        elif p.startswith("GAMEDATA/LEVELS/EMPTY."):
            who = "LevelTable::load / Route::load (\"Empty\" when no level data)"
        elif fn == "TUTOR.LDB":
            who = "none (HUD type 8 has no case in UiLevelDb::loadHudDb)"
        elif fn == "EMPTY_TS.OCB":
            who = "none found"
        elif who is None and p.startswith("GAMEDATA/UI/") and fn.endswith(".LDB"):
            who = "UiLevelDb::loadHudDb"
        others.append({"path": p, "loader": who or "none found"})

    # the UI databases: their elements (descriptions from every UI\\*.OCB and the root's)
    ui_descs = {}
    for p, d in files.items():
        if p.endswith(".OCB") and (p.startswith("GAMEDATA/UI/") or p.count("/") == 1):
            for desc in d["descriptions"]:
                ui_descs.setdefault(desc["name"].upper(), desc)
    uo = out / "ui"
    uo.mkdir(parents=True, exist_ok=True)
    for p, d in files.items():
        if p.startswith("GAMEDATA/UI/") and p.endswith(".LDB"):
            (uo / f"{p.rpartition('/')[2][:-4]}.txt").write_text(_ui_overview(p, d, ui_descs))

    (out / "index.json").write_text(json.dumps(
        {"levels": index, "headlineScenes": scenes, "other": others}, indent=1, ensure_ascii=False) + "\n")
    cols = ("index", "name", "title", "kind", "difficulties", "track", "trackFiles", "ldb", "ocb",
            "scb", "objects", "descriptions", "houses", "hudLdb", "prerequisite", "headlines",
            "scripts")
    tsv = ["\t".join(cols)]
    for e in index:
        tsv.append("\t".join(",".join(v) if isinstance(v, list) else str(v)
                             for v in (e[c] for c in cols)))
    tsv += ["", "# headline scenes (LEVELS\\<page>, PaperState::enter)",
            "\t".join(("name", "headlines", "ldb", "ocb", "objects", "descriptions", "scripts"))]
    for s in scenes:
        tsv.append("\t".join(str(",".join(v) if isinstance(v, list) else v) for v in
                             (s["name"], s["headlines"], s["ldb"], s["ocb"], s["objects"],
                              s["descriptions"], s["scripts"])))
    tsv += ["", "# other databases", "path\tloader"]
    tsv += [f"{o['path']}\t{o['loader']}" for o in others]
    (out / "index.tsv").write_text("\n".join(tsv) + "\n")
    for s in scenes:
        if not s["ldb"] or not s["ocb"]:
            r.problems.append(f"headline scene {s['name']}: LDB or OCB missing")
    r.summary = (f"{len(files)} files as JSON, {len(index)} levels, {len(scenes)} headline scenes, "
                 f"{len(index) + len(scenes)} overviews")
    return r


def rebuild(src: Path, every: bool) -> tuple:
    """LDB/OCB/SCB/UDB/PGB files from `src/GAMEDATA/.../<file>.json`: those whose JSON differs
    from a fresh conversion of the archive's file (every=True: all). Each record's `order`
    gives its keywords, its fields their values; derived fields are ignored (docs/assets.md)."""
    r = Result()
    files = {}
    n = 0
    for ext in EXTS:
        for path in jamfs.by_ext(ext):
            n += 1
            f = src / f"{path}.json"
            if not f.exists():
                continue
            try:
                if not every and same_json(f, _read(path)):
                    continue
                files[path] = WRITERS[ext](json.loads(f.read_text()))
            except Exception as e:  # noqa: BLE001 - every failure is reported
                r.problems.append(f"{path}: {type(e).__name__}: {e}")
    r.summary = f"{n} level files"
    return r, files
