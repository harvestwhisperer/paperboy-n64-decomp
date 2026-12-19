# Scripts and cinema: OBB, CDB, CEB, WDB (assets pass 1, worker S)

The format sections are in `docs/resources.md` ("Object behaviour scripts and cinema"); this file keeps the
proposals and open questions of assets pass 1.

## Proposals

Code (src/include/atlas; not made):
- `ObjectBehavior` (include/types/object_behavior.h): `unk8` → `behaviors`, `count8` →
  `behaviorCount`, `unk14`/`count14` → `regions`/`regionCount`, `unk10` → `paths`, `unkC` →
  `groups`, `unk18` → `varIds` (TokenList), `unk1C` → `varValues`, `unk20` → `varNames`
  (`const char**`), `unk28` → `timers`, `unk2C` → `motionStates`, `unk50`/`unk54` →
  `effectCount`/`effectNames`.
- `CompiledScript` (include/types/compiled_script.h): `unk0` → `event`, `unk4` → `group`,
  `unk5` → `region`.
- `Path::global` → `global` (Global = 1, Local = 0); `GroupDef::index` → `index` (the group's `G`).
- `ScriptedObject::variantRegion` → `variantRegion`, `unk10D` → `pathIndex` (set by the `R`/`P` opcodes).
- `OdbFile` (odb_reader): section 0x2C's table (`unk8`) holds `AS_*` tokens per animation
  (`ACBOSS.ODB`: AS_IDLE, AS_SHOOT, ... match its OBB's states); `enterBehavior` looks the
  state's token up in it. Worker G's ODB.tsv can take the names from OBB.tsv's `AS` context.
- `World_Object::flags` 2 (token 0x42): its reader (`GolModelEntity::func_8002491C`/`2C`) has
  no caller: unnamed.
- `interpret`: `readArg` returns an uninitialised value for a tag it does not know; the `EVENT`
  opcode would hit it (no data uses it).
- The `gObbKeywords` entry `AS_EXPLODE` (0x45) duplicates `AS_ENTER`: a slip in the game's table.

Shared files:
- `docs/resources.md`: the sections above can replace "Per-format notes" for OBB/CDB/CEB/WDB;
  the keyword table paragraph should say that OBB's contexts are `` (file), VAR, op, AS, MS, EV.
- `docs/assets.md`: add the kinds `scripts` (251 files + index.json) and `cinema` (34 files,
  9 timelines, index.json).
- `tools/assets/files.py` (if it labels formats/readers): OBB → `Obb_Load`; CDB →
  `GolMovieSet::load`; CEB → `CinemaScene::load`; WDB → `World::load`.

## Open questions
- Who loads `EMITTER.WDB`'s world for anything (it is empty in all five cinemas)?
- The `.SBK`/`.MBK` beside each cinema's sound bank: read by the audio code under another name?
  (worker A).
- `ELSEIF` is an "or" in the interpreter; no file uses it, so the data cannot tell what the
  authors meant by it.
- The interpreter is a NON_MATCHING draft: the argument table fits all 9,029 statements, which
  supports it, but its cases should be rechecked when it matches.
