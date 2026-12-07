# src/seg2/tu_AC440 — Controller Pak saving and loading for the menus

## Summary
- Purpose: `Unk_800E69AC` (0xC24 bytes, constructor `__12Unk_800E69AC`, one instance
  `D_80127954`, `GameSubContext::unkA0`): drives the save/load screens. It makes the Controller
  Pak manager (`Unk_800B7128`, an `Unk_800050C0` that adds nothing; company 0x3544, game
  "NYPE"), finds the first controller port with a controller (inline `firstPort`), checks the
  pak (`pakReady`: the device's `pakInit`, then the file system's state), and writes or reads
  the 0xC00-byte save file "PBOY.1" through a local `Unk_800B7090` (an `Unk_80005020` that adds
  nothing). `func_800E4184` maps a screen's result code to the next action/screen; the others
  pick the screen that reports what happened (`Unk_800B6950::func_800DE8F4(n)`).
- Strings: "NULL" (`D_800B6F50`, a header inline's literal), "PBOY.1", "MCLG", "M2LG", "SGF0",
  "LV1", "LGF1", "Paperboy"/"SGB4" (`func_800E5044`'s save header).
- Data owned: `.rodata` the strings, `jtbl_800B6F78` (`func_800E4184`), `jtbl_800B7078`
  (`func_800E605C`), the local vtable copies `D_800B7090` (`_vt.12Unk_800B7090`) and
  `D_800B7128` (`_vt.12Unk_800B7128`); `.data` `D_80128490` (the poll timer).
- Types: `Unk_800E69AC`, `Unk_800E69AC_Save` (`include/types/game.h`), `Unk_800B7090`,
  `Unk_800B7128` (`include/types/unk_800B7090.h`, `unk_800B7128.h`).
- Versions: identical code.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_800E4060` | delete the save file first (modes 4/5) | NON_MATCHING tier 2 |
| `func_800E4184` | handle a screen's result code | NON_MATCHING tier 3 |
| `func_800E45B0` | pak has files but no readable save | NON_MATCHING tier 2 |
| `func_800E46D0` | pak too full (free pages < 12 or 16 files) | NON_MATCHING tier 2 |
| `func_800E47AC` | pak swapped (status 10) | NON_MATCHING tier 2 |
| `func_800E4898` | open the screen that starts the mode | NON_MATCHING tier 2 |
| `func_800E4A34` | load the game, go to "LV1" | NON_MATCHING tier 2 |
| `func_800E4BD4`, `func_800E4DF8` | save the game (modes 5, 4) | NON_MATCHING tier 2 |
| `func_800E5044` | build the save image (404 insns) | asm |
| `func_800E5684` | apply a loaded save image (325 insns) | asm |
| `func_800E5B98` | touch the pak, return 1 | NON_MATCHING tier 1 |
| `func_800E5BB8`, `func_800E5CE8`, `func_800E5F1C` | check the pak before mode 1 / 2-3 / 5 | NON_MATCHING tier 2 |
| `func_800E605C` | while busy, poll the pak every 500 ms, restart on a change | NON_MATCHING tier 2 |
| `func_800E623C` | re-read the first pak | matching |
| `func_800E6330` | re-read it and remember its status | NON_MATCHING tier 2 |
| `func_800E641C` | the first controller's pak file system | matching |
| `func_800E64A8` | the first controller's port | matching |
| `func_800E6510` | `osTvType == OS_TV_PAL` | matching |
| `func_800E6520` | room for the save file (13 pages) | NON_MATCHING tier 1 |
| `func_800E65C4` | read the save file; whether its magic is 12345 | NON_MATCHING tier 2 |
| `func_800E6750` | `pakReady` | NON_MATCHING tier 2 |
| `func_800E67E4`, `func_800E6830` | unkC1C flag | matching |
| `func_800E686C` | shut down and delete the pak manager | matching |
| `func_800E68C4` | make the pak manager, reset the state | NON_MATCHING tier 1 (matches; layout) |
| `func_800E6964` | set the screen to return to | matching |
| `_._12Unk_800E69AC`, `__12Unk_800E69AC` | destructor, constructor | matching |
| `func_800E69BC`, `func_800E69D8` | local copies of `_._12Unk_800B7090`, `_._12Unk_800B7128` | asm (compiler-made) |

## Open questions
- Whole-TU matching: once the users of the local classes match, the compiler emits both local
  vtables and implicit destructors; `D_800B7090`/`D_800B7128` and `func_800E69BC`/`func_800E69D8`
  then become scope `static` "local copy" rows.
- The save image layout (`func_800E5044`/`func_800E5684`): options, high scores and route
  progress; `Unk_800E69AC_Save` only has the magic so far.

## Reported to the coordinator
- `Unk_801274A0` needs s32 fields at 0xA4 and 0xA8 (`func_800E4A34` writes them through a raw
  offset until then).
- `Unk_800051A0::vfunc3`/`Unk_800048D0::vfunc3` return `s32` (the state, or `vfunc2()` when it
  is 0; `func_800E4898` tests the result); tu_4A000's inline definition changed to match (still
  matching).
- `Unk_800D5E54`: declared `s32 func_800D5D3C()`.
