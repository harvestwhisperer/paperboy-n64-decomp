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

## U (UI)
135 functions: 69 matching, 66 drafts (16 tier 1, 14 tier 2, 36 tier 3). Conflicts: `route_map.h`
(master's, which L had already extended), `tiers.csv` (both sides). Renames applied:
`D_800B5968`/`func_800D71F0`/`func_800D7214` → `_vt.`/`_._`/`__12Unk_800B5968` (the destructor is
compiled now, the `.set` aliases are gone); `TextRenderer::drawCharAtObject`/`drawAtObject` take
`GameObject*`/`Mat3f*`; `drawLevelResults__14UiRoundResultsl`; `resetBar__8RoundHudPCc`,
`placeAtPlayer__9UiManagerP9UiElementP10GameObjectfff` (methods with an unused `this`). Not
applied: names for the local copies `func_800E69BC`/`func_800E69D8` (local copies keep their
placeholders). L's session draft followed U's `GameSubContext::unk16C`.

Open from U:
- `GameSubContext::unk188` an f32 angle; `RouteMap` 0x64 the mini map's s32 flag, 0x648/0x64C f32
  map offsets (same as L's findings); `RoundHud::drawTime`'s `Unk_800C3A18*` is a `RoundClock*`.
- Matches parked because their strings are first used by a function still in asm (16 tier 1
  rows): they unpark once those functions match.
- `gen_c --check` does not follow data → data references (strings reached only through a compiled
  pointer table).

## M (motions, player, effects, cinema)
29 functions: 11 matching (+ `particle_effect_set`'s `load` draft now matches), 18 drafts. The seg3
implicit destructors compile with the destructor left undeclared. Conflicts: `compiler.md` and
`tiers.csv` appends. Renames applied: `getAdvance`/`getGlyphImage__12TextRendererSc` → `...c` (a
plain, unsigned `char`: callers pass the byte as loaded, which also explains U's lb/lbu
`drawShadowed`). Not applied: `D_80129E20`/`func_801357B0` → `_vt.`/`_._13EmbTextParser` (local
copies keep their placeholders; their notes now name the class).

Open from M:
- `TrickCounter`'s two out-of-line copies match but are free functions carrying the members'
  linker names, which `gen_c --check` does not count as definitions.
- `GroundSurface` f32s at 0x4/0x8/0xC/0x24/0x28, a name at 0x18 (read through a cast);
  `WorldCollision::rayCast`'s last parameter is a `GroundSurface*`; `TrailEffectRecord_Item` and
  `TrailParams::offsets`/`unk4C..50` share a float-pair type.
- `keepsSoundVolume__10GameObject` (flag bit 9) is doubtful: `animation_motion` stops at walls on it.
