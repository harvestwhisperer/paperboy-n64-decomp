# src/seg2/gol_material_database — GolMaterialDatabase, the material database (.mdb)

## Summary
- Purpose: `GolMaterialDatabase`, a `GolNameTable` of materials kept in the render device's first
  resource list (`addMaterialSet__15GolRenderDeviceP19GolMaterialDatabase` adds, `removeMaterialSet__15GolRenderDeviceP19GolMaterialDatabase` removes). `vfunc8` reads a material
  database from a text or binary (`.mdb`) file: per material a name and a brace block of
  tokens filling a `GolMaterialSettings` (defaults: flags `0x50A694`, white colours, `unk10` 2,
  `unk12` 1): 0x28/0x29 colours, 0x2A–0x2E and 0x44–0x4C flag pairs, 0x2C a texture by name
  (`findTexture__15GolRenderDevicePCc`; asserts `"Mat def file references unknown texture: "` + name when
  missing), 0x2F a mode (tokens 0x30–0x37 → `unk10` 0–7, then a number unless 0 or 6), 0x38
  two modes (tokens 0x39–0x43 → `unk12`/`unk13` 0–10), 0x46/0x4D–0x50 a number into `unk13`.
  The material gets the name (`unk14`) and `GolMaterial::importFrom__11GolMaterialP19GolRenderDeviceCapsP19GolMaterialSettings(device, &export)`.
  `vfunc9` copies the settings from a source object instead (`MaterialSource`, slot 1:
  `(index, GolMaterialSettings*)`), `vfunc10` makes `count` default materials; `loadMaterials__19GolMaterialDatabase` loads
  (`vfunc7`) every material whose flag bit 0 is clear, applying the source's settings first.
  The subclass owns the materials (`vfunc6` allocates, `vfunc11` returns one): `n64_material_set`'s
  `N64MaterialSet`.
- Strings: `""`, `".mdb"`, `"Mat def file references unknown texture: "`.
- Data owned: `.rodata` the strings, three jump tables of `vfunc8`, the compiler's local copy of
  `_vt.18GolTrackTextParser` (`D_800BD0A0`), `_vt.19GolMaterialDatabase` (atlas `_vt.19GolMaterialDatabase`); no junk.
- Types: `GolMaterialDatabase` and the new `MaterialSource` in `include/types/n64_material_set.h` (the
  header of `n64_material_set`'s subclass): `unk14` is `MaterialSource* source`; `vfunc8`–`vfunc10` take
  their arguments; the accessors are declared.
- Versions: identical.
- Parked: `vfunc8` and `loadMaterials__19GolMaterialDatabase` are tier-1 drafts (register choices only); with them in
  asm, `""`, the message, the jump tables, the parser's local vtable and its destructor
  (`func_80122178`) stay stubs, under `#ifndef NON_MATCHING` where the draft emits them.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `load__19GolMaterialDatabaseP15GolRenderDevicePCcl` | `vfunc8`: read the database from a file | vtable | NON_MATCHING tier 1: v0/v1 and t-register choices in three blocks | |
| `loadMaterials__19GolMaterialDatabase` | load every material not loaded yet | `vfunc8`, `vfunc9` | NON_MATCHING tier 1: two locals swap s0/s1 | |
| `createDefault__19GolMaterialDatabaseP15GolRenderDeviceUl` | `vfunc10`: `count` default materials on a device | vtable | matching | |
| `reloadMaterials__19GolMaterialDatabase`, `unloadMaterials__19GolMaterialDatabase` | `vfunc5`, `vfunc4`: empty | vtable | matching | |
| `clear__19GolMaterialDatabase` | `vfunc3`: count 0, leave the device's list, empty the table | vtable, destructor, `N64MaterialSet::vfunc3` | matching | |
| `createFromSource__19GolMaterialDatabaseP15GolRenderDeviceP14MaterialSourceUl` | `vfunc9`: materials with settings from a source | vtable | matching | |
| `_._19GolMaterialDatabase`, `__19GolMaterialDatabase` | destructor, constructor | `N64MaterialSet` | matching | |
| `func_80122178` | local copy of `GolTrackTextParser`'s implicit destructor | local vtable | asm (stub while `vfunc8` is) | (static) |
| `hasDevice__19GolMaterialDatabase`…`setNext__19GolMaterialDatabaseP19GolMaterialDatabase` | accessors: has a device, find by name, count, get/set `next` | | matching | |

## Open questions
- `vfunc8`'s register choices: the `while ((token = nextToken()) != 6)` form, the init order and
  the declaration order did not move them.

## Reported to the coordinator
- Renames (auto): `_vt.19GolMaterialDatabase -> _vt.19GolMaterialDatabase`; `func_80122178` scope `static`
  (`_._18GolTrackTextParser`), `D_800BD0A0` scope `static` (`_vt.18GolTrackTextParser`).
- `GolMaterial::unk14` is an 8-byte name copied as a struct (`GolResourceName`): `vfunc8`
  writes it through a cast until the field's type changes.
- `GolMaterialDatabase::unk14` → `source` (`MaterialSource*`); `vfunc8()`/`vfunc9()`/`vfunc10()` →
  `vfunc8(GolRenderDevice*, const char*, s32)`, `vfunc9(GolRenderDevice*, MaterialSource*, u32)`,
  `vfunc10(GolRenderDevice*, u32)` (their bodies; no other callers).
