# Phase 10, pass 11: the bitmap fonts

`gol_font_base` had three drafts missing the same `findGlyph` call and a tail cut off as `gol_font_base_inline`.
Both had one cause: it is one TU built `-O3`. Merged, it matches whole in both versions (41 functions, `.rodata`,
`.data`, `.bss`, vtable).

- 486 → 472 drafts, 5,053 → 5,067 matched functions; 201 of 327 game TUs fully matched.
- The structure came first again: with the two sources joined in reverse ROM order and compiled `-O3`, the tail fell
  into the ROM's order, the `findGlyph` calls appeared, and `drawInBox` went from 125 differing instructions to 29.
- `sFontTexture`, `sGlyphIndexBuf`: file-local statics (were `g`). The static pair is `_GLOBAL_.I/D.gFontHeap`.
- `gol_texture_set` includes `tiled_surface.h` itself.

## Behaviour the drafts had wrong
| Function | Draft | ROM |
|---|---|---|
| `drawWrapped` | skips leading spaces on the first line and after a line break | skips them on wrapped lines only, as `measureWrapped` does |

## Method
- Variants of one function compiled as whole copies of the TU, six at a time, each compared with the ROM
  (`nm_rank.compare_obj`): 200 in half a minute. The comparison takes the ROM's code through the built ELF's
  addresses, so it is wrong while the build does not match.
- A change to a shared header (`GolString::size()`) that fixed `drawInBox` broke `gol_string`: only the full build
  showed it. The difference was in `drawString`.

What each shape in the code turned out to mean is in the pattern log (`docs/compiler.md`).

## Next targets
`tiled_surface` with `tiled_surface_methods`: the same two signs (a static pair mid-TU, a tail of small methods).
Then the drafts whose references differ from the ROM's (`-` only the draft, `+` only the ROM; see `pass9.md`):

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
| `updateCamera__11ChaseCamerall` | `src/seg2/chase_camera` | 183 / 474 | -attachToPlayer__11ChaseCamera -updateSlope__11ChaseCamera -stepSpring__11ChaseCameral +nearestInGroupTo__14ScriptedObjectUlG5Vec3f +testAndSeparate__14WorldCollisionP10GameObjectT1 +gCollisionManager +0x3e4ccccd |
| `Ldb_ReadObject` | `src/seg2/ldb_reader` | 199 / 405 | -gWorldCollision |
| `handleResult__11PakSaveMenul` | `src/seg2/pak_save_menu` | 211 / 267 | +strcpy |
| `update__11GameSession` | `src/seg2/game_session_frame` | 211 / 699 | +strcpy |
| `updateView__11ChaseCameral` | `src/seg2/chase_camera` | 223 / 774 | -0x3f666666 -0xc1500000 +'?fffAP' |
| `update__13DrivingMotionl` | `src/seg2/driving_motion` | 2108 / 3228 | -respawn__13DrivingMotion |
