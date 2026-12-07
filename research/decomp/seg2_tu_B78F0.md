# src/seg2/tu_B78F0 — ground and ray queries against the world's collision geometry

## Summary
- Purpose: `Unk_800EFF10`, the base of the session's collision manager `Unk_80111504`
  (tu_D9810; one instance, also at `D_801286B0` and `D_80129040`): it holds the world object
  (`Unk_800F252C`, what `func_800F252C` of tu_BA380 returns; set by `func_800EFCCC` from
  tu_86D20's session setup) and casts rays against its collision geometry,
  `world->unk14C[0]->bounded` (a `GolBoundedEntity`). `Unk_800EFEBC` is a point that follows
  the ground (made by the player, tu_CA860, and the effect objects of tu_D0BF0..tu_D9020).
- Strings: none. Literals: ray offsets 8/128 (`func_800EF510`), 4/64 or 512 (`func_800EF828`),
  4/96 (`func_800EFCE4`), and 1.0 (a degenerate normal becomes +z).
- Data owned: `.rodata` float literals `D_800B8640`..`D_800B866C` (scope `literal` where their
  function is C); `.data` `D_801286B0` (the instance pointer, set by the constructor and cleared
  by the destructor).
- Types: `include/types/unk_800EFF10.h` (`Unk_800EFF10`, `Unk_800EFEBC`, and
  `Unk_800EFF10_Vec3`, a vector built zeroed by `memset` and then filled: the ray ends; the same
  `memset(.., 0, 12)` appears in tu_A80B0, tu_B1680, tu_CA860, tu_D6FC0, tu_FF430, tu_FF910, so it
  is probably a shared vector class with a zeroing constructor).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800EF510` | move a ground point (`Unk_800EFEBC`) under its position: stays on its triangle if still above it, else ray from 8 above to 128 below; sets ground, triangle, world normal, material index | tu_CA860, tu_D0BF0, tu_D1840, tu_D5D70, tu_D6330, tu_D69F0, tu_D7A70, tu_D85A0, tu_D9020 | NON_MATCHING tier 2 | |
| `func_800EF828` | put `out` on the ground under `pos` (same, without the state) | none found (vtable-less, maybe unused) | matching | |
| `func_800EFAE0` | ray cast a→b: hit, triangle, world normal, material index | tu_D1840, tu_D5660, tu_D85A0 | matching | |
| `func_800EFC40` | ray cast a→b in the geometry's space | tu_98F50, tu_D1840 | NON_MATCHING tier 1 | |
| `func_800EFCCC` | set the world object | tu_86D20, tu_D1840 | matching | |
| `func_800EFCD4`, `func_800EFCDC` | empty (called by `Unk_80111504`'s per-frame and reset methods) | tu_D9810 | matching | |
| `func_800EFCE4` | lift a point onto the ground if the ground is above it | tu_B4920 | NON_MATCHING tier 2 | |
| `func_800EFE30` | reset a ground point (normal +z) | tu_D0BF0..tu_D9020 | matching | |
| `func_800EFEBC` | `Unk_800EFEBC` constructor | tu_98F50, tu_CA860, tu_D0BF0.. | matching | |
| `_._12Unk_800EFF10` | destructor: clears `D_801286B0` | tu_D9810 | matches; parked for its name | `_._12Unk_800EFF10` |
| `func_800EFF10` | constructor: `D_801286B0 = this` | tu_D9810 | matching | |

## Open questions
- `GolBoundedEntity::func_8011F070` returns the bounding volume's hit result (every caller
  here tests `$v0`); its `hitIndex` out-parameter receives a `GolMaterial*` (the hit
  triangle's material: callers read `->unk10`), not an index.
- `Unk_800F252C::unk14C` is an `Unk_800C87D8**`; `Unk_800F252C` looks like a game object
  (flags at 0x94 like `Unk_800B8BC8`).

## Reported to the coordinator
- Renames: `_._12Unk_800EFF10 _._12Unk_800EFF10` (auto: destructor of the class whose constructor
  stores `D_801286B0`).
- `GolBoundedEntity::func_8011F070 void -> s32` (header and tu_E5AB0's definition, which still
  matches): callers in tu_B78F0, tu_98F50, tu_D1840 use its result.
