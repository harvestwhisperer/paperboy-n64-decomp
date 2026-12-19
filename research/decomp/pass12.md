# Phase 10, pass 12: the tiled surfaces

`tiled_surface` and `tiled_surface_methods` are one TU built `-O3`, as `gol_font_base` was (pass 11). Merged, it
matches whole in both versions (46 functions, `.rodata`, `.data`, vtable).

- 472 -> 468 drafts, 5,067 -> 5,071 matched functions; 201 of 326 game TUs fully matched (one TU fewer).
- Joined in reverse ROM order and compiled `-O3`, all functions came out in the ROM's order at once, the static
  pair included; only the two grid functions still differed, in registers.
- `roundUpPow2` and `pickTileSize` belong after the grid functions, which call them; before them they are inlined.
- `computeGridPow2`: the search for the closest size reuses the variables of the loops before it.
- `computeGrid`: `if (square && pow2) ... else if (!pow2)` for both the widths and the heights; either alone
  leaves the two registers swapped.
- The compiled `.data` ends 12 bytes before the next object: linker padding, `pad/main_80070AE4`.

The shapes are in the pattern log (`docs/compiler.md`), the TU's notes in `main_tiled_surface.md`.

## Next targets
- `game_main`: the last of the four `-O3` TUs. `Game_InitHeaps` is 18 instructions off (1 with registers
  ignored); its static pair needs only the flag.
- 40 drafts have the ROM's instructions and the same references already (`nm_rank.py`: `diff` 0). They wait for a
  vtable or a literal's place, or for a neighbour that shares a literal (reasons in
  `research/nonmatching/tiers.csv`). Those of one TU come together: `n64_platform`, `controller_pak_menu`,
  `level_sign`, `n64_skeleton`, `movie_event`.
- Then the drafts whose references differ from the ROM's: the table in `pass11.md` is unchanged.
