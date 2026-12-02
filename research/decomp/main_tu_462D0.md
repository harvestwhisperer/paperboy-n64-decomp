# src/main/tu_462D0 — Unk_800048D0, the Controller Pak file-system base

## Summary
- Purpose: `Unk_800048D0` (paperboy-n64's `Sentry`): an abstract file-system front end with a
  state code (`state`, 0x0) and an error flag (0x4). Four virtuals return 6 (unsupported); the
  rest are pure. The state setters (`setMode12`…`setMode19`) store the codes that
  `Unk_800051A0` (`tu_4A000`) maps from libultra's `PFS_ERR_*` results.
- Data owned: `.rodata` `_vt.12Unk_800048D0`.
- Types: `Unk_800048D0`, `FileInfo` in `include/types/unk_800048D0.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800456D0` | `vfunc6`: returns 6 | vtable | matching | |
| `func_800456D8` | `vfunc9`: returns 6 | vtable | matching | |
| `func_800456E0` | `vfunc8`: returns 6 | vtable | matching | |
| `func_800456E8` | `vfunc7`: returns 6 | vtable | matching | |
| `_._12Unk_800048D0` | destructor | | matching | |
| `__12Unk_800048D0` | constructor: clears state and flag | `Unk_800051A0` | matching | |
| `clearFlag__12Unk_800048D0`…`reset__12Unk_800048D0` | flag/state accessors and setters | | matching | |
