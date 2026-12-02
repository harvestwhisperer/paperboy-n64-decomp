# src/main/tu_4C630 — positional sound emitters (16 functions, 15 still asm)

## Summary
- Purpose (pass 2 reading, not yet written): a sound emitter object (0x34 bytes): `0x0`
  active, `0x4` sound id, `0x8` u8 restart delay, `0xC`/`0x10` stopped/paused, `0x14` the
  source position (`Vec3f*`), `0x18` the owner (seg2 actor, flags at 0x94), `0x1C` the voice
  (an audio object with its vptr at 0x34; position at 0x14, 16.0f/6400.0f at 0x2C/0x30), `0x20`
  its bank, `0x24` settings, `0x28` the sound key (bank << 16 | index, from
  `Unk_8004C74C::func_8004C590`), `0x2C` volume (fades by 0.9 per frame), `0x30` a serial
  from `D_80076D30`. `func_8004BE54` starts it (`D_80076D40`'s bank lookup), `func_8004BA30`
  updates the voice's position (`D_80128FD8`, the listener?) and restarts it, `func_8004BBE4`
  fades it (`func_8003CEE8`), `func_8004BCE0`/`func_8004BD90` resume/pause, `func_8004BDF8`
  releases it, `func_8004BF3C` sets the voice's 0x4.
- Data owned: `D_80005488` (us only: 1.0f, then junk); `.data` `D_80076D30` (the serial).
- Versions: `D_80005488` exists only in us.
- Source: paperboy-n64 `src/4C630.c` has C only for the empty `func_8004BF54`.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_8004BA30` .. `func_8004BF3C` | see above | asm |
| `func_8004BF54` | empty (`extern "C"`, `tu_4C630.h`) | matching |
| `func_8004BF5C` .. `func_8004C158` | | asm |

## Open questions
- Needs the voice class (vptr at 0x34; W6's audio classes), seg2's `D_80128620`/
  `D_80128FD8`/`func_800F9458` types, and `Unk_8004C74C`'s bank table.
