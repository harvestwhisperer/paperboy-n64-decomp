# Phase 10, pass 10: the round's results screen

`tools/nm_rank.py` put `src/seg3/ui_round_results` first: 18 drafts, five with wrong references, the most of any
TU. All 18 match, so the TU is C++ from end to end (45 functions, `.rodata`, `.data`, vtable), in both versions.

- 504 → 486 drafts, 5,035 → 5,053 matched functions; 200 of 328 game TUs fully matched.
- The structure came first: the functions after the vtable are inline members (their literals show where
  each was parsed). With them written that way, 843 differing instructions became 190 at once.
- `gSecretCodes` → `sSecretCodes`: a static of `drawSecretCode`.
- `tools/gen_c.py --check` accepts a `literal` row without a mention in the source.

## Behaviour the drafts had wrong
| Function | Draft | ROM |
|---|---|---|
| `drawSecretCode` | the code is lost by a subscriber's house that was delivered to | lost by a house that does not subscribe or was not delivered to (`unk480` 2): it needs a perfect round |
| `drawBossOutcome`, level 27 | "You ROCK!!!" at y -2.75, "Try Again." at -4.75 | -4.75 and -2.75 |

The swapped y positions did not show in `nm_rank.py`: it compares the set of references, so two literals used in
each other's place pass. Comparing the compiled `.rodata` with the ROM's, word by word, finds them once the whole
TU compiles.

## Method
Matching the last 170 instructions was a search over source shapes: many variants of one method compiled as
extra members of one object, each aligned with the ROM (`nm_rank.compare_obj`). A thousand statement orders take
seconds, so orders of independent loads are better searched than reasoned about (`drawSubscriberHits`,
`drawSecretCode`). Several orders can match; the one kept is a choice, not evidence.

## Next targets: drafts whose references differ from the ROM's
`-` only the draft, `+` only the ROM (see `pass9.md`).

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
| `update__11ModelEffectl` | `src/seg2/model_effect` | 58 / 329 | -isArrowLeft__6Player |
| `drawArrow` | `src/seg2/route_map` | 87 / 235 | +0x3f800000 |
| `drawScreenTriangle__16N64RenderContextP12ScreenVertexN21P11GolMaterial` | `src/main/n64_render_context` | 87 / 292 | -gOrthoMtx +D_72C30 |
| `drawInBox__11GolFontBaseP9GolStringP15GolRenderDevicellffP7GolRectl` | `src/main/gol_font_base` | 125 / 155 | +findGlyph__11GolFontBaseUs |
| `measureWrapped__11GolFontBaseP9GolStringllffPUlPl` | `src/main/gol_font_base` | 182 / 267 | -0x41f00000 +findGlyph__11GolFontBaseUs |
| `updateCamera__11ChaseCamerall` | `src/seg2/chase_camera` | 183 / 474 | -attachToPlayer__11ChaseCamera -updateSlope__11ChaseCamera -stepSpring__11ChaseCameral +nearestInGroupTo__14ScriptedObjectUlG5Vec3f +testAndSeparate__14WorldCollisionP10GameObjectT1 +gCollisionManager +0x3e4ccccd |
| `Ldb_ReadObject` | `src/seg2/ldb_reader` | 199 / 405 | -gWorldCollision |
| `handleResult__11PakSaveMenul` | `src/seg2/pak_save_menu` | 211 / 267 | +strcpy |
| `update__11GameSession` | `src/seg2/game_session_frame` | 211 / 699 | +strcpy |
| `updateView__11ChaseCameral` | `src/seg2/chase_camera` | 223 / 774 | -0x3f666666 -0xc1500000 +'?fffAP' |
| `drawWrapped__11GolFontBaseP9GolStringP15GolRenderDevicellllffP7GolRectll` | `src/main/gol_font_base` | 290 / 257 | +findGlyph__11GolFontBaseUs |
| `update__13DrivingMotionl` | `src/seg2/driving_motion` | 2108 / 3228 | -respawn__13DrivingMotion |
