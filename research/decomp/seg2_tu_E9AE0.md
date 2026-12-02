# src/seg2/tu_E9AE0 — Unk_800BD150, the material database (.mdb)

## Summary
- Purpose: `Unk_800BD150`, a `GolNameTable` of materials kept in the render device's first
  resource list (`func_800265BC` adds, `func_80026560` removes). `vfunc8` reads a material
  database from a text or binary (`.mdb`) file: per material a name and a brace block of
  tokens filling a `PeacockExport` (defaults: flags `0x50A694`, white colours, `unk10` 2,
  `unk12` 1): 0x28/0x29 colours, 0x2A–0x2E and 0x44–0x4C flag pairs, 0x2C a texture by name
  (`func_800265CC`; asserts `"Mat def file references unknown texture: "` + name when
  missing), 0x2F a mode (tokens 0x30–0x37 → `unk10` 0–7, then a number unless 0 or 6), 0x38
  two modes (tokens 0x39–0x43 → `unk12`/`unk13` 0–10), 0x46/0x4D–0x50 a number into `unk13`.
  The material gets the name (`unk14`) and `GolMaterial::func_80020FA4(device, &export)`.
  `vfunc9` copies the settings from a source object instead (`Unk_80121E50`, slot 1:
  `(index, PeacockExport*)`), `vfunc10` makes `count` default materials; `func_80121E50` loads
  (`vfunc7`) every material whose flag bit 0 is clear, applying the source's settings first.
  The subclass owns the materials (`vfunc6` allocates, `vfunc11` returns one): `tu_2F430`'s
  `Unk_80002BC8`.
- Strings: `""`, `".mdb"`, `"Mat def file references unknown texture: "`.
- Data owned: `.rodata` the strings, three jump tables of `vfunc8`, the compiler's local copy of
  `_vt.12Unk_80001910` (`D_800BD0A0`), `_vt.12Unk_800BD150` (atlas `_vt.12Unk_800BD150`); no junk.
- Types: `Unk_800BD150` and the new `Unk_80121E50` in `include/types/unk_80002BC8.h` (the
  header of `tu_2F430`'s subclass): `unk14` is `Unk_80121E50* source`; `vfunc8`–`vfunc10` take
  their arguments; the accessors are declared.
- Versions: identical.
- Parked: `vfunc8` and `func_80121E50` are tier-1 drafts (register choices only); with them in
  asm, `""`, the message, the jump tables, the parser's local vtable and its destructor
  (`func_80122178`) stay stubs, under `#ifndef NON_MATCHING` where the draft emits them.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80121700` | `vfunc8`: read the database from a file | vtable | NON_MATCHING tier 1: v0/v1 and t-register choices in three blocks | |
| `func_80121E50` | load every material not loaded yet | `vfunc8`, `vfunc9` | NON_MATCHING tier 1: two locals swap s0/s1 | |
| `func_80121F68` | `vfunc10`: `count` default materials on a device | vtable | matching | |
| `func_80121FF0`, `func_80121FF8` | `vfunc5`, `vfunc4`: empty | vtable | matching | |
| `func_80122000` | `vfunc3`: count 0, leave the device's list, empty the table | vtable, destructor, `Unk_80002BC8::vfunc3` | matching | |
| `func_8012204C` | `vfunc9`: materials with settings from a source | vtable | matching | |
| `_._12Unk_800BD150`, `__12Unk_800BD150` | destructor, constructor | `Unk_80002BC8` | matching | |
| `func_80122178` | local copy of `Unk_80001910`'s implicit destructor | local vtable | asm (stub while `vfunc8` is) | (static) |
| `func_80122194`…`func_801221E0` | accessors: has a device, find by name, count, get/set `next` | | matching | |

## Open questions
- `vfunc8`'s register choices: the `while ((token = nextToken()) != 6)` form, the init order and
  the declaration order did not move them.

## Reported to the coordinator
- Renames (auto): `_vt.12Unk_800BD150 -> _vt.12Unk_800BD150`; `func_80122178` scope `static`
  (`_._12Unk_80001910`), `D_800BD0A0` scope `static` (`_vt.12Unk_80001910`).
- `GolMaterial::unk14` is an 8-byte name copied as a struct (`GolTexture_Track`): `vfunc8`
  writes it through a cast until the field's type changes.
- `Unk_800BD150::unk14` → `source` (`Unk_80121E50*`); `vfunc8()`/`vfunc9()`/`vfunc10()` →
  `vfunc8(GolRenderDevice*, const char*, s32)`, `vfunc9(GolRenderDevice*, Unk_80121E50*, u32)`,
  `vfunc10(GolRenderDevice*, u32)` (their bodies; no other callers).
