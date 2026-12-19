# Phase 10, pass 18: the data still from asm

Targets: pass 17's "Data still from asm": 11 game `.data` pieces and the 36 files with `INCLUDE_RODATA` (one session, no workers).

## Result
Every game `.data` and `.bss` piece and every vtable and literal comes from the C++, in both versions, but three literals of `cheat_codes` that
belong to the draft of `showCodes`. 333 game TUs (one cut), 13 more built `-O3`.

| What | Files | How |
|---|---|---|
| `.data` | the 11, with `game_sub_context` (`gGameSubContext` is its own) | tables and globals defined in C |
| an unused "NULL" at the head | 15 | an unused inline function that returns it |
| vtable only | `effect`, `effect_type1`, `effect_type4`, `palette_cycle_effect`, `tu_CA5E0`, `tu_CA7B0`, `ui_background_item`, `cinema_text`, `ui_vertical_slider` | dropping `#pragma interface` is enough (`-O2`, ROM order) |
| literals on the wrong side of the vtable or of another function's | `mus_sound_source`, `music_player`, `game_context`, `game_sub_context`, `gol_model_material_table`, `billboard_object`, `pulsing_object`, `cinema_element`, `menu_slider`, `menu_text_scroller`, `ui_title_screen`, `cinema_screen_element` | `-O3` with the source in natural order |
| unused literals | `object_desc` (44 object names), `ui_element` (6 strings), `path` (a vector), `long_name_table` (`""`) | an unused inline function |

### Findings
- `cinema_screen_element` was two objects: `CinemaImage` is `cinema_image` now.
- `D_800B8770` (`object_desc`) was taken for linker junk. It is 0x160 bytes of string literals, too long for padding: object names
  (`goPapr`, `giCoin`, `waBear`, ...) that no code refers to.
- seg3's load address has a row of its own (`addr_80129690`); the string there is a literal of `cinema_element`.

### Tools
- `tools/tu_check.py TU...`: compiles TUs and compares every section with the ROM, relocations applied, in about a second; `-O3` tries the flag.

### Wording the ROM can't confirm
- The inline getters of `PulsingObject::advance`, `GameSubContext::getScoreTotal` and `takeDamage`: needed to pass the `-O3` size limit.
- The unused inline functions: only their literals are known.
- `track_obj_manager`'s `.data` as one object (its values stand at three 16-aligned addresses).
- `long_name_table` stays `-O2`: at `-O3` `addName` is one to three RTL instructions over the limit.

## Second step: `-O3` for the rest
142 of the 189 TUs still built `-O2` match at `-O3` in both versions with nothing but their functions reordered (and the `inline` of
member definitions dropped): the large functions first, in ROM order, then the small ones in reverse ROM order. `O3_SRCS` goes from 144 to 286 TUs
of 333. 15 headers lose `#pragma interface` (and their TUs `#pragma implementation`).

The 47 TUs built `-O2`:
- 25 give the same code at both flags, so the flag can't be told.
- 2 are the SDK's kind of code: `nnsched`, `boot` (not tried).
- 20 don't match by reordering alone: main `cmb_model_part_track_data`, `gol_oriented_entity`, `gol_render_device`, `gdb_vertex_array`, `n64_font_set`,
  `n64_billboard`, `gol_stream`, `sfx_set`, `sfx_handle`; seg2 `directory_stack`, `object_name_table`, `long_name_table`, `pak_save_menu`, `object_table`,
  `gol_bounding_volume`, `gol_image_database`, `gol_skeleton_base`; seg3 `cinema_scene`, `cinema_positional_sound`, `ui_round_results`. Expect a function at the
  size limit (`long_name_table`, `pak_save_menu`, `n64_billboard`: see their notes), or repeated inline helpers that served `-O2`.

Still with `#pragma interface`/`implementation`, which their TUs need: `object_name_table`, `collision_grid`, `collision_grid_link`, `cmb_model_part_track_data`.
The TU notes written before this step may still describe the `-O2` order ("inline tail", "in ROM order").
