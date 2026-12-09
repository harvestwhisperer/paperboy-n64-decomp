"""Sound effects: the libmus effect banks (`.BFX`) with their names, and the game's sound tables
(`.SMB`, `.SPB`, `.SRB`) resolved down to effects.

The layers (src/main; research/assets/audio.md):
- An effect bank `<set>.BFX` (libmus `fx_header_t`, _libmus.py) is loaded with its `.PTR`/`.WBK`
  by `MusSoundBank::load`. The game's sound sets (`SfxSet::load`, sfx_set.cpp) load the bank from
  `GAMEDATA\\AUDIO\\AUDION64` and its effect names from `GAMEDATA\\AUDIO\\<set>.SMB`
  (`SfxSet_ReadSmb`, smb_reader.cpp: per effect a name and 0x29 one-shot / 0x2A loop).
  `SoundFrontEnd::start` (sound_front_end.cpp) loads "General", then the level's two sets
  (`gLevelSoundSetsA/B[level]`, read here from the ROM) or "ui" outside a level. The cinema loads
  the banks its `.CEB` names from `MOVIES/<movie>/` (`CinemaScene::loadSoundBanks`); their
  effect names are in the movie's `.MBK` list (not read by the game).
- `GAME.SPB` (`SfxRegistry_ReadSpb`, spb_reader.cpp; `SoundFrontEnd::start` -> loadSounds("game"))
  names sounds: each a list of variants, a variant an effect name of a loaded set with a volume
  (%) and a flag (0x2A: placed at the player). Only variants whose effect is in a loaded set are
  kept (`SfxSetTable::findEffect`).
- `<object>.SRB` (`SfxBank_ReadSrb`, srb_reader.cpp; `SfxBankList::get`, the object's
  `SfxHandle::open`) maps a game object's sound ids (keyword 0x29 + id; the game plays id + 0xA1,
  the OBB S_* sounds) to SPB sound names (`SfxRegistry::findInSet`).

Writes `sfx/<dir>/<BANK>.json` per effect bank (every effect: name, loop flag, priority, wave and
sample, envelope, pan, volume, note, length, its command stream), `sets.json` (the sound sets
and the sets each level loads), `GAME.SPB.json` (the named sounds, each variant resolved to the
sets holding its effect), `srb/<NAME>.json` per object bank and `srb.tsv` (every entry: id,
S_* name, sound, resolved effects), and `index.tsv` (one row per effect).
"""
from __future__ import annotations

import csv
import functools
import json
import re
import struct
from pathlib import Path

import _libmus as L
import gol_bin
import jamfs
from extract import Result

KIND = "sfx"
ORDER = 32
DOC = ("sfx/<dir>/<BANK>.json (effect banks), sets.json, GAME.SPB.json, srb/<NAME>.json + srb.tsv "
       "(sound tables resolved); index.tsv")

SET_DIR = "GAMEDATA/AUDIO/AUDION64"   # SfxSet::load: the bank
NAME_DIR = "GAMEDATA/AUDIO"           # SfxSet::load: the .SMB names; SPB/SRB readers
FRONT_END_SETS = ("General", "ui")    # SoundFrontEnd::start outside a level
LEVEL_SETS = ("gLevelSoundSetsA", "gLevelSoundSetsB")   # char[28][8], SoundFrontEnd::start
LEVELS = 28
SOUND_ID_BASE = 0xA1                  # GameObject::playSound(id) -> bank entry id - 0xA1
SRB_BASE = 0x29                       # SfxBank_ReadSrb: entry id = token - 0x29


def dumps(obj, indent: int = 0, width: int = 100) -> str:
    """JSON with every list or object that fits in `width` characters on one line."""
    flat = json.dumps(obj)
    if len(flat) + indent <= width or not isinstance(obj, (list, dict)) or not obj:
        return flat
    pad = " " * (indent + 1)
    if isinstance(obj, list):
        items = [pad + dumps(v, indent + 1, width) for v in obj]
        return "[\n" + ",\n".join(items) + "\n" + " " * indent + "]"
    items = [f"{pad}{json.dumps(k)}: {dumps(v, indent + 1, width)}"
             for k, v in obj.items()]
    return "{\n" + ",\n".join(items) + "\n" + " " * indent + "}"


# --- the level -> sound set tables (main .data, read from the us ROM) ---------------------------

def _main_segment() -> tuple[int, int]:
    """(ROM start, vram) of the `main` segment, from the us splat config."""
    text = (jamfs.ROOT / "config" / "us" / "splat.us.yaml").read_text()
    m = re.search(r"- name: main\s*\n\s*type: code\s*\n\s*start: (0x[0-9A-Fa-f]+)\s*\n\s*vram: (0x[0-9A-Fa-f]+)", text)
    if not m:
        raise ValueError("config/us/splat.us.yaml: no main segment")
    return int(m.group(1), 16), int(m.group(2), 16)


@functools.cache
def level_sets() -> list[list[str]]:
    """Per level index (GameSubContext::unkE4) the sets SoundFrontEnd::start loads:
    General, gLevelSoundSetsA[level], gLevelSoundSetsB[level] (empty names skipped)."""
    rom = (jamfs.ROOT / "baserom.z64").read_bytes()
    start, vram = _main_segment()
    addrs = {}
    for line in (jamfs.ROOT / "atlas" / "symbols.csv").read_text().splitlines():
        f = line.split(",")
        if f[0] in LEVEL_SETS:
            addrs[f[0]] = int(f[3], 16)
    tables = []
    for sym in LEVEL_SETS:
        o = addrs[sym] - vram + start
        tables.append([rom[o + 8 * k:o + 8 * k + 8].split(b"\0")[0].decode("ascii") for k in range(LEVELS)])
    return [["General"] + [t[k] for t in tables if t[k]] for k in range(LEVELS)]


def set_paths(name: str) -> tuple[str | None, str | None]:
    """A set's bank and name list, found the way the game opens them (case-insensitive)."""
    return jamfs.find(f"{name}.BFX", SET_DIR), jamfs.find(f"{name}.SMB", NAME_DIR)


# --- effect banks --------------------------------------------------------------------------------

def _effect_fields(cmds: list[str]) -> dict:
    """The fields of the effects' one shape: Fwave, Fdefa, Fpan, Fvolume, a note, Fstop."""
    out: dict = {}
    for c in cmds:
        w = c.split()
        if w[0] == "Fwave":
            out["wave"] = int(w[1])
        elif w[0] == "Fdefa":
            out["envelope"] = dict(zip(("speed", "initial", "attack", "peak", "decay", "sustain", "release"),
                                       map(int, w[1:])))
        elif w[0] == "Fpan":
            out["pan"] = int(w[1])
        elif w[0] == "Fvolume":
            out["volume"] = int(w[1])
        elif w[0] == "note":
            out["note"] = int(w[1])
            out["ticks"] = int(w[-1])
    return out


def bank_json(bfx: str, r: Result) -> tuple[dict, list[list]]:
    d = jamfs.read(bfx)
    fx, effs = L.effects(bfx)
    bk = L.bank_of(bfx)
    names, src = L.effect_names(bfx)
    flags = {}
    if src.endswith(".SMB"):
        flags = {i: f for i, (_, f) in enumerate(L.smb_names(src))}
    if names and len(names) != fx.components:
        r.problems.append(f"{bfx}: {src}: {len(names)} names for {fx.components} effects")
    if fx.components != fx.effects:
        r.problems.append(f"{bfx}: {fx.components} components, {fx.effects} effects")
    effects, rows = [], []
    for e in effs:
        if e.error:
            r.problems.append(f"{bfx} effect {e.index}: {e.error}")
        cmds = L.disasm(d, e.offset)
        f = _effect_fields(cmds)
        tr = e.track
        smp = fx.waves[f["wave"]] if "wave" in f and f["wave"] < len(fx.waves) else None
        ent = {"index": e.index, "name": names[e.index] if e.index < len(names) else None}
        if flags:
            ent["loop"] = bool(flags.get(e.index))
        ent.update({"priority": e.priority, "offset": e.offset, "bytes": e.size, **f, "sample": smp,
                    "seconds": round(L.seconds(tr.tempos, tr.end), 3) if tr else None,
                    "samples_played": sorted(tr.samples) if tr else None, "commands": cmds})
        effects.append(ent)
        rows.append([bfx[len("GAMEDATA/"):], e.index, ent["name"] or "", src.rsplit("/", 1)[-1] if names else "",
                     "" if not flags else int(bool(flags.get(e.index))), e.priority, smp if smp is not None else "",
                     f.get("note", ""), f.get("ticks", ""), ent["seconds"] if tr else "", e.error])
    js = {"file": bfx, "pointer_bank": bk.ptr_path, "wave_bank": bk.wbk_path,
          "loaded_by": "SfxSet::load (sound set)" if bfx.startswith(SET_DIR + "/") else "CinemaScene::loadSoundBanks",
          "names_from": src or None, "number_of_components": fx.components, "number_of_effects": fx.effects,
          "wave_table": fx.waves, "effects": effects}
    return js, rows


# --- GAME.SPB ------------------------------------------------------------------------------------

def read_spb(data: bytes) -> list[dict]:
    """The sounds of an SPB as SfxRegistry_ReadSpb reads them, in file order: name (the previous
    one's when empty), and its variants (effect, at_player, ignored value, volume)."""
    r = gol_bin.Reader(data)
    names = gol_bin.load_keys("SPB")

    def want(kind, val=None):
        t = r.next()
        if t[0] != kind or (val is not None and t[1] != val):
            raise ValueError(f"expected {kind} {val}, got {t}")
        return t[1]

    r.next()
    want("[")
    groups = want("int")
    want("]")
    want("{")
    out, group = [], ""
    for _ in range(groups):
        r.next()
        name = want("str").split(".")[0][:8]
        if name:
            group = name
        want("[")
        n = want("int")
        want("]")
        want("{")
        variants = []
        for _ in range(n):
            want("{")
            v = {"effect": None, "at_player": False, "ignored": None, "volume": 100}
            while True:
                kind, val = r.next()
                if kind is None:
                    raise ValueError("ends inside a variant")
                if kind != "key":
                    continue
                if val == 0x29:
                    v["effect"] = want("str").split(".")[0][:8]
                elif val == 0x2A:
                    v["at_player"] = True
                elif val == 0x2B:
                    t = r.next()
                    v["ignored"] = names.get(t[1], t[1]) if t[0] == "key" else t[1]
                elif val == 0x2F:
                    v["volume"] = want("int")
                    break
            want("}")
            variants.append(v)
        want("}")
        out.append({"name": group, "written": name, "variants": variants})
    want("}")
    return out


def effect_index() -> dict[str, list[str]]:
    """Effect name (upper case) -> `set:index` of every sound set holding it (SfxSet::findEffect
    compares case-insensitively)."""
    out: dict[str, list[str]] = {}
    for smb in jamfs.by_ext("SMB"):
        stem = smb.rsplit("/", 1)[1][:-4]
        for i, (n, _) in enumerate(L.smb_names(smb)):
            out.setdefault(n.upper(), []).append(f"{stem}:{i}")
    return out


# --- SRB -----------------------------------------------------------------------------------------

def read_srb(data: bytes) -> list[tuple[int, str, int]]:
    """(entry index, sound name, id) as SfxBank_ReadSrb stores them: the file's entries fill the
    bank from the last index down (`i = count; while (--i != 0xFFFF)`)."""
    r = gol_bin.Reader(data)
    r.next()
    toks = [r.next() for _ in range(4)]
    if toks[0] != ("[", None) or toks[1][0] != "int" or toks[2] != ("]", None) or toks[3] != ("{", None):
        raise ValueError("not `key [ n ] {`")
    count = toks[1][1]
    out = []
    for k in range(count):
        kind, tok = r.next()
        skind, name = r.next()
        if kind != "key" or skind != "str":
            raise ValueError(f"entry {k}: {kind} {skind}")
        out.append((count - 1 - k, name.split(".")[0][:8], tok - SRB_BASE))
    if r.next() != ("}", None):
        raise ValueError("no closing brace")
    return out


def extract(out: Path) -> Result:
    r = Result()
    out.mkdir(parents=True, exist_ok=True)
    rows = []
    # effect banks
    for bfx in jamfs.by_ext("BFX"):
        try:
            js, brows = bank_json(bfx, r)
        except (L.SongError, ValueError, struct.error, IndexError, FileNotFoundError) as ex:
            r.problems.append(f"{bfx}: {ex}")
            continue
        dest = out / f"{bfx[len('GAMEDATA/'):-4]}.json"
        dest.parent.mkdir(parents=True, exist_ok=True)
        dest.write_text(dumps(js) + "\n")
        rows += brows
    # sound sets
    sets = {}
    for smb in jamfs.by_ext("SMB"):
        stem = smb.rsplit("/", 1)[1][:-4]
        bfx, _ = set_paths(stem)
        try:
            ents = L.smb_names(smb)
        except (L.SongError, ValueError) as ex:
            r.problems.append(f"{smb}: {ex}")
            continue
        if not bfx:
            r.problems.append(f"{smb}: no {stem}.BFX in {SET_DIR}")
        sets[stem] = {"smb": smb, "bfx": bfx, "effects": len(ents), "loops": [n for n, f in ents if f]}
    try:
        lv = level_sets()
    except (OSError, ValueError, KeyError) as ex:
        r.problems.append(f"level sound sets: {ex}")
        lv = []
    songs = L.song_names()
    for k, names in enumerate(lv):
        for n in names:
            if set_paths(n)[0] is None:
                r.problems.append(f"level {k}: set {n} has no bank")
    (out / "sets.json").write_text(dumps({
        "sets": sets, "front_end": list(FRONT_END_SETS),
        "levels": [{"level": k, "song": songs[k] if k < len(songs) else None, "sets": names}
                   for k, names in enumerate(lv)]}) + "\n")
    # named sounds
    where = effect_index()
    registry: dict[str, list[dict]] = {}
    for spb in jamfs.by_ext("SPB"):
        try:
            sounds = read_spb(jamfs.read(spb))
        except (ValueError, gol_bin.DecodeError) as ex:
            r.problems.append(f"{spb}: {ex}")
            continue
        missing = 0
        for s in sounds:
            for v in s["variants"]:
                v["in_sets"] = where.get((v["effect"] or "").upper(), [])
                missing += not v["in_sets"]
            registry.setdefault(s["name"].upper(), []).extend(s["variants"])
        (out / f"{spb.rsplit('/', 1)[1]}.json").write_text(dumps({
            "file": spb, "loaded_by": "SfxRegistry_ReadSpb (SoundFrontEnd::start: loadSounds(\"game\"))",
            "sounds": sounds, "variants_without_set": missing}) + "\n")
    # object sound banks
    srows = []
    sdir = out / "srb"
    sdir.mkdir(exist_ok=True)
    kw = gol_bin.load_keys("SRB")
    for srb in jamfs.by_ext("SRB"):
        stem = srb.rsplit("/", 1)[1][:-4]
        try:
            ents = read_srb(jamfs.read(srb))
        except (ValueError, gol_bin.DecodeError) as ex:
            r.problems.append(f"{srb}: {ex}")
            continue
        items = []
        for idx, name, sid in ents:
            variants = registry.get(name.upper())
            effs = [f"{v['effect']}@{'/'.join(v['in_sets']) or '-'}" for v in variants or []]
            items.append({"entry": idx, "id": sid, "game_id": f"{sid + SOUND_ID_BASE:#x}",
                          "keyword": kw.get(sid + SRB_BASE), "sound": name, "in_spb": variants is not None,
                          "variants": variants or []})
            srows.append([stem, idx, f"{sid + SOUND_ID_BASE:#x}", kw.get(sid + SRB_BASE, ""), name,
                          int(variants is not None), " ".join(effs)])
        (sdir / f"{stem}.json").write_text(dumps({"file": srb, "entries": items}) + "\n")
    with (out / "srb.tsv").open("w", newline="") as fh:
        w = csv.writer(fh, delimiter="\t", lineterminator="\n")
        w.writerow(["bank", "entry", "game_id", "keyword", "sound", "in_spb", "effects (name@set:index)"])
        w.writerows(srows)
    with (out / "index.tsv").open("w", newline="") as fh:
        w = csv.writer(fh, delimiter="\t", lineterminator="\n")
        w.writerow(["bank", "effect", "name", "name_from", "loop", "priority", "sample", "note", "ticks",
                    "seconds", "error"])
        w.writerows(rows)
    nospb = sum(1 for row in srows if not row[5])
    r.summary = (f"{len(jamfs.by_ext('BFX'))} effect banks ({len(rows)} effects), {len(sets)} sets, "
                 f"{len(registry)} named sounds, {len(jamfs.by_ext('SRB'))} object banks ({len(srows)} entries, "
                 f"{nospb} naming no SPB sound)")
    return r
