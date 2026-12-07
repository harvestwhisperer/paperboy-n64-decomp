# src/seg3/tu_FD0A0 — the `.emb` particle-effect set

## Summary
- Purpose: `Unk_80129ED0` (vtable `_vt.12Unk_80129ED0`), a `GolNameTable` of named emitter
  descriptions (`Unk_80135CAC`, tu_FDB30) read from an `.emb` file (binary `GolBinParser` or
  text `Unk_80129E20`), plus a pool of emitters (`Unk_80134CFC`, tu_FCA00) on particle systems
  and 100 slots (`Unk_80134D5C`). `func_80135090` starts a named effect on a free emitter, else
  takes the one whose description has the lowest priority (if below the new one's); an effect
  with duration -1 runs until stopped and is handed back as its slot (`func_801354FC` ends it,
  `func_80135540` stops it). The cinema player (tu_F5C80) owns several sets and updates/draws
  them; tu_FA220 starts and stops effects.
- Strings: `""` (asserts), ".emb" (`D_80129E10`, stub while `func_80134D70` is parked).
- Data owned: `.rodata` `D_80129E10` (strings), `D_80129E20` (local copy of the text parser's
  vtable), `_vt.12Unk_80129ED0` (this class's vtable), all stubs; `.data` heap id `D_801481D0` (setter
  `func_80135300`, not among the seg3 loader's six; asm while the TU has stubs).
- Types: `include/types/unk_80129ED0.h` (`Unk_80129ED0`); `Unk_80129E20` added to
  `include/types/unk_800400C0.h` (a leaf of `Unk_800400C0` like the others there).
- Versions: none.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80134D70` | loads: `count` emitters, the `.emb` descriptions, sets the particle systems up | F5C80 | parked tier 1: matches; compiled it emits the parser's local vtable after `_vt.12Unk_80129ED0` | |
| `func_80135090` | starts a named effect (pos, forward, up optional); the slot for a looping one | FA220 | NON_MATCHING tier 2 | |
| `func_80135300` | sets the heap id | none | matching | |
| `func_8013530C` | draws the running emitters | F5C80 | matching | |
| `func_8013538C` | the running emitters' empty `func_80134AEC` | F5C80 | matching | |
| `func_8013540C` | updates the running emitters | F5C80 | matching | |
| `func_8013548C` | stops every running emitter | — | matching | |
| `func_801354FC` | ends a slot's effect, frees the slot | — | matching | |
| `func_80135540` | stops a slot's effect, frees the slot | FA220 | matching | |
| `func_80135584` | whether a description is named so | — | matching | |
| `func_801355A4` | emitter `index` | — | matching | |
| `func_801355C4` | vfunc3: frees descriptions and emitters | vtable, destructor | parked tier 1: matches; `delete[]` needs the element classes' destructor names | |
| `_._12Unk_80129ED0` | destructor | — | parked: matches; needs `_._12Unk_80129ED0` | |
| `__12Unk_80129ED0` | constructor | F5C80 | matching (asm label) | |
| `func_801357B0` | the compiler's local destructor of `Unk_80129E20` | `D_80129E20` | asm | `func_801357B0` (local) |
| `func_801357CC` | heap id getter (static) | — | matching | |
| `func_801357DC` | whether descriptions are loaded | — | matching | |
| `func_801357E8` | emitter count | — | matching | |
| `func_801357F4` | description count | — | matching | |

TU-boundary evidence: the review's cut at `func_80135800` holds; this TU ends with the inline
tail 801357B0..801357F4 (the parser's local destructor, then four one-line accessors).

## Reported to the coordinator
- Renames: `_._12Unk_80129ED0 -> _._12Unk_80129ED0`, `__12Unk_80129ED0 -> __12Unk_80129ED0`,
  `_vt.12Unk_80129ED0 -> _vt.12Unk_80129ED0`, `D_80129E20 -> D_80129E20` (local copy),
  `func_801357B0 -> func_801357B0` (auto).
- Worker A's stand-in `include/types/unk_80129ED0.h` (master) differs: `func_8013538C` takes a
  `GolRenderDevice*` (same here), `func_80134D70(s32 mode, Unk_80003278*, GolRenderDevice*,
  Unk_8012D0D0*, const char*, s32)`: the first argument is the emitter count (here `u32 count`).
