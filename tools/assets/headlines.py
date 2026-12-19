"""The newspaper headlines: UI/HEADLINE.HDB (the per-level lists) and UI/HEADLINE.HLB,
UI/GENERAL.HLB (the headline texts and their scenes) as JSON and UTF-8 text.

- `headlines/<file>.json`: Headline_LoadLists (HDB) and Headline_LoadPage (HLB) replayed
  (tools/assets/_formats.py).
- `headlines/HEADLINE.txt`, `headlines/GENERAL.txt`: number, the title as shown (TextRenderer::
  drawFormatted's codes: `%C` a new line, `%P` "Paperboy"/"Papergirl", `%N` the player's name,
  `%L` the level code, `%S<col>` a colour, `%V<act>` a pad button glyph) and the scene
  (`LEVELS\\<page>.LDB/.OCB`, PaperState::enter).
- `headlines/lists.txt`: per level its list (HeadlineDb::pickNext walks the kinds 0x101..0x107
  in turn; HeadlineList::testCondition the conditions) with each entry's title.

The strings are Windows-1252 (0x92 is a right quote); the text forms are UTF-8.

Rebuild (`tools/assets/rebuild.py headlines`): an edited JSON is written back by
_formats.write_hdb/write_hlb. In an HLB entry `title` counts (the game's bytes as latin-1
characters: 0x92 is "\u0092"); `text`, its Unicode reading, is derived and ignored.
Formats: research/assets/levels.md.
"""
from __future__ import annotations

import json
import re
from pathlib import Path

import _formats
import jamfs
from _gamedata import FormatError, same_json
from extract import Result

KIND = "headlines"
ORDER = 42
DOC = "headlines/*.json, HEADLINE.txt/GENERAL.txt (UTF-8, %-codes explained), lists.txt"

LEGEND = """\
# Codes (TextRenderer::drawFormatted): %C new line (shown here as " / "), %P "Paperboy" or
# "Papergirl" (GameSettings::girl), %N " " + the player's name, %L " " + the level code,
# %S<BLK|WHT|BLU|GRN|RED|YEL|PRP> a colour, %V<ACC|BRA|HOP|MAP|PWR|CAM|TRL|TRR|SWI|ABT|BBT>
# the glyph of the pad button for an action.
"""


def text(s: str) -> str:
    """A game string (decoded latin-1 by the reader) as Unicode: its Windows-1252 meaning."""
    return s.encode("latin1").decode("cp1252", errors="replace")


def shown(s: str) -> str:
    """The title with its line breaks as " / " and %P as the game's words."""
    t = text(s).replace("%C", " / ")
    return re.sub(r"%P", "Paperboy|Papergirl", t)


def _hlb(path):
    """read_hlb's JSON with each title's Unicode reading (`text`)."""
    d = _formats.read_hlb(jamfs.read(path))
    for h in d["headlines"]:
        h["text"] = text(h["title"])
    return d


def extract(out: Path) -> Result:
    r = Result()
    out.mkdir(parents=True, exist_ok=True)
    pages = {}
    for f in ("HEADLINE", "GENERAL"):
        path = f"GAMEDATA/UI/{f}.HLB"
        try:
            d = _hlb(path)
        except Exception as e:  # noqa: BLE001
            r.problems.append(f"{path}: {type(e).__name__}: {e}")
            continue
        (out / f"{f}.HLB.json").write_text(json.dumps(d, indent=1, ensure_ascii=False) + "\n")
        pages[f] = {h["number"]: h for h in d["headlines"]}
        lines = [f"# {path}: {len(d['headlines'])} headlines (number, title, scene)", LEGEND]
        for h in d["headlines"]:
            scene = h["page"]
            if not jamfs.find(f"LEVELS/{scene}.LDB"):
                r.problems.append(f"{path}: headline {h['number']}: no LEVELS\\{scene}.LDB")
            lines.append(f"{h['number']:3}  {shown(h['title'])}  [{scene}]")
        (out / f"{f}.txt").write_text("\n".join(lines) + "\n", encoding="utf-8")
        dup = len(d["headlines"]) - len(pages[f])
        if dup:
            r.problems.append(f"{path}: {dup} duplicate numbers")

    path = "GAMEDATA/UI/HEADLINE.HDB"
    try:
        hdb = _formats.read_hdb(jamfs.read(path))
    except Exception as e:  # noqa: BLE001
        r.problems.append(f"{path}: {type(e).__name__}: {e}")
        hdb = None
    if hdb:
        (out / "HEADLINE.HDB.json").write_text(json.dumps(hdb, indent=1, ensure_ascii=False) + "\n")
        hl = pages.get("HEADLINE", {})
        lines = [f"# {path}: {len(hdb['lists'])} lists. Kinds are picked in order (HeadlineDb::pickNext):",
                 "# Intro 0x101, Event 0x102 (queued by a script), Conditional 0x103, Ordered 0x104,",
                 "# Random 0x105/0x106 (one time in four), General 0x107 (a random GENERAL.HLB 0..80).",
                 "# Conditions (HeadlineList::testCondition): Always, Perfect (rating 100), Medal (on the",
                 "# operand's level), Medium/Hard/NotEasy (difficulty), Boy/Girl, FewSubscribers (< 50%),",
                 "# LevelFlag (GameSettings::goalMet of the operand's level), FirstCoin/SecondCoin (RoundSummary).",
                 ""]
        used = set()
        for lst in hdb["lists"]:
            lines.append(f"{lst['name']} ({len(lst['entries'])} entries)")
            for e in lst["entries"]:
                n = e.get("headline")
                cond = e.get("conditionName", "")
                if "operand" in e:
                    cond += f"({e['operand']})"
                if n is None:
                    title = "a random general headline" if e["kind"] == "General" else ""
                else:
                    used.add(n)
                    h = hl.get(n)
                    title = f"{n}: {shown(h['title'])} [{h['page']}]" if h else f"{n}: (not in HEADLINE.HLB)"
                    if not h:
                        r.problems.append(f"{path}: {lst['name']}: headline {n} not in HEADLINE.HLB")
                lines.append(f"  {e['kind']:12} {cond:16} {title}")
            lines.append("")
        unused = sorted(set(hl) - used)
        lines.append(f"HEADLINE.HLB numbers no list names: {', '.join(map(str, unused)) or 'none'}")
        (out / "lists.txt").write_text("\n".join(lines) + "\n", encoding="utf-8")
    r.summary = (f"{sum(len(v) for v in pages.values())} headlines in {len(pages)} HLB files, "
                 f"{len(hdb['lists']) if hdb else 0} lists")
    return r


def rebuild(src: Path, every: bool) -> tuple:
    """HEADLINE.HDB and the HLB files from `src/<NAME>.json`: those whose JSON differs from the
    archive file's conversion (every=True: all)."""
    r = Result()
    files = {}
    todo = [("GAMEDATA/UI/HEADLINE.HDB", lambda p: _formats.read_hdb(jamfs.read(p)), _formats.write_hdb)]
    todo += [(f"GAMEDATA/UI/{f}.HLB", _hlb, _formats.write_hlb) for f in ("HEADLINE", "GENERAL")]
    for path, conv, wr in todo:
        f = src / f"{path.rpartition('/')[2]}.json"
        if not f.exists() or (not every and same_json(f, conv(path))):
            continue
        try:
            files[path] = wr(json.loads(f.read_text()))
        except (FormatError, KeyError, TypeError, ValueError, AttributeError) as e:
            r.problems.append(f"{path}: {type(e).__name__}: {e}")
    r.summary = f"{len(todo)} files"
    return r, files
