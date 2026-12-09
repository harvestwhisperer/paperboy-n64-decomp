# Assets pass 1: merge notes

Five workers (I images, G models, L levels/data, S scripts/cinema, A audio), Python only, each on
a branch `assets-<letter>`; all merged into master without conflicts. I's texture decoder was
merged first and handed to G; S's finding that ODB's table holds `AS_*` states went to G too.

After the merge `tools/assets/extract.py` runs 15 kinds from scratch in about a minute (130 MB)
with no failures; `gol_bin.py check` round-trips every token file with every keyword table.
A render of three glb files (SADOG skinned, SCPBOY textured, the STBASIC track) shows upright,
whole, textured models (a matplotlib check, not committed).

Coordinator changes at the merge:
- Format sections moved from the workers' notes into `docs/resources.md`, with a table of every
  format; `docs/assets.md` lists the kinds; `files.py` names each format's reader as the atlas
  does (S, A, L found the old wording wrong).

Not applied (left for a code pass; each worker's notes list them with the evidence):
- Field and method renames: I (`GolMaterial`, `GolTexture`, `GolBmpFile`/`GolImgFile`,
  `GolFontBase`), G (`GolModelBase`, `N64VertexArray_Vertex`, `CmbModelPartData`, `OdbFile`,
  `BbbRecord`, `BspTree_Leaf`), L (`LevelInfo`, `ObjectRecord`, `ObjectDesc`, `LevelDb`, the
  Props types, `GroundType`, `DemoRecording`; `UI_LINK_SELECT`/`UI_LINK_BACK`;
  `gLevelHudTypes` -> `gLevelHudTypes`), S (`ObjectBehavior`, `CompiledScript`, `Path`,
  `GroupDef`, `ScriptedObject`), A (`GameSubContext`, `MusMusicBank`, `GameMusic`, `SfxSound`,
  `SfxSet`; the `UiCmd_PlayMusic*` handlers).
- New constant headers: `include/ids/sounds.h` (`S_*` 0xA1..0x106), `include/ids/songs.h`
  (GAMEMSC song numbers), and keyword constants for the readers' `expectToken` calls.
- Comments: `GolTransform::setRotation` (points rotate by the conjugate), `Name8_ToBaseName`
  (tests only the first character).
- `gol_bin.py`: a keyword that switches the context of its block, so the generic ODB dump can
  name its animation-state table (G).
- `OBB.tsv` `AS` context: the 21 UI states 0xB7..0xCC that ODB.tsv names tentatively (G).

Game data facts found (in `docs/resources.md`): unread files (`TUTOR.LDB`, `EMPTY_TS.OCB`, the
SBKs, the movie MBKs, `NOTHING.TXT`); files the code names that are not in the archive
(`CHARDEFS.OCB`, `paperboy.udb`); script quirks the game tolerates (`WAFROG`, `HCIGOR2`);
`gObbKeywords` gives 0x45 to both AS_ENTER and AS_EXPLODE; GENERAL.HLB entries 81..87 are never
shown.
