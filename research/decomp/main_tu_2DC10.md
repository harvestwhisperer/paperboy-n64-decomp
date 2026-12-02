# src/main/tu_2DC10 — Unk_80002A78, a tiled image drawn with texture rectangles

## Summary
- Purpose: `Unk_80002A78` (`include/types/surface/tiled_surface.h`), the `TiledSurface`
  (tu_1AA60) whose tiles are `Unk_800037A8` paletted textures (`tiles` at 0x50,
  `rowCount * colCount` of them, `new Unk_800037A8[n]` with the class's implicit inline
  constructor; heap `D_80072BE0`). The big `func_8002D010` draws the image (or a source
  rectangle of it; `func_8002DBF8` passes the whole image) into the device's display list as
  texture rectangles, like `Unk_80002A08::vfunc4`-`vfunc7` (`tu_2D1C0`): reserve, TLUT load,
  `func_80033528`, `Unk_8002BD80::func_8002BC14`; float literals 1.0, 1024, 4, 32.
- Vtable `_vt.12Unk_80002A78` (slots): 1 `func_8002DE34` allocate the tile widths (`tileWidths`, one
  per row), 2 `func_8002DDD0` the heights (one per column), 3 `func_8002DCD0` the tiles, 4
  `func_8002DC40(row, col, format)` set up tile (row, col) at its size (`vfunc14` with the
  device), 5 base `func_80019E60`, 6 destructor `_._12Unk_80002A78`, 7 `func_8002DE98` free all
  then the base's slot 7, 8 `func_8002DBC8(row, col)` tile (row, col).
- Data: `.rodata` `""` (`D_80002A60`, stub), `func_8002D010`'s floats, the vtable (stub);
  `.data` `D_80072BE0` (-1; `func_8002DBBC` sets it).
- Callers: `tu_318E0` (`func_8002DBF8`, `func_8002D010`); the constructor from `tu_2EBF0`'s
  `new Unk_80002A78[count]` and `tu_39890`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `func_8002D010` | draw a source rectangle into a destination | asm (0xBAC bytes, not drafted) | |
| `func_8002DBBC` | set the heap id | matching | |
| `func_8002DBC8` | `vfunc8`: tile (row, col) | matching | |
| `func_8002DBF8` | draw the whole image | matching | |
| `func_8002DC40` | `vfunc4`: set up a tile | matching | |
| `func_8002DCD0` | `vfunc3`: allocate the tiles | matching | |
| `func_8002DDD0` | `vfunc2`: allocate the heights | matching | |
| `func_8002DE34` | `vfunc1`: allocate the widths | NON_MATCHING tier 1 (matches; as the key function it emits the vtable) | |
| `func_8002DE98` | `vfunc7`: free all, reset the base | matching | |
| `_._12Unk_80002A78` | destructor | NON_MATCHING tier 1 (matches as `_._12Unk_80002A78`) | `_._12Unk_80002A78` |
| `__12Unk_80002A78` | constructor (asm label) | NON_MATCHING tier 1 (needs the vtable's name) | `__12Unk_80002A78` |

## Open questions
- The `vfunc4` call passes the tile size through `tileDims` (an inline copy of
  `TiledSurface::func_8001AF94`, as tu_12480/tu_27D10 have): the ROM keeps `w`/`h` in the frame.

## Reported to the coordinator
- Renames: `_vt.12Unk_80002A78 _vt.12Unk_80002A78`, `_._12Unk_80002A78 _._12Unk_80002A78`,
  `__12Unk_80002A78 __12Unk_80002A78` (auto). Then `vfunc1`, the destructor and the constructor
  compile and the vtable stub goes.
