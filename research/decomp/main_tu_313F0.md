# src/main/tu_313F0 — Unk_80002CF8, an RGBA5551 palette (paperboy-n64 `Dunnart`)

## Summary
- Purpose: `GolPaletteBase` implementation storing u16 RGBA5551 entries (`data`, `count`):
  converts to/from RGBA8 (`vfunc1`/`vfunc2` ranges, `vfunc3` one entry), copies another
  palette (`vfunc4`), finds a colour (`vfunc5`), allocates 2^depth entries (`func_80030B88`).
  `func_800308D8` sets its heap id `D_80072C10`.
- Data owned: `.rodata` `""` (literal), `_vt.12Unk_80002CF8`, junk after (`pad/main_80002D48`);
  `.data` `D_80072C10` (heap id, -1), defined in C now that the TU is complete (junk after:
  `pad/main_80072C14`).
- Types: `Unk_80002CF8` in `include/types/unk_80002CF8.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_800307F0` | `vfunc1`: entries → RGBA8 | matching |
| `func_800308B8` | `vfunc8`: count | matching |
| `func_800308C4` | `vfunc7`: count | matching |
| `func_800308D0` | `vfunc6`: 0 | matching |
| `func_800308D8` | static: set the heap id | matching |
| `func_800308E4` | `vfunc5`: index of a colour, or -1 | matching (paperboy-n64's draft replaced by a plain loop) |
| `func_80030960` | `vfunc4`: copy another palette | matching |
| `func_80030A2C` | `vfunc3`: entry → RGBA8 | matching |
| `func_80030AD4` | `vfunc2`: RGBA8 → entries | matching |
| `func_80030B50` | free | matching |
| `func_80030B88` | allocate for a format | matching |
| `_._12Unk_80002CF8` | destructor | matching |
| `__12Unk_80002CF8` | constructor | matching |
| `func_80030CB0` | static: get the heap id | matching |
| `func_80030CC0` | data | matching |
| `func_80030CCC` | data != NULL | matching |
