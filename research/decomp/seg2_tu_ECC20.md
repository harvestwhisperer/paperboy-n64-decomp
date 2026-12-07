# src/seg2/tu_ECC20 — Unk_800BD420, the skeleton database (.sdb)

## Summary
- Purpose: `Unk_800BD420`, a `GolNameTable` of named transforms (`GolTransform`, owned by the
  subclass: `vfunc4` allocates `unk10` of them, `vfunc7` returns one) linked into a hierarchy.
  `vfunc5` reads it from a text or binary (`.sdb`) file: token 0x27 blocks (`func_80124B08`),
  each an array of transforms with a name and a brace block (0x28 → position, `vfunc18`;
  0x29 → a quaternion, `vfunc12`; 0x2A → the parent's name, `addChild`). `vfunc6` copies
  another database (names, hierarchy, `vfunc19` per transform); `func_80124D58` mirrors it in y;
  `func_80124E90`/`func_80124F2C` carry a point from a transform up through its parents
  (`GolTransformBase::vfunc4` / `vfunc2` per level). `unkC` is a counter (`func_8012514C`
  increments it, skipping -1). Its one subclass is `Unk_80003140` (`tu_38440`, M2's: the
  skeleton with `GolTransform` nodes and RSP matrices).
- Strings: `""` (assert after a failed `new`), `".sdb"`.
- Data owned: `.rodata` the strings, the compiler's local copy of `_vt.12Unk_80001910` (atlas
  `_vt.12Unk_800BD370`), `_vt.12Unk_800BD420`, then junk (`pad/seg2_800BD488`, `"GENIUS"`).
- Types: `Unk_800BD420` in `include/types/scene/unk_80003140.h` (M2's header; the class is
  S1's): `vfunc5(const char*, s32)`, `vfunc6(Unk_800BD420*)` and the non-virtual methods added.
- Versions: identical.
- Emission: the accessors after the constructor are `inline`, defined (reverse ROM order) before
  the parser headers are included, so the compiler's `_._12Unk_80001910` comes first.
- Not `Unk_80024F30`: it has no device or list link (0xC is the counter, 0x10 the count), and
  is not in a render-device list.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80124840` | `vfunc5`: read from a file | vtable | matching | |
| `func_801249BC` | `vfunc6`: copy another database | vtable | matching | |
| `func_80124B08` | read one 0x27 block | `vfunc5` | matching | |
| `func_80124D58` | mirror every transform in y | seg3 `func_8014669C` | matching | |
| `func_80124E68`…`func_80124E88` | `vfunc12`…`vfunc8`: empty / return 0 | vtable | matching | |
| `func_80124E90`, `func_80124F2C` | a point from transform `index` to the root (two transform kinds) | seg3 `func_8012D2A4`, `func_8012D3C8` | matching | |
| `func_80124FC8` | `vfunc3`: empty the table | vtable, destructor, `Unk_80003140::vfunc3` | matching | |
| `func_80124FF4` | `vfunc2`: resize (`vfunc3`, `init`, `vfunc4`) | vtable | matching | |
| `_._12Unk_800BD420`, `__12Unk_800BD420` | destructor, constructor | `Unk_80003140` | matching | |
| `_._12Unk_800BD370` | local copy of `Unk_80001910`'s implicit destructor | local vtable | matching | (static) |
| `func_80125104`…`func_80125170` | accessors: `unk14`, count, find by name, any, next counter value, counter | | matching | |

## Reported to the coordinator
- `_vt.12Unk_800BD370` and `_._12Unk_800BD370` are not a class (paperboy-n64's Cockatiel): they
  are the compiler's local `_vt.12Unk_80001910` / `_._12Unk_80001910` (scope `static` now).
  Rename back to placeholders (`_vt.12Unk_800BD370`, `_._12Unk_800BD370`) or leave as is.
- `Unk_800BD420::vfunc5()` → `vfunc5(const char* path, s32 binary)`, `vfunc6()` →
  `vfunc6(Unk_800BD420* src)` (their bodies); no other callers.
