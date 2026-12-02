# src/main/tu_17910 — Unk_80001498, the font table (`.fdb`)

## Summary
- Purpose: `Unk_80001498`, an abstract named table of fonts (`GolFontBase`) registered on
  `GolRenderDevice`'s `unk40` list (`func_8002682C`/`func_800267D0`; the device calls its
  `vfunc7`/`vfunc8`, empty here). `vfunc9(device, name, binary)` loads a `.fdb` (binary or text
  through `Unk_800013E8`): `0x27 [count] { 0x27 <name> { tokens } ... }`; per font: 0x28 flag 8
  (clears 0x10), 0x29 flag 0x10 (clears 8; which image file the font is cut from), 0x2A
  `<r g b>` colour (flag 0x20, then 0x800), 0x2B `[ chars ]` its character set (strings of one
  character or codes up to 0xFFFF, `func_800171D0`), 0x2C `<int>` (→ `GolFontBase::unk1C`),
  0x2D `<r g b>` second colour. The 8-character name goes to `GolFontBase::unk2C` and is the
  font image's file name. Then `func_80017398` builds every font from its character set
  (`GolFontBase::func_80019BE8`).
- The subclass provides the fonts (`vfunc10`) and the arrays (`vfunc4` allocate, `vfunc5(i)`
  allocate character set i, `vfunc6` free): `Unk_800029A8` (`tu_2CD50`).
- Strings: `""` (assert), `".fdb"`.
- Data owned: `.rodata` `""`, `".fdb"` (literals), `jtbl_800013D0`, the local copy of the
  parser's vtable (`_vt.12Unk_800013E8`), the vtable (`_vt.12Unk_80001498`). The default character set string
  that used to sit at the end of this piece (0x800014F0) is `tu_18120`'s first literal (its
  `.data` `D_8006F628` points to it): new row `D_800014F0` (tu_18120), the boundary moved.
- Types: `Unk_80001498` (`include/types/unk_80001498.h`, `#pragma interface`; this TU the
  implementation), `Unk_800013E8` (`include/types/unk_800400C0.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80016D10` | `vfunc9(device, name, binary)`: load a `.fdb` | vtable | matching | |
| `func_800171D0` | read a `[ ... ]` character list | `vfunc9` | matching | |
| `func_8001733C`, `func_80017344` | `vfunc8`, `vfunc7`: empty | vtable | matching | |
| `func_8001734C` | `vfunc3`: unregister from the device, clear the names | vtable, dtor | matching | |
| `func_80017398` | build every font from its character set | `vfunc9` | matching | |
| `_._12Unk_80001498`, `__12Unk_80001498` | destructor, constructor (asm label) | `tu_2CD50` | matching | `_._12Unk_80001498` (rename pending) |
| `_._12Unk_800013E8` | local copy of the text parser's implicit destructor | local vtable | matching | `_._12Unk_800013E8` |
| `func_800174C8`…`func_80017508` | inline accessors: loaded, font by name, count, next | (none) | matching (inline) | |

## Reported to the coordinator
- Renames (the compiler already emits the new names): `_vt.12Unk_800013E8 _vt.12Unk_800013E8`,
  `_._12Unk_800013E8 _._12Unk_800013E8`, `_vt.12Unk_80001498 _vt.12Unk_80001498`,
  `_._12Unk_80001498 _._12Unk_80001498`; optionally `__12Unk_80001498 __12Unk_80001498` (then drop
  the constructor's asm label).
- `Unk_80024F30`: `Unk_80001498` is the `unk40` list's node type (its slots 7/8 are the
  `vfunc7`/`vfunc8` `GolRenderDevice` calls); cast at the device calls here.
