# Phase 10, pass 19: the whole game at `-O3`

Targets: the 20 files that pass 18 could not move from `-O2` by reordering, and `boot` and `nnsched`, not tried then (one session, no workers).

## Result
All 22 match whole at `-O3` in both versions, and with them every game file: 337 TUs (four cuts; 27 of them give the same code at `-O2`). `O3_SRCS` is every `.cpp` of `src/`.

| Cause | Files |
|---|---|
| order alone (with a large `inline` function, or a small one that closes the source) | `ui_round_results`, `gol_bounding_volume`, `gol_skeleton_base`, `gol_image_database`, `sfx_set` |
| `static inline` copies that are calls to the methods | `directory_stack`, `object_name_table`, `cinema_scene`, `cinema_positional_sound`, `nnsched`, `pak_save_menu` |
| two objects without a pad between them | `sfx_handle` / `sfx_bank`, `gdb_vertex_array` / `frustum`, `object_table` / `object_behavior`, `boot` / `boot_ctors` |
| a function under the size limit: getters, setters, vector helpers | `gol_stream` (`close`), `gol_render_device` (`restore`), `gol_oriented_entity` (`setOrientation*`), `cmb_model_part_track_data` (`load`), `n64_billboard` (`setImage`), `cinema_positional_sound` (`startAt`), `pak_save_menu` (`wasPakSwapped`) |
| a function over the size limit: redundant tests, a looser loop | `n64_font_set` (`freeArrays`), `long_name_table` (`addName`) |
| dead code | `pak_save_menu` (`touchPak`) |

### Findings
- `"SGB4"`, which no code uses, is the name of a screen that `touchPak`'s dead code showed.
- `nnsched`'s functions are in the SDK's order.
- Six `goto`s and pointer tricks went: `wasPakSwapped` is one condition, `setOrientationFixedUp` the vector helpers.
- Accessors moved to their headers, since other files inline them: `GolImageDatabase`, `GolMaterialDatabase`, `SaveFileSystem`, `PakManager`.
- `object_name_table` and `cmb_model_part_track_data` don't need `#pragma interface`; `collision_grid` and `collision_grid_link` still have it.

### Wording the ROM can't confirm
- `touchPak`'s code behind the `return`: only its size, its `FileInfo` and `"SGB4"` are known.
- Which getters and setters carry `setImage`, `startAt`, `wasPakSwapped` and `load` over the limit.
- `frustum`, `boot_ctors`: the names of the files.
