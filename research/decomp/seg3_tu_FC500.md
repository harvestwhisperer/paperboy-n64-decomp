# src/seg3/tu_FC500 — the fade pool

## Summary
- Purpose: `Unk_801346BC` (no vtable; named by its constructor), an array of screen fades
  (`Unk_8013419C`, tu_FC110) allocated on the module's heap. The cinema player (tu_F5C80) owns
  one: it sizes it (`func_801341D0`), updates and draws it every frame and stops all fades;
  fade elements (`Unk_80129D60`, tu_FB9B0) start and stop single fades.
- Strings: `""` (`__assert`), followed by linker junk (`RODATA_JUNK`, then `pad/seg3_80129DF4`).
- Data owned: `D_801481C0`, the module's heap id (-1; set by `func_8013432C` from the seg3
  loader), followed by linker junk. It stays asm while the constructor and destructor do.
- Types: `include/types/unk_801346BC.h`.
- Versions: none (pal's junk bytes differ).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_801341D0` | init(count): drops the old fades, `new[]`s `count` on the heap, asserts | F5C80 | matching | |
| `func_8013432C` | sets the heap id | tu_885D0 (seg3 loader) | matching | |
| `func_80134338` | stops every running fade | F5C80 | matching | |
| `func_801343A8` | draws every running fade | F5C80 | matching | |
| `func_80134428` | updates every running fade | F5C80 | matching | |
| `func_801344A8` | whether any fade runs | — | matching | |
| `func_801344F0` | stops one fade if it runs | FB9B0 | matching | |
| `func_80134520` | starts a fade in the first free slot (NULL if none) | FB9B0 | matching | |
| `func_801345B8` | releases the fades (`delete[]`) | destructor | matching | |
| `func_80134678` | destructor | F5C80 | parked: matches; needs `_._12Unk_801346BC` | |
| `func_801346BC` | constructor | F5C80 | parked: matches; needs `__12Unk_801346BC` | |

Loops over the fades take the element as `(T*)(i * sizeof(T) + (u32)fades)` through a
`static inline` accessor, which gives the ROM's unrotated loops and offset-first `addu`.

## Reported to the coordinator
- Renames: `func_80134678 -> _._12Unk_801346BC`, `func_801346BC -> __12Unk_801346BC` (auto).
