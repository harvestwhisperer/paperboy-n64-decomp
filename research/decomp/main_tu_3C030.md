# src/main/tu_3C030 — Unk_80003AD8, the game's scene resources (.tdf/.mdf/.adf/.gdf/...)

## Summary
- Purpose: `Unk_80003AD8` derives from a seg3 scene class (`Unk_8012CF40`, vtable
  `D_8012CF40`, tu_10B520) that reads a scene description: per kind of resource a count and
  a table of 8-character names (0x08..0x7C), and arrays of entities (0x98 `GolModelEntity`s,
  0x9C `Unk_80001820` animated entities, 0xA0 0x88-byte items). This class allocates
  (`vfunc3`), loads (`vfunc4`: name + ".tdf", ".mdf", ".adf", ".gdf", ".sdf", ".bdf", ".maf"),
  frees (`vfunc7`) and draws (`vfunc8..11`) them, and returns item i of each array
  (`vfunc12..21`). Arrays: texture sets (tu_3A620's `Unk_800034F8`, 0x20), material sets
  (`Unk_80002BC8`), animation sets (`Unk_80000FA0`), models (`Unk_80002C58`), material tables,
  0x1C items (tu_38440), 0x2C items (seg2 tu_E5AB0), 0x68 billboards (a `GolBillboard`
  subclass, local vtable `D_800031C0`), 0x14 items (seg3), cameras (`N64Camera`, 0x290).
- Strings: the extensions above and " sprite material not found" (`vfunc4`).
- Data owned: `.rodata` `""`, the strings, `_vt.12Unk_80003AD8` (22 slots; stays a stub: its
  key function `vfunc3` is still asm).
- Types: `Unk_8012CF40` (seg3 base, fields this TU uses) and `Unk_80003AD8` in
  `include/types/unk_80003AD8.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_8003B430` | slot 3: allocate every resource array (`new T[count]` on heap `D_80148350`) | asm (needs other workers' classes) |
| `func_8003B8D4` | slot 4: load each resource from `name` + extension | asm (same) |
| `func_8003BFC8` | slot 7: base cleanup (`func_801437B4`), then `delete[]` every array | asm (same) |
| `func_8003C360` | slot 11: device slot 45 on every billboard | matching |
| `func_8003C3DC`/`func_8003C45C` | slots 10/9: draw the animated entities / entities | matching |
| `func_8003C4DC` | slot 8: device slot 36 on every 0x88-byte item | matching |
| `func_8003C558`…`func_8003C648` | slots 21..12: item i of each array | matching |
| `_._12Unk_80003AD8` | destructor | NON_MATCHING tier 1 (matches; base dtor name) |
| `__12Unk_80003AD8` | constructor | matching |

## Reported to the coordinator
- seg3 `_._12Unk_8012CF40` is `_._12Unk_8012CF40` (base destructor; then this TU's dtor matches),
  `__12Unk_8012CF40` its constructor (asm label used here).
- The three asm functions need `Unk_800034F8` (W2), `N64Camera` (W5), tu_38440's 0x1C class
  (W5), the 0x68 billboard subclass, and seg2/seg3 classes (ctors `func_8011EFD8`,
  `func_80147DA0`) as complete types; the item accessors use byte offsets until then.
