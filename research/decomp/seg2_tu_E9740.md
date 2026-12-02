# src/seg2/tu_E9740 — Unk_800BCEE0 (an image-file writer base) and a colour class

## Summary
- Purpose: `Unk_800BCEE0`, a `GolImgFile` whose `vfunc3` opens the named file for writing
  (`GolStream::open(path, 5, 0x1000)`; the base opens with 2, 0x2000 and reads the header),
  appending the extension `vfunc5` gives when the name has no dot, and keeps the path
  (`0x5B0`); `vfunc4` frees the path and closes the file. It makes `vfunc5` pure again and adds a
  pure `vfunc10`: an abstract writer. No subclass or constructor call is in the ROM.
  Then `Unk_801215CC`, a 4-byte RGBA colour class with a constructor (opaque white) and a
  by-value setter, used by seg3 (`tu_108B60`, `tu_10B520`, `tu_10F9E0`, `tu_108580`).
- Strings: `""` (assert), `"\nFile: "` (open-error message: `errorMessage(err)`, this, the path).
- Data owned: `.rodata` the strings, `_vt.12Unk_800BCEE0` (atlas `_vt.12Unk_800BCEE0`, 0x58), then junk
  (`pad/seg2_800BCF38`).
- Types: `Unk_800BCEE0`, `Unk_801215CC` in `include/types/unk_800BCEE0.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80121360` | `vfunc3`: open for writing (adds the extension) | vtable | matching | |
| `func_801214DC` | `vfunc4`: free the path, close | vtable, destructor | matching | |
| `_._12Unk_800BCEE0` | destructor | vtable | matching | `_._12Unk_800BCEE0` |
| `__12Unk_800BCEE0` | constructor | | matching | `__12Unk_800BCEE0` |
| `func_801215B0` | `Unk_801215CC`: set from a colour passed by value | seg3 | matching | |
| `__12Unk_801215CC` | `Unk_801215CC` constructor (255, 255, 255, 255) | seg3 | matching | `__12Unk_801215CC` |

## Reported to the coordinator
- Renames (auto): `_vt.12Unk_800BCEE0 -> _vt.12Unk_800BCEE0`, `_._12Unk_800BCEE0 -> _._12Unk_800BCEE0`
  (the compiler emits both under these names already; nothing else references them),
  `__12Unk_800BCEE0 -> __12Unk_800BCEE0`, `__12Unk_801215CC -> __12Unk_801215CC` (asm labels keep the
  atlas names until then).
