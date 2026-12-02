# src/main/tu_3DE40 — Unk_80003E38, the libmus music player (paperboy-n64 `StructWWBase`)

## Summary
- Purpose: the game's wrapper around libmus. `vfunc1` loads `genmidi.ptr`/`genmidi.wbk` from
  ROM, sizes the audio heap from the largest free block of heap `D_80074114`, fills a
  `musConfig` and calls `MusInitialize`, then (once) adds a scheduler client and starts the
  audio thread `func_8003D6AC` (waits for retrace/pre-NMI/0x63 messages; `func_8003D778` posts
  0x63 and waits for the next retrace). It keeps two lists: music groups (`Unk_80003EC0`,
  `unk68`) and `Unk_80004100` nodes (`unk6C`), with create/destroy virtuals; `vfunc2` stops all
  music and frees everything.
- Strings: `"genmidi.ptr"`, `"genmidi.wbk"` (libmus pointer and wave banks), `""` (assert).
  They stay `INCLUDE_RODATA` (used by the asm `vfunc1`); the C names `D_80003D9C` for `""`.
- Data owned: `.rodata` the strings, the local copy of `_vt.12Unk_80000AE0` (`D_80003DB0`,
  from `vfunc1`'s file object; stays asm with it), `_vt.12Unk_80003E38` (compiled now);
  `.data` heap ids `D_80074114`, `D_80074120`, the thread flag `D_800740D0`, the two scheduler
  messages `D_800740D4`/`D_800740F4`; `.bss` the thread, its stack and message queues.
- Types: `Unk_80003E38`, `Unk_80004100`(+`_Base`), `Unk_8003C700` in `include/types/audio.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_8003D240` | `vfunc1(channels)`: load banks, `MusInitialize`, start the thread | NON_MATCHING tier 3 (unverified; signature) |
| `func_8003D5AC` | `vfunc2`: stop, free lists and banks | matching |
| `func_8003D6AC` | audio thread | matching |
| `func_8003D76C` | set heap id `D_80074114` | matching |
| `func_8003D778` | sync with the audio thread | matching |
| `func_8003D7B8` | `vfunc13`: update every `Unk_80004100` | matching |
| `func_8003D804` | `vfunc4`: pause all | matching |
| `func_8003D86C` | `vfunc3`: resume all | matching |
| `func_8003D8D8` | `vfunc10`: release a handle | matching |
| `func_8003D938` | `vfunc9`: new `Unk_8003C700` | matching |
| `func_8003D99C` | `vfunc8(node)`: unlink and delete an `Unk_80004100` | asm (the class declares `vfunc8()` without the parameter) |
| `func_8003DA38` | `vfunc7`: new `Unk_80004100`, push on `unk6C` | matching |
| `func_8003DAB8` | `vfunc6(group)`: unlink and delete a music group | NON_MATCHING tier 2 (block placement) |
| `func_8003DB54` | `vfunc5`: new music group, push on `unk68` | matching |
| `func_8003DBD4` | clears the fields | matching |
| `_._12Unk_80003E38` | destructor (`vfunc2`) | matching (was asm in paperboy-n64) |
| `__12Unk_80003E38` | constructor | matching |
| `func_8003DCA4` | local copy of `Unk_80000AE0`'s destructor (with `vfunc1`) | asm |
| `func_8003DCC0` | `unk70` (paused) | matching |
| `func_8003DCCC` | channel count | matching |
| `func_8003DCD8` | set the scheduler | matching |

## Reported to the coordinator
- `Unk_80003BF8::vfunc1`/`Unk_80003E38::vfunc1` take an `s32` channel count and return `s32`
  (`func_80009350` passes its argument through); `vfunc8` takes an `Unk_80004100*`.
- `_._12Unk_80004100` is `_._12Unk_80004100` (slot 12 of `_vt.12Unk_80004100`, in-charge destructor).
