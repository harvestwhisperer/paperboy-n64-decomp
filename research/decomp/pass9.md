# Phase 10, pass 9: the drafts by measured distance; the HUD and the screen manager

Every game function has C, but a draft's tier was its author's estimate. `tools/nm_rank.py` compiles
every draft, aligns it with the ROM and compares what it refers to (callees, globals, and literals by
value, which `compare_func.py` masks), so a wrong string or constant shows up.

- 529 → 504 drafts, 5,010 → 5,035 matched functions. New TU `src/seg2/round_hud`, cut from `ui_manager`.
- `round_hud` and `ui_manager`: 18 of 22 drafts match; the other four (`draw__8RoundHud`,
  `drawScore__8RoundHudP12TextRendererP15ObjectNameTable`, `buildElements__9UiManagerP12ObjectRecordl`,
  `showLevelSelect__9UiManager`) have the ROM's size and references and differ in registers only (tier 1).
- Seven drafts elsewhere match (six of them already did: their notes were stale).

## Behaviour the drafts had wrong
| Function | Draft | ROM |
|---|---|---|
| `showLevelSelect` | opened "OPSC"; no step back to the previous level | opens "LV1"; when the next level is not playable, goes to the previous sign unless its target is reached |
| `updateResult` | attract exit on "OPSC" | on "NEIG" |
| `updateIntro` | sounds on "DUMY", advanced "SPNP" | "SCOR", "TIME" |
| `drawScore` | medal text at y -3, one draw for all | y -13, one draw per medal |
| `drawCountdown` | y -3 | y -5 |
| `drawTime` | y 0 | y 1 - scale |
| `draw__8RoundHud` | "SUB" text at y + 1 / y | y - 2 / y + 2 |
| `drawPapers` | blink counter tested after the increment | before |
| `handleAction`, `draw__9UiManager` | no pal code | pal's "INSERT CONTROLLER%CPAK NOW" prompt (`UiManager::unk12C`) |
| `handleContact__13CollisionGridP10GameObjectT1PfP5Vec3fT4` (still tier 3) | "GIcon" | "GIcoin" |
| `shoot`, `render` (player), `SoundSource::compute*` | called `sqrtf__Ff`, which does not exist | `sqrtf` |

## Signatures
`RoundHud::setBar(u32, u32, const char*)`; `RoundHud::drawTime` takes the `RoundClock` and the (unused)
name table; `UiManager::placeAtPlayer` takes its offset as a `Vec3f` by value;
`UiCmd_ResetIdleTimer` is `UiCommandRegistry::resetIdleTimer` (its one caller passes
`gUiCommandRegistry`); `ObjectDesc::parts` is an `OdbRecord*`.

## Next targets: drafts whose references differ from the ROM's
`-` only the draft, `+` only the ROM. A leaf the ROM inlined shows as `-callee` and is harmless; a string or a
constant is a likely bug.

| Function | TU | Insns differing / size | References |
|---|---|---|---|
| `_._18N64TiledSurfaceSet` | `src/main/n64_tiled_surface_set` | 0 / 18 | -_._12GolNameTable +_._16GolImageDatabase |
| `__18N64TiledSurfaceSet` | `src/main/n64_tiled_surface_set` | 0 / 14 | -__12GolNameTable +__16GolImageDatabase |
| `allocTransforms__11N64Skeleton` | `src/main/n64_skeleton` | 0 / 44 | -0x00 +0x00000000 |
| `_._15MovieLightEvent` | `src/seg3/movie_light_event` | 3 / 7 | -_vt.15MovieLightEvent |
| `_._16MovieCameraEvent` | `src/seg3/movie_camera_event` | 3 / 7 | -_vt.16MovieCameraEvent |
| `_._17MovieAmbientEvent` | `src/seg3/movie` | 3 / 7 | -_vt.17MovieAmbientEvent |
| `Str_CopyLower` | `src/seg2/object_desc_db` | 18 / 15 | -Str_CopyLower |
| `advance__14ScriptedObjectl` | `src/seg2/scripted_object` | 22 / 129 | -0x41f00000 |
| `saveSubscriptions__5RouteP14LevelSlotFlags` | `src/seg2/route` | 45 / 48 | -getHouse__5RouteUc |
| `drawCollected__14UiRoundResults` | `src/seg3/ui_round_results` | 49 / 113 | -'@ ' |
| `advance__14UiRoundResultsl` | `src/seg3/ui_round_results` | 50 / 95 | -animateMedal__14UiRoundResultsl +find__15ObjectNameTablePCc +'SBBE' +'SBSR' +'SBGD' |
| `render__14UiRoundResults` | `src/seg3/ui_round_results` | 52 / 120 | -drawStep__14UiRoundResults +drawMap__14UiRoundResults +drawSubscriberHits__14UiRoundResultsl +drawRating__14UiRoundResults |
| `update__11ModelEffectl` | `src/seg2/model_effect` | 58 / 329 | -isArrowLeft__6Player |
| `drawArrow` | `src/seg2/route_map` | 87 / 235 | +0x3f800000 |
| `drawScreenTriangle__16N64RenderContextP12ScreenVertexN21P11GolMaterial` | `src/main/n64_render_context` | 87 / 292 | -gOrthoMtx +D_72C30 |
| `drawHitTally__14UiRoundResults` | `src/seg3/ui_round_results` | 97 / 122 | -'@ ' |
| `drawInBox__11GolFontBaseP9GolStringP15GolRenderDevicellffP7GolRectl` | `src/main/gol_font_base` | 125 / 155 | +findGlyph__11GolFontBaseUs |
| `measureWrapped__11GolFontBaseP9GolStringllffPUlPl` | `src/main/gol_font_base` | 182 / 267 | -0x41f00000 +findGlyph__11GolFontBaseUs |
| `updateCamera__11ChaseCamerall` | `src/seg2/chase_camera` | 183 / 474 | -attachToPlayer__11ChaseCamera -updateSlope__11ChaseCamera -stepSpring__11ChaseCameral +nearestInGroupTo__14ScriptedObjectUlG5Vec3f +testAndSeparate__14WorldCollisionP10GameObjectT1 +gCollisionManager +0x3e4ccccd |
| `Ldb_ReadObject` | `src/seg2/ldb_reader` | 199 / 405 | -gWorldCollision |
| `drawMedalResult__14UiRoundResults` | `src/seg3/ui_round_results` | 209 / 300 | -0xc0000000 -0xc0600000 -0xc0200000 +0x3f000000 |
| `handleResult__11PakSaveMenul` | `src/seg2/pak_save_menu` | 211 / 267 | +strcpy |
| `update__11GameSession` | `src/seg2/game_session_frame` | 211 / 699 | +strcpy |
| `updateView__11ChaseCameral` | `src/seg2/chase_camera` | 223 / 774 | -0x3f666666 -0xc1500000 +'?fffAP' |
| `drawWrapped__11GolFontBaseP9GolStringP15GolRenderDevicellllffP7GolRectll` | `src/main/gol_font_base` | 290 / 257 | +findGlyph__11GolFontBaseUs |
| `update__13DrivingMotionl` | `src/seg2/driving_motion` | 2108 / 3228 | -respawn__13DrivingMotion |
