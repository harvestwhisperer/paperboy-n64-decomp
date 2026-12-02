# src/main/tu_4C370 — Unk_8004BA10, the music player

## Summary
- Purpose: `Unk_8004BA10`, the singleton `D_80076D20` (its constructor registers it, its
  destructor clears it): starts a track through the audio system (`D_8006AB20`'s
  `func_80009270` returns the track's `Unk_80004028`), sets its volume from the settings
  (`D_801274A0->musicVolume`, 0..150), stops it, and keeps flags 0x01..0x08 (each set flag
  speeds the music up: tempo (10 + 2n)% of 0x500, applied by `func_8004B770` when 0x20 marks a
  change). seg2 and `tu_8EB0` drive it; `Unk_8004B74C` (tu_4C060) owns it.
- Strings: `"GAMEDATA"` (`D_80005440`, `func_8004B928`'s `setCurrentDir`): an
  `INCLUDE_RODATA` stub, because the ROM places it before `func_8004B898`'s float literal
  (150.0f) and the compiler emits it at its use, after that literal.
- Data owned: `.data` `D_80076D20` (asm while the stub remains).
- Types: `Unk_8004BA10` (`include/types/unk_8004b74c.h`); `Unk_80004028`/`Unk_80003BA0`
  `vfunc9` takes `u16` (both the caller and the callee mask it), `Unk_80000830::func_80009270`
  returns the track (`tu_9E10`'s definition follows), `Unk_801274A0::musicVolume` (+1).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8004B770` | applies a pending tempo change (`vfunc5` playing, `vfunc9` tempo) | `func_8004B63C` | matching | |
| `func_8004B848` | clears a flag (free function on `D_80076D20`, as `tu_8EB0` calls it) | `tu_8EB0` | matching | |
| `func_8004B878` | sets a flag | `tu_8EB0` | matching | |
| `func_8004B898` | sets the volume (`vfunc6(volume / 150.0f)`) | `func_8004B928`, seg2 | matching | |
| `func_8004B8E4` | stops the music (`vfunc2`) | seg2 | matching | |
| `func_8004B928` | starts a track (`vfunc1(loop)`), sets its volume, back to GAMEDATA | seg2 | matching | |
| `func_8004B9CC`, `func_8004B9D8` | reset / activate | `tu_4C060` | matching | |
| `_._12Unk_8004BA10` | destructor | | matching | |
| `__12Unk_8004BA10` | constructor (asm label) | | matching | |

## Open questions
- The flags 0x01..0x08 were read as volume reductions; `func_8004B770` uses them for the tempo
  (`vfunc9` is `MusHandleSetTempo`), so they speed the music up.

## Reported to the coordinator
- Renames: `_._12Unk_8004BA10 _._12Unk_8004BA10`, `__12Unk_8004BA10 __12Unk_8004BA10` (auto).
- Tool: modern-asn64 puts a `li.s` literal into `.rodata` at its function; the ROM has a later
  function's string first (here). If real ASN64 flushes its float pool later (at a section
  switch?), the stub could go; worth checking against other TUs.
