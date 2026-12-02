# src/main/tu_4D0D0 — Unk_8004C74C, the loaded sound sets

## Summary
- Purpose: `Unk_8004C74C` (0x14 bytes, made by `Unk_8004D350`, tu_4D370, held in its `sets`),
  singleton `D_80076D40`: up to three `Unk_8004C4B0` sound sets (tu_4CD90: a bank and 8-character
  effect names with a flag each). Sizes and names a set's effects (for tu_4ECE0's `.SMB`
  reader), frees the names, finds an effect by name (returns `set << 16 | index`, or -1; for
  tu_4E9C0's `.SPB` reader), loads a set (`new Unk_8004C4B0`, `func_8004C360(name, slot)`),
  unloads all (deleting them, last first).
- Strings: none. Data owned: `.data` `D_80076D40` (defined in the C; 12 bytes of padding after
  it, `pad/main_80076D44`).
- Types: `Unk_8004C74C` (`include/types/unk_8004b74c.h`): every function is a method now (they
  were free functions on `void*`); `Unk_8004D350::unkC` is `sets`, typed.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8004C4D0` | size set `slot` for `count` effects | tu_4ECE0 | matching | |
| `func_8004C4FC` | name effect `i` of set `slot`, with its flag | tu_4ECE0 | matching | |
| `func_8004C530` | free every set's names | `Unk_8004D350::func_8004D1C0` | matching | |
| `func_8004C590` | find an effect by name | tu_4E9C0 | matching | |
| `func_8004C618` | load a set | `Unk_8004D350::func_8004D22C` | matching | |
| `func_8004C67C` | unload and delete every set | `Unk_8004D350::func_8004C770` | matching | |
| `func_8004C714` | activate | `Unk_8004D350::func_8004D24C` | matching | |
| `_._12Unk_8004C74C` | destructor | | matching | |
| `__12Unk_8004C74C` | constructor (asm label) | | matching | |

## Reported to the coordinator
- Renames: `_._12Unk_8004C74C _._12Unk_8004C74C`, `__12Unk_8004C74C __12Unk_8004C74C` (auto).
- Call sites changed to method calls: tu_4D370 (`sets`), tu_4ECE0, tu_4E9C0.
