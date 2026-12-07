# src/main/tu_41770 — Unk_80004458, a ring buffer of 16-byte entries

## Summary
- Purpose: `Unk_80004458`, a fixed-capacity FIFO of `{s32, s32, s32, u8, u8}` entries:
  `vfunc5(capacity)` allocates the buffer from heap `D_80076170` (`tu_7FE0` sets it), the three
  push slots append at the tail (setting none, one or both flag bytes), `func_80040E20` pops the
  oldest, `func_80040DDC` takes back the newest. Its users are seg2 (`tu_9CA70` constructs and
  sizes it; `tu_9CD20`, `tu_9E2B0`, `tu_9E530` push and pop): an event or command queue of the
  game code; which one is open.
- Strings: `""` (`__assert`).
- Data owned: `.rodata` `""` (literal), `_vt.12Unk_80004458` (compiled). `.data` `D_80076170`
  (heap id, `-1`; asm while `func_80040DDC` is a draft).
- Types: `Unk_80004458`, `Unk_80004458_Base` (only places the vptr before the data; its three
  slots are the pushes), `Unk_80004458_Entry` in `include/types/util/unk_80004458.h`.
- Versions: identical.
- Emission: all ordinary; the vtable (key function `vfunc1`) comes after the `""`.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80040B70` | reset head, tail, count | seg2 (4 TUs), here | matching | |
| `onRepeat__12Unk_80004458P11InputDevicell` | `vfunc3`: push, both flags set | vtable | matching | |
| `onReleased__12Unk_80004458P11InputDevicell` | `vfunc2`: push | vtable | matching | |
| `onPressed__12Unk_80004458P11InputDevicell` | `vfunc1`: push, flag 0xC set | vtable | matching | |
| `func_80040D4C` | push, no flags (non-virtual) | | matching | |
| `func_80040DDC` | take back the newest entry | | NON_MATCHING tier 1 | |
| `func_80040E20` | pop the oldest entry | seg2 (3 TUs) | matching | |
| `func_80040E90` | `vfunc6`: free the buffer | vtable, destructor, `tu_9CA70` | matching | |
| `func_80040EE8` | `vfunc5`: allocate `capacity` entries | vtable, `tu_9CA70` | matching | |
| `func_80040F9C` | init (the constructor's body) | constructor | matching | |
| `_._12Unk_80004458`, `__12Unk_80004458` | destructor, constructor | `tu_9CA70` | matching | |
| `func_80041050`, `func_800410A0` | previous / next index | | matching | |
| `func_80041068` | set the heap id (unused: `tu_7FE0` writes `D_80076170` directly) | | matching | |
| `func_80041074`, `func_80041088`, `func_80041094` | full, empty, allocated | | matching | |

## Open questions
- `func_80040DDC`/`func_80041050` wrap a negative index to `capacity`, not `capacity - 1`
  (one past the end): a bug if the tail is ever at 0 when taking back (docs/game_bugs.md
  candidate, unconfirmed in use).
