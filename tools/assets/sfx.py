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
sample, envelope, pan, volume, note, length), `sets.json` (the sound sets
and the sets each level loads), `smb/<NAME>.json` per sound set's name list, `GAME.SPB.json`
(the named sounds, each variant resolved to the sets holding its effect), `srb/<NAME>.json` per
object bank and `srb.tsv` (every entry: id, S_* name, sound, resolved effects), and `index.tsv`
(one row per effect).

Rebuild (`tools/assets/rebuild.py sfx`): the SMB, SPB and SRB files from `smb/`, `GAME.SPB.json`
and `srb/`, the effect banks from their JSON (the fields that count: docs/assets.md), all 289
byte-identical.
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
from _gamedata import FormatError, Parser, Writer, dumps, same_json
from extract import Result

KIND = "sfx"
ORDER = 32
DOC = ("sfx/<dir>/<BANK>.json (effect banks), sets.json, smb/<NAME>.json, GAME.SPB.json, srb/<NAME>.json + srb.tsv "
       "(sound tables resolved); index.tsv")

SET_DIR = "GAMEDATA/AUDIO/AUDION64"   # SfxSet::load: the bank
NAME_DIR = "GAMEDATA/AUDIO"           # SfxSet::load: the .SMB names; SPB/SRB readers
FRONT_END_SETS = ("General", "ui")    # SoundFrontEnd::start outside a level
LEVEL_SETS = ("gLevelSoundSetsA", "gLevelSoundSetsB")   # char[28][8], SoundFrontEnd::start
LEVELS = 28
SOUND_ID_BASE = 0xA1                  # GameObject::playSound(id) -> bank entry id - 0xA1
SRB_BASE = 0x29                       # SfxBank_ReadSrb: entry id = token - 0x29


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
    """Per level index (GameSubContext::levelIndex) the sets SoundFrontEnd::start loads:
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
            out["envelope"] = dict(zip(ENVELOPE, map(int, w[1:])))
        elif w[0] == "Fpan":
            out["pan"] = int(w[1])
        elif w[0] == "Fvolume":
            out["volume"] = int(w[1])
        elif w[0] == "note":
            out["note"] = int(w[1])
            out["ticks"] = int(w[-1])
    return out


EFFECT_SHAPE = ["Fwave", "Fdefa", "Fpan", "Fvolume", "note", "Fstop"]
ENVELOPE = ("speed", "initial", "attack", "peak", "decay", "sustain", "release")


def _number(n: int) -> bytes:
    """A command's 1-or-2-byte number (bit 7 of the first: two bytes)."""
    if not isinstance(n, int) or isinstance(n, bool) or not 0 <= n <= 0x7FFF:
        raise FormatError(f"number {n!r}: 0 to 32767")
    return bytes([n]) if n < 0x80 else bytes([0x80 | n >> 8, n & 0xFF])


def write_bfx(js: dict) -> bytes:
    """An effect bank (`fx_header_t`) from its JSON: the header, the effects' streams one after
    the other, the wave table. Each effect has the one shape the archive's all have: `wave` (index
    in `wave_table`), `envelope`, `pan`, `volume`, `note` for `ticks`, then the end."""
    effects, waves = js["effects"], js["wave_table"]
    streams = []
    for e in effects:
        if not 0 <= e["wave"] < len(waves):
            raise FormatError(f"effect {e['index']}: wave {e['wave']} of {len(waves)}")
        if not 0 <= e["note"] < L.REST:
            raise FormatError(f"effect {e['index']}: note {e['note']}: 0 to {L.REST - 1}")
        code = {n: c for c, n in L.COMMANDS.items()}
        streams.append(bytes([code["Fwave"]]) + _number(e["wave"])
                       + bytes([code["Fdefa"], *(e["envelope"][k] for k in ENVELOPE)])
                       + bytes([code["Fpan"], e["pan"], code["Fvolume"], e["volume"], e["note"]])
                       + _number(e["ticks"]) + bytes([code["Fstop"]]))
    pos = 0x18 + 8 * len(effects)
    table = b""
    for e, st in zip(effects, streams):
        table += struct.pack(">Ii", pos, e["priority"])
        pos += len(st)
    # the wave table is on 2 bytes; the tool's padding byte holds the effect count's low byte
    pad = bytes([len(effects) & 0xFF]) if pos & 1 else b""
    pos += len(pad)
    return (struct.pack(">6I", len(effects), len(effects), len(waves), 0, 0, pos) + table + b"".join(streams) + pad
            + struct.pack(f">{len(waves)}H", *waves))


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
        if [c.split()[0] for c in cmds] != EFFECT_SHAPE:
            r.problems.append(f"{bfx} effect {e.index}: commands {cmds}: not the shape write_bfx makes")
        f = _effect_fields(cmds)
        tr = e.track
        smp = fx.waves[f["wave"]] if "wave" in f and f["wave"] < len(fx.waves) else None
        ent = {"index": e.index, "name": names[e.index] if e.index < len(names) else None}
        if flags:
            ent["loop"] = bool(flags.get(e.index))
        ent.update({"priority": e.priority, "offset": e.offset, "bytes": e.size, **f, "sample": smp,
                    "seconds": round(L.seconds(tr.tempos, tr.end), 3) if tr else None,
                    "samples_played": sorted(tr.samples) if tr else None})
        effects.append(ent)
        rows.append([bfx[len("GAMEDATA/"):], e.index, ent["name"] or "", src.rsplit("/", 1)[-1] if names else "",
                     "" if not flags else int(bool(flags.get(e.index))), e.priority, smp if smp is not None else "",
                     f.get("note", ""), f.get("ticks", ""), ent["seconds"] if tr else "", e.error])
    js = {"file": bfx, "pointer_bank": bk.ptr_path, "wave_bank": bk.wbk_path,
          "loaded_by": "SfxSet::load (sound set)" if bfx.startswith(SET_DIR + "/") else "CinemaScene::loadSoundBanks",
          "names_from": src or None, "number_of_components": fx.components, "number_of_effects": fx.effects,
          "wave_table": fx.waves, "effects": effects}
    return js, rows


# --- the sound tables: readers and writers -------------------------------------------------------
# Each reader replays its game reader on a _gamedata.Parser; each writer emits the same plain
# tokens on a _gamedata.Writer (compiled as the original tool did). The tokens the game skips
# (the tables' leading keywords, the keyword before each name) hold one value in every file:
# the readers require it and the writers write it. Names are kept as written; the game cuts
# them at '.' to 8 characters (`Name8_Copy`), which `name8` does where they are looked up.

SMB_TABLE, SMB_EFFECT, SMB_ONE_SHOT, SMB_LOOP = 0x27, 0x28, 0x29, 0x2A
SPB_TABLE, SPB_SOUND, SPB_EFFECT, SPB_AT_PLAYER, SPB_IGNORED, SPB_VOLUME = 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2F
SRB_TABLE = 0x28
TABLE_ERRORS = (FormatError, struct.error, ValueError, KeyError, TypeError, AttributeError, gol_bin.DecodeError)


def name8(s: str) -> str:
    """A name as the game keeps it (Name8_Copy: cut at '.', at most 8 characters)."""
    return s.split(".")[0][:8]


def _end(p: Parser):
    if not p.at_end():
        raise FormatError(f"token {p.count + 1}: data after the table")


def read_smb(data: bytes) -> list[tuple[str, bool]]:
    """(name as written, loop) per effect, as SfxSet_ReadSmb reads them (smb_reader.cpp):
    `EffectNames [ n ] { (Effect "NAME" OneShot|Loop) * n }`. The game takes any token other
    than Loop as OneShot; here it must be one of the two."""
    p = Parser(data)
    p.expect(SMB_TABLE)
    out = []
    for _ in range(p.begin_array()):
        p.expect(SMB_EFFECT)
        name = p.read_str()
        flag = p.key()
        if flag not in (SMB_ONE_SHOT, SMB_LOOP):
            raise FormatError(f"token {p.count}: flag {flag:#x}, not OneShot/Loop")
        out.append((name, flag == SMB_LOOP))
    p.expect("}")
    _end(p)
    return out


def write_smb(js: dict) -> bytes:
    """SMB bytes from `smb/<NAME>.json`: `effects` in order, each `name` and `loop`."""
    w = Writer()
    w.key(SMB_TABLE)
    w.begin_array(len(js["effects"]))
    for e in js["effects"]:
        w.key(SMB_EFFECT)
        w.str(e["name"])
        if not isinstance(e["loop"], bool):
            raise FormatError(f"loop {e['loop']!r}: true or false")
        w.key(SMB_LOOP if e["loop"] else SMB_ONE_SHOT)
    w.punct("}")
    return w.bytes()


@functools.cache
def _spb_keys() -> dict[int, str]:
    return gol_bin.load_keys("SPB")


def _ignored_id(v) -> int:
    """The keyword after `Ignored`: its SPB name, `kNN`/`xNNNN`, or the id as a number."""
    if isinstance(v, int) and not isinstance(v, bool):
        return v
    if isinstance(v, str):
        ids = {n: k for k, n in _spb_keys().items()}
        if v in ids:
            return ids[v]
        if re.fullmatch(r"k[0-9a-f]{2}|x[0-9a-f]{4}", v):
            return int(v[1:], 16)
    raise FormatError(f"ignored {v!r}: not an SPB keyword")


def read_spb(data: bytes) -> list[dict]:
    """The sounds of an SPB as SfxRegistry_ReadSpb reads them (spb_reader.cpp), in file order:
    `written` (the name as written; empty continues the previous sound), `name` (the sound it
    names), and its variants `{ Effect "NAME" [Ignored <keyword>] [AtPlayer] Volume <int> }`
    (effect, at_player, ignored, volume). The game's switch takes these keywords in any order
    and skips other tokens until Volume; every variant in the archive has this order, and the
    reader requires it, so the writer's order is the file's."""
    p = Parser(data)
    p.expect(SPB_TABLE)
    out, group = [], ""
    for _ in range(p.begin_array()):
        p.expect(SPB_SOUND)
        written = p.read_str()
        group = name8(written) or group
        variants = []
        for _ in range(p.begin_array()):
            p.expect("{")
            p.expect(SPB_EFFECT)
            v = {"effect": p.read_str(), "at_player": False, "ignored": None}
            k = p.key()
            if k == SPB_IGNORED:
                ig = p.key()
                v["ignored"] = _spb_keys().get(ig, ig)
                k = p.key()
            if k == SPB_AT_PLAYER:
                v["at_player"] = True
                k = p.key()
            if k != SPB_VOLUME:
                raise FormatError(f"token {p.count}: keyword {k:#x} where Ignored, AtPlayer or Volume goes")
            v["volume"] = p.read_int()
            p.expect("}")
            variants.append(v)
        p.expect("}")
        out.append({"name": group, "written": written, "variants": variants})
    p.expect("}")
    _end(p)
    return out


def write_spb(js: dict) -> bytes:
    """SPB bytes from `GAME.SPB.json`: `sounds` in order, each `written` and its `variants`
    (effect, ignored, at_player, volume); `name` and `in_sets` are derived."""
    w = Writer()
    w.key(SPB_TABLE)
    w.begin_array(len(js["sounds"]))
    for s in js["sounds"]:
        w.key(SPB_SOUND)
        w.str(s["written"])
        w.begin_array(len(s["variants"]))
        for v in s["variants"]:
            w.punct("{")
            w.key(SPB_EFFECT)
            w.str(v["effect"])
            if v.get("ignored") is not None:
                w.key(SPB_IGNORED)
                w.key(_ignored_id(v["ignored"]))
            if not isinstance(v.get("at_player", False), bool):
                raise FormatError(f"at_player {v['at_player']!r}: true or false")
            if v.get("at_player"):
                w.key(SPB_AT_PLAYER)
            w.key(SPB_VOLUME)
            w.int(v["volume"])
            w.punct("}")
        w.punct("}")
    w.punct("}")
    return w.bytes()


def read_srb(data: bytes) -> list[tuple[int, str, int]]:
    """(entry index, sound name as written, id) as SfxBank_ReadSrb stores them (srb_reader.cpp):
    `SoundBank [ n ] { (<0x29 + id> "sound") * n }`, in file order; the entries fill the bank
    from the last index down (`i = count; while (--i != 0xFFFF)`)."""
    p = Parser(data)
    p.expect(SRB_TABLE)
    count = p.begin_array()
    out = []
    for k in range(count):
        tok = p.key()
        out.append((count - 1 - k, p.read_str(), tok - SRB_BASE))
    p.expect("}")
    _end(p)
    return out


def write_srb(js: dict) -> bytes:
    """SRB bytes from `srb/<NAME>.json`: `entries` in order, each `id` and `sound`."""
    w = Writer()
    w.key(SRB_TABLE)
    w.begin_array(len(js["entries"]))
    for e in js["entries"]:
        w.key(e["id"] + SRB_BASE)
        w.str(e["sound"])
    w.punct("}")
    return w.bytes()


# --- the converted forms -------------------------------------------------------------------------

def effect_index() -> dict[str, list[str]]:
    """Effect name (upper case) -> `set:index` of every sound set holding it (SfxSet::findEffect
    compares case-insensitively)."""
    out: dict[str, list[str]] = {}
    for smb in jamfs.by_ext("SMB"):
        stem = smb.rsplit("/", 1)[1][:-4]
        for i, (n, _) in enumerate(L.smb_names(smb)):
            out.setdefault(n.upper(), []).append(f"{stem}:{i}")
    return out


def smb_json(smb: str) -> dict:
    stem = smb.rsplit("/", 1)[1][:-4]
    return {"file": smb, "bank": set_paths(stem)[0], "loaded_by": "SfxSet_ReadSmb (SfxSet::load)",
            "effects": [{"index": i, "name": n, "loop": f} for i, (n, f) in enumerate(read_smb(jamfs.read(smb)))]}


def spb_json(spb: str, where: dict) -> dict:
    sounds = read_spb(jamfs.read(spb))
    missing = 0
    for s in sounds:
        for v in s["variants"]:
            v["in_sets"] = where.get(name8(v["effect"]).upper(), [])
            missing += not v["in_sets"]
    return {"file": spb, "loaded_by": "SfxRegistry_ReadSpb (SoundFrontEnd::start: loadSounds(\"game\"))",
            "sounds": sounds, "variants_without_set": missing}


def registry_of(spbs: list[dict]) -> dict[str, list[dict]]:
    """Sound name (upper case) -> its variants, over the SPBs' JSON (SfxRegistry::add)."""
    registry: dict[str, list[dict]] = {}
    for js in spbs:
        for s in js["sounds"]:
            registry.setdefault(s["name"].upper(), []).extend(s["variants"])
    return registry


def srb_json(srb: str, registry: dict) -> dict:
    kw = gol_bin.load_keys("SRB")
    items = []
    for idx, name, sid in read_srb(jamfs.read(srb)):
        variants = registry.get(name8(name).upper())
        items.append({"entry": idx, "id": sid, "game_id": f"{sid + SOUND_ID_BASE:#x}",
                      "keyword": kw.get(sid + SRB_BASE), "sound": name, "in_spb": variants is not None,
                      "variants": variants or []})
    return {"file": srb, "entries": items}


def rebuild(src: Path, every: bool) -> tuple:
    """SMB, SPB and SRB bytes from `smb/<NAME>.json`, `GAME.SPB.json` and `srb/<NAME>.json`,
    and BFX bytes from `<dir>/<BANK>.json`: those that differ from a fresh conversion of the
    archive's file (every=True: all). Derived fields are ignored (docs/assets.md)."""
    r = Result()
    files = {}
    where = effect_index()
    spbs = {spb: spb_json(spb, where) for spb in jamfs.by_ext("SPB")}
    registry = registry_of(list(spbs.values()))
    jobs = ([(smb, f"smb/{smb.rsplit('/', 1)[1][:-4]}.json", smb_json, write_smb)
             for smb in jamfs.by_ext("SMB")]
            + [(spb, f"{spb.rsplit('/', 1)[1]}.json", lambda p: spbs[p], write_spb) for spb in spbs]
            + [(srb, f"srb/{srb.rsplit('/', 1)[1][:-4]}.json", lambda p: srb_json(p, registry), write_srb)
               for srb in jamfs.by_ext("SRB")]
            + [(bfx, f"{bfx[len('GAMEDATA/'):-4]}.json", lambda p: bank_json(p, Result())[0], write_bfx)
               for bfx in jamfs.by_ext("BFX")])
    for path, rel, fresh, write in jobs:
        f = src / rel
        if not f.exists():
            continue
        try:
            if not every and same_json(f, fresh(path)):
                continue
            files[path] = write(json.loads(f.read_text()))
        except TABLE_ERRORS as e:
            r.problems.append(f"{path} (from {rel}): {type(e).__name__}: {e}")
    r.summary = (f"{len(jamfs.by_ext('SMB'))} SMB, {len(jamfs.by_ext('SPB'))} SPB, "
                 f"{len(jamfs.by_ext('SRB'))} SRB, {len(jamfs.by_ext('BFX'))} BFX")
    return r, files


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
    mdir = out / "smb"
    mdir.mkdir(exist_ok=True)
    for smb in jamfs.by_ext("SMB"):
        stem = smb.rsplit("/", 1)[1][:-4]
        bfx, _ = set_paths(stem)
        try:
            ents = L.smb_names(smb)
            js = smb_json(smb)
        except (L.SongError, *TABLE_ERRORS) as ex:
            r.problems.append(f"{smb}: {ex}")
            continue
        if not bfx:
            r.problems.append(f"{smb}: no {stem}.BFX in {SET_DIR}")
        (mdir / f"{stem}.json").write_text(dumps(js) + "\n")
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
    spbs = []
    for spb in jamfs.by_ext("SPB"):
        try:
            js = spb_json(spb, where)
        except TABLE_ERRORS as ex:
            r.problems.append(f"{spb}: {ex}")
            continue
        spbs.append(js)
        (out / f"{spb.rsplit('/', 1)[1]}.json").write_text(dumps(js) + "\n")
    registry = registry_of(spbs)
    # object sound banks
    srows = []
    sdir = out / "srb"
    sdir.mkdir(exist_ok=True)
    for srb in jamfs.by_ext("SRB"):
        stem = srb.rsplit("/", 1)[1][:-4]
        try:
            js = srb_json(srb, registry)
        except TABLE_ERRORS as ex:
            r.problems.append(f"{srb}: {ex}")
            continue
        for e in js["entries"]:
            effs = [f"{name8(v['effect'])}@{'/'.join(v['in_sets']) or '-'}" for v in e["variants"]]
            srows.append([stem, e["entry"], e["game_id"], e["keyword"] or "", e["sound"], int(e["in_spb"]),
                          " ".join(effs)])
        (sdir / f"{stem}.json").write_text(dumps(js) + "\n")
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
