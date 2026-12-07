# src/main/tu_3C030 — Unk_80003AD8, the game's scene resources (.tdf/.mdf/.adf/.gdf/...)

## Summary
- Purpose: `Unk_80003AD8` derives from a seg3 scene class (`Unk_8012CF40`, vtable
  `_vt.12Unk_8012CF40`, tu_10B520) that reads a scene description: per kind of resource a count and
  a table of 8-character names (0x08..0x7C), and arrays of entities (0x98 `GolModelEntity`s,
  0x9C `Unk_80001820` animated entities, 0xA0 0x88-byte items). This class allocates
  (`vfunc3`), loads (`vfunc4`: name + ".tdf", ".mdf", ".adf", ".gdf", ".sdf", ".bdf", ".maf"),
  frees (`vfunc7`) and draws (`vfunc8..11`) them, and returns item i of each array
  (`vfunc12..21`). Arrays: texture sets (`Unk_800034F8`, .tdf), material sets
  (`Unk_80002BC8`, .mdf), animation sets (`Unk_80000FA0`, .adf), models (`Unk_80002C58`, .gdf),
  material tables (`GolModelMaterialTable`, .gdf), `Unk_80003140` (.sdf), seg2 `Unk_800BCC90`
  (.bdf), billboards (`Unk_800031C0`), seg3 `Unk_8012D0D0` (.maf), cameras (`N64Camera`).
  Each loads through a virtual `(device?, name, useBinaryParser)` (`Unk_8012CF40::unk4` is the
  binary-parser flag, as `GolModelMaterialTable::func_800216C0` shows). Billboards come from
  0x38-byte descriptions (`Unk_8012CF40_Billboard`): an animated one (flags 4) takes its frames
  from material table `frameTable` (so `GolBillboard`'s frame list is a
  `GolModelMaterialTable`), the others the sprite material named by the description
  (`GolRenderDevice::func_800264FC`, else " sprite material not found").
- Strings: the extensions above and " sprite material not found" (`vfunc4`).
- Data owned: `.rodata` `""`, the strings, `_vt.12Unk_80003AD8` (22 slots; stays a stub while
  its key function `vfunc3` is parked: the TU's literals and vtable come out right only once
  `vfunc4` matches too).
- Types: `Unk_8012CF40` (seg3 base, fields this TU uses), `Unk_8012CF40_Billboard` and
  `Unk_80003AD8` (arrays typed) in `include/types/unk_80003AD8.h`; `Unk_8012D0D0` (seg3,
  `include/types/unk_8012D0D0.h`) and `Unk_800BCC90` (seg2), minimal; `D_80148350` (seg3's
  scene heap id) declared in a new `src/seg3/tu_10B520.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_8003B430` | slot 3: allocate every resource array (`new T[count]` on heap `D_80148350`) | NON_MATCHING tier 1 (matches; key function, parked with vfunc4) |
| `func_8003B8D4` | slot 4: load each resource from `name` + extension; set up the billboards | NON_MATCHING tier 2 (billboard loop addressing) |
| `func_8003BFC8` | slot 7: base cleanup (`func_801437B4`), then `delete[]` every array | matching |
| `func_8003C360` | slot 11: device slot 45 on every billboard | matching |
| `func_8003C3DC`/`func_8003C45C` | slots 10/9: draw the animated entities / entities | matching |
| `func_8003C4DC` | slot 8: device slot 36 on every 0x88-byte item | matching |
| `func_8003C558`…`func_8003C648` | slots 21..12: item i of each array | matching |
| `_._12Unk_80003AD8` | destructor | NON_MATCHING tier 1 (matches; base dtor name) |
| `__12Unk_80003AD8` | constructor | matching |

## Reported to the coordinator
- seg3 `_._12Unk_8012CF40` is `_._12Unk_8012CF40` (base destructor; then this TU's dtor matches),
  `__12Unk_8012CF40` its constructor (asm label used here).
- Pass 3: seg2 `Unk_800BD150::vfunc8` (`func_80121700`) and `Unk_800BD420::vfunc5`
  (`func_80124840`) are the loaders `(device, name, useBinaryParser)` / `(name, useBinaryParser)`;
  `Unk_800BCC90` (vtable `_vt.12Unk_800BCC90`: dtor `_._12Unk_800BCC90`, load `func_8011D6D0`) and seg3
  `Unk_8012D0D0` (vtable `_vt.12Unk_8012D0D0`: dtor `_._12Unk_8012D0D0`, load `func_80147710`) are minimal
  headers for their owners to extend; seg3 `func_80146A10` is `Unk_8012CF40`'s billboard
  setup `(Unk_800031C0*, Unk_8012CF40_Billboard*)`.
