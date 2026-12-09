# Pass 8 merges

## L (levels, files, session, route map)
56 functions: 21 matching, 35 drafts, none left asm. Fast-forward merge; renames applied:
`func_800E32B0` → `markLostSubscribers__8RouteMap`, `func_800E334C` → `markDeliveries__8RouteMap`
(`method_rename.py`), `Ldb_ReadItems` → `Ldb_ReadValues`, `func_800BD7E0` →
`runFrame__11GameSession` (game_context.cpp takes its address through the alias
`GameSession_RunFrameAddr`, an asm label in `game_session_frame.h`).

Open from L (layouts the ROM proves; the drafts cast for now):
- `GameSessionBase::pad4` an s32 running flag; `GameSubContext` `pad15C` s32, 0x188 f32,
  0x18C/0x198/0x1A4 `Vec3f`s; `LevelDb` 0x1C..0x3C three `Vec3f`s; `ObjectRecord_Props3::unk54` f32.
- `RouteMap` `pad0` (s32 loaded flag), `pad64` (s32 map option), `pad647[1..]` (f32 pair): typing
  them needs `route.cpp` and `ui_level_intro.cpp` in the same commit.
- Effect records: `EffectType1Record::unk24`/`unk28`, `EffectType2Record::unk34`,
  `ModelEffectRecord::unk28`, `TrailEffectRecord::unk6C`, `TrailEffectRecord_Item::unk4` are f32;
  `ParticleEffectRecord` 0x20 is two words.
- `gButtonLayout`/`gStickLayout` are one `InputHandler_Maps`; `UiCommandRegistry` 0x8C5 four
  byte-aligned `ColorRGBA`s.
- `GolRenderDevice::drawScreenTriangle` takes a fifth argument (the mini map passes 0).
- The word at 0x801286C0 (a counter `Ldb_ReadObject` bumps) needs an atlas row (splat reads its
  `lui` as a constant).
- `_._9ObbParser` matches with `#pragma implementation "obb_parser.h"` (+ a `pad/seg2_800B40D8`
  piece) but `gen_c --check` does not count an implicit destructor as defined; `drawMap` and
  `setScreenCamera` match but their literals sit inside multi-word stubs.
