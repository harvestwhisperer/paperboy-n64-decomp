# src/main/gol_string — GolString, wide (u16) strings

## Summary
- Purpose: `GolString` (Lego Racers name, tentative): a view on a u16 string buffer with a
  capacity and a current line (`unk6`..`length`): copy, compare, append, line stepping
  (`nextLine__9GolString`/`firstLine__9GolString`), counting lines. Free helpers convert between u8 and u16
  strings, print a number, compare and measure u16 strings.
- Data owned: none. No vtable.
- Ported from paperboy-n64 `src/gol_string.cpp`; paperboy-n64's `func_80010964` (`return 1`) is
  the linker's junk after this TU, not a function.
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `countLines__9GolString` | number of lines | matching |
| `copyLineToName8__9GolStringPUc` / `copyLineToAscii__9GolStringPUc` | current line to an 8-byte / NUL-terminated u8 string | matching |
| `func_800101F0` | empty | matching |
| `copyFrom__9GolStringPUs` / `copyFromString__9GolStringP9GolString` | copy from u16 string / GolString | matching |
| `equals__9GolStringPUs` / `equalsString__9GolStringP9GolString` | equals u16 string / GolString | matching |
| `append__9GolStringPUs` / `appendString__9GolStringP9GolString` | append u16 string / GolString | matching |
| `nextLine__9GolString` / `firstLine__9GolString` / `selectAll__9GolString` | next line / first line / whole string | matching |
| `attach__9GolStringP9GolString` / `attachBuffer__9GolStringPUsUs` | attach to another GolString's buffer / to a buffer with a capacity | matching |
| `charAt__9GolStringl` | pointer to character i of the current line | matching |
| `_._9GolString`, `__9GolString` | clear the fields | matching |
| `WStr_ToAscii` | u16 to u8 copy (reads through volatile pointers, as written in the ROM) | matching |
| `WStr_FromAscii` | u8 to u16 string | matching |
| `WStr_FromInt` | decimal number to u16 string | matching |
| `WStr_Equals` / `WStr_Length` | u16 string equality / length | matching |

## Open questions
- `WStr_ToAscii` never advances `a` and only reads `b`: a bug or a stripped debug copy.
