"""The attract-mode demo (DEMOS/STBASIC.DMB) and the effect database (OBF/MASTER.EDB) as JSON,
with readable text forms.

- `gamedata/STBASIC.DMB.json`, `STBASIC.DMB.txt`: Dmb_Read replayed; the text is the recording
  as a timeline: per frame entry its stick axes (PlayerInput::updateAnalog), how long it holds
  (DemoRecording::advance) and its button events (PlayerInput::handleEvent codes, named after
  the player action they call).
- `gamedata/MASTER.EDB.json`, `MASTER.EDB.txt`: Edb_Read replayed, a record per effect by
  section, and a table of the effects with the resource each loads from FX\\ (EffectDatabase).

Readers: tools/assets/_formats.py; formats: research/assets/levels.md.
"""
from __future__ import annotations

import json
from pathlib import Path

import _formats
import jamfs
from extract import Result

KIND = "gamedata"
ORDER = 41
DOC = "gamedata/STBASIC.DMB.json/.txt (demo timeline), MASTER.EDB.json/.txt (effects)"


def _dmb_text(path, d):
    lines = [f"# {path}: level {d.get('level')}, random seed {d.get('seed')}, "
             f"{len(d['frames'])} entries, event pool {d.get('eventPool')}",
             "# frame  entry  hold  stick (x, y)  events (handleEvent code name @ time)", ""]
    frame = 0
    stick = [0.0, 0.0]
    for i, f in enumerate(d["frames"]):
        if "stick" in f:
            stick = f["stick"] + stick[len(f["stick"]):]
        ev = "  ".join(f"{e['eventName']}@{e['time']}" for e in f.get("events", []))
        lines.append(f"{frame:6} {i:6} {f.get('hold', 0):5}  "
                     f"({stick[0]:5.2f}, {stick[1]:5.2f})  {ev}")
        frame += f.get("hold", 0) + 1
    lines.append(f"\n# {frame} frames in all")
    return "\n".join(lines) + "\n"


def _edb_text(path, d):
    lines = [f"# {path}: effect records by section (EffectMaster::create finds them by name)", ""]
    for sec, recs in d.items():
        lines.append(f"[{sec}] {len(recs)}")
        for rec in recs:
            res = rec.get("resource") or rec.get("model") or ""
            rest = ", ".join(f"{k}={v}" for k, v in rec.items() if k not in ("name", "resource"))
            lines.append(f"  {rec['name']:10} {res:10} {rest}")
        lines.append("")
    return "\n".join(lines) + "\n"


def extract(out: Path) -> Result:
    r = Result()
    out.mkdir(parents=True, exist_ok=True)
    n = 0
    for path, fn, tx in [(p, _formats.read_dmb, _dmb_text) for p in jamfs.by_ext("DMB")] + \
                        [(p, _formats.read_edb, _edb_text) for p in jamfs.by_ext("EDB")]:
        name = path.rpartition("/")[2]
        try:
            d = fn(jamfs.read(path))
        except Exception as e:  # noqa: BLE001
            r.problems.append(f"{path}: {type(e).__name__}: {e}")
            continue
        (out / f"{name}.json").write_text(json.dumps(d, indent=1, ensure_ascii=False) + "\n")
        (out / f"{name}.txt").write_text(tx(path, d))
        if fn is _formats.read_edb:
            # what EffectDatabase loads (from FX\\): a particle's texture set, a model's or a
            # trail's description; the other types load nothing
            for sec, field in (("particle", "resource"), ("model", "model"), ("trail", "resource")):
                for rec in d.get(sec, []):
                    res = rec.get(field)
                    if res and not any(jamfs.find(f"FX/{res}.{e}") for e in ("TDB", "MDB")):
                        r.problems.append(f"{path}: {sec} {rec['name']}: no FX\\{res}.TDB/.MDB")
        n += 1
    r.summary = f"{n} files"
    return r
