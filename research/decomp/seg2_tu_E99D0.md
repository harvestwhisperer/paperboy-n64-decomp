# src/seg2/tu_E99D0 — Unk_801216E4, a named material and a value

## Summary
- Purpose: `Unk_801216E4`, an 8-byte pair: a `GolMaterial*` looked up by name in the render
  device's material list (`GolRenderDevice::func_800264FC`) and a number. seg3's
  `func_80147864` (`tu_10FA40`) reads an array of them from a file: `new[]` with this
  constructor, then `func_801215FC(device, name, readInt())` per entry.
- Strings: `"Unable to find named material: "` (copied into a local buffer, the name appended,
  then `__assert("")`: the message is built but never passed), `""`.
- Data owned: `.rodata` the two strings (`D_800BCF40`, `D_800BCF60`), the rest of the word after
  `""` (`RODATA_JUNK`, differs in pal), then junk (`pad/seg2_800BCF64`).
- Types: `Unk_801216E4` in `include/types/unk_801216E4.h` (no vtable: named after its
  constructor).
- Versions: identical code; the junk after `""` differs.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_801215F0` | clears both fields | | matching | |
| `func_801215FC` | looks the material up by name (asserts when missing), stores the value | seg3 `func_80147864` | matching | |
| `__12Unk_801216E4` | constructor | seg3 `func_80147864` (`new[]`) | matching | `__12Unk_801216E4` |

## Reported to the coordinator
- Rename: `__12Unk_801216E4 -> __12Unk_801216E4` (auto; constructor: returns `this`, run by
  `__builtin_vec_new`'s loop in `func_80147864`). The C++ keeps the atlas name through an asm
  label until then.
