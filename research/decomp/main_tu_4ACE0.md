# src/main/tu_4ACE0 — loader of named lists into D_80127950's table

## Summary
- Purpose: one function, called by seg2's `func_800DA720` with a path: parses a binary token
  file (`GolBinParser`) of named lists. Token 0x27 opens a counted block of `{ 0x28 list }`
  items; a bare 0x28 is one list. A list is an 8-character name, an entry count, then per entry
  a kind (0x101..0x106) and operands: a value and a key token (0x31..0x3C -> 1..11, 0); kind
  0x103 a key, a value and a byte. Lists are created in `D_80127950`'s table
  (`func_800DA770`) and filled through `func_800D9F18`.
- Strings: none. `.rodata`: three jump tables (`jtbl_80005390`, `jtbl_800053B0`,
  `jtbl_800053E0`), still asm.
- Types: new `Unk_800DA074` (the list, constructor `__12Unk_800DA074`) and `Unk_800D9EF4` (its
  0x14-byte entry, constructor `__12Unk_800D9EF4`), `include/types/unk_800da074.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8004A0E0` | loads the lists file | `func_800DA720` | NON_MATCHING tier 3 | |

## Open questions
- The bare 0x28 path jumps into the block loop's body (it shares the list code and the
  `}` checks), written as a `case 0x28:` label inside the `for`. The key switches are written
  as a mapping; the ROM has two jump tables (the second also takes 0x3B).
- What the lists are (kinds 0x101..0x106 with keys 1..11): the seg2 owner of `D_80127950`
  (`tu_9FDA0`/`tu_A2470`) should tell.

## Reported to the coordinator
- Declarations added to other TUs' headers: `func_800DA770`, `func_800DA588`, `func_800DA5A4`
  (`src/seg2/tu_A2470.h`), new `src/seg2/tu_A1D70.h` with `func_800D9F18`.
