# src/main/tu_10CC0 — GolString, wide (u16) strings

## Summary
- Purpose: `GolString` (Lego Racers name, tentative): a view on a u16 string buffer with a
  capacity and a current line (`unk6`..`length`): copy, compare, append, line stepping
  (`func_80010564`/`func_800105E0`), counting lines. Free helpers convert between u8 and u16
  strings, print a number, compare and measure u16 strings.
- Data owned: none. No vtable.
- Ported from paperboy-n64 `src/gol_string.cpp`; paperboy-n64's `func_80010964` (`return 1`) is
  the linker's junk after this TU, not a function.
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_800100C0` | number of lines | matching |
| `func_80010118` / `func_800101A4` | current line to an 8-byte / NUL-terminated u8 string | matching |
| `func_800101F0` | empty | matching |
| `func_800101F8` / `func_80010280` | copy from u16 string / GolString | matching |
| `func_800102FC` / `func_80010374` | equals u16 string / GolString | matching |
| `func_800103F0` / `func_800104B8` | append u16 string / GolString | matching |
| `func_80010564` / `func_800105E0` / `func_80010640` | next line / first line / whole string | matching |
| `func_80010680` / `func_800106BC` | attach to another GolString's buffer / to a buffer with a capacity | matching |
| `func_8001075C` | pointer to character i of the current line | matching |
| `_._9GolString`, `__9GolString` | clear the fields | matching |
| `func_800107C4` | u16 to u8 copy (reads through volatile pointers, as written in the ROM) | matching |
| `func_800107E8` | u8 to u16 string | matching |
| `func_80010814` | decimal number to u16 string | matching |
| `func_8001091C` / `func_80010944` | u16 string equality / length | matching |

## Open questions
- `func_800107C4` never advances `a` and only reads `b`: a bug or a stripped debug copy.
