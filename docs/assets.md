# Assets

`make split` extracts the LJAM archive's files to `assets/jam/GAMEDATA/...` (their bytes as the
game loads them; `tools/assets/ljam.py`), and the build packs `game.jam` back from that tree and
`config/jam/layout.tsv`, so an edited file goes into the ROM. `make assets`
(`tools/assets/extract.py [KIND ...]`) writes the converted forms to `assets/extract/<kind>/`.
Everything under `assets/` is generated and never committed. Formats: `docs/resources.md`.

| Kind | Writes | Files |
|---|---|---|
| `files` | `index.tsv`: path, offset, size, shared block, extension, format, reader | 4,056 |
| `tokens` | `GAMEDATA/.../<file>.txt`: every token file in the lossless text form | 3,444 |

A token file's text can be edited and built back: `tools/assets/gol_bin.py build X.GDB.txt
assets/jam/GAMEDATA/.../X.GDB`, then `make`.

## Archive contents

| Directory | Files | What |
|---|---|---|
| `UI/` | 813 | front-end screens (`.LDB`), their models (`.GDB/.MDB/.TDB/.SDB/.ADB/.ODB` sets), headlines (`.HDB/.HLB`) |
| `TRACKOBJ/<letter>/` | 1,301 | object models by first letter, with skeletons, animations and attachment points |
| `TRACKS/<track>/` | 365 | each level's ground model, materials, textures, BSP (`.BDB`), bounds (`.BVB`), scripts |
| `LEVELS/` | 236 | level databases (`.LDB`), object placements (`.OCB`), routes (`.SCB`), level lists (`.UDB`), ground types (`.PGB`) |
| `OBF/` | 247 | object behaviour scripts (`.OBB`), the effect database `MASTER.EDB` |
| `MOVIES/<movie>/` | 468 | cinematics (`.CDB/.CEB/.WDB/.IDB`), their models and sound banks |
| `AUDIO/` | 371 | libmus banks (`.PTR/.WBK`), songs and effects (`AUDION64/*.BIN/.BFX`), sound tables (`.SMB/.SRB/.SPB`) |
| `FONTS/` | 171 | font glyph images and models |
| `FX/` | 78 | effect textures and models |
| `DEMOS/` | 1 | the attract-mode demo (`STBASIC.DMB`) |
