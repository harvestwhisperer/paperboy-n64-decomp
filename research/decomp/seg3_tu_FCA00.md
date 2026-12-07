# src/seg3/tu_FCA00 — the particle emitter and the `.emb` set's slot

## Summary
- Purpose: `Unk_80134CFC` (0x188 bytes, no vtable; named after its constructor), an emitter that
  runs an emitter description (`Unk_80135CAC`, tu_FDB30) on an embedded particle system
  (seg2's `Unk_8012480C`, tu_EAD50): every `interval` ms, if a byte of the random table
  (`D_8006ADE0`) is at least the description's `chance`, it spawns a particle at `pos` with a
  random spawn velocity turned by `basis` plus `vel`; it ends after the description's
  `duration`. Also `Unk_80134D5C` (8 bytes), the `.emb` set's slot that holds a running
  emitter (`flags` bit 0: in use).
- Strings: none. Data owned: `.rodata` 1000.0f, 1.0f (compiled), then linker padding
  `pad/seg3_80129E08`.
- Types: `include/types/unk_80134CFC.h` (`Unk_80134CFC`, `Unk_80134D5C`).
- Versions: none.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_801346D0` | orients the emitter: forward, side, up from two vectors | FD0A0 | matching | |
| `func_80134834` | starts a description: particle look, acceleration, timers | FD0A0 | matching | |
| `func_80134910` | update(dt): duration, spawns, moves the particles | FD0A0 | NON_MATCHING tier 1 (one register) | |
| `func_80134AD0` | draws the particles | FD0A0 | matching | |
| `func_80134AEC` | empty (gets the device) | FD0A0 | matching | |
| `func_80134AF4` | ends: the particles finish (`func_80124348`), unlinks | FD0A0 | matching | |
| `func_80134B24` | stops at once (`func_801242E8`), unlinks | FD0A0 | matching | |
| `func_80134B54` | sets `vel` from a per-second vector (x1000) | — | matching | |
| `func_80134B88` | gets `pos` | — | matching | |
| `func_80134BA4` | sets `pos` | FD0A0, FA220 | matching | |
| `func_80134BC0` | gets `basis` | — | matching | |
| `func_80134C0C` | sets the particle system up (12, 16 particles) on the platform | FD0A0 | matching | |
| `func_80134C34` | resets (identity basis) | constructor | matching | |
| `func_80134C90` | resets (calls the above) | destructor | matching | |
| `func_80134CAC` | destructor | FD0A0 (`delete[]`) | parked: matches; needs `_._12Unk_80134CFC` | |
| `func_80134CFC` | constructor | FD0A0 (`new[]`) | parked: matches; needs `__12Unk_80134CFC` | |
| `func_80134D30` | slot destructor | FD0A0 | parked: matches; needs `_._12Unk_80134D5C` | |
| `func_80134D5C` | slot constructor | FD0A0 | parked: matches; needs `__12Unk_80134D5C` | |

TU boundary: 80134D30/80134D5C (the slot's constructor and destructor) end this TU's `.text`;
the slot class is used only by tu_FD0A0, but nothing marks a cut before them.

## Reported to the coordinator
- Renames: `func_80134CAC -> _._12Unk_80134CFC`, `func_80134CFC -> __12Unk_80134CFC`,
  `func_80134D30 -> _._12Unk_80134D5C`, `func_80134D5C -> __12Unk_80134D5C` (auto).
- `Unk_8012480C::func_80123340(Unk_80123340* factory, s32 arg2, ...)`: the caller passes the
  platform (`Unk_80003278*`, as tu_F5C80 and tu_E3450 do) and a `GolRenderDevice*` for arg2
  (its body casts it so); `func_80124614(s32 c4, ...)`: c4 is a frame pointer
  (`Unk_80135CAC_Frame*`).
