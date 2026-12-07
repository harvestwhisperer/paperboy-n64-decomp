# src/seg2/tu_B38C0 — the object-list base and the `.OBB` holder

## Summary
- Purpose: two classes.
  - `Unk_800B85A8` (vtable `_vt.12Unk_800B85A8`): a name table (`Unk_800B48A8`) with a growing array
    of game objects (`Unk_800B8BC8*`, tu_BFF50) and loops that run a virtual of every object
    (vfunc36, vfunc37 from the second object on; vfunc41 with 1/6 on all). Slot 4 is pure.
    Base of the UI hub's screen object (`Unk_800B6950`, tu_A2C70: its constructor calls
    `__12Unk_800B85A8`) and of tu_BA380's object manager (`Unk_800B8730`, constructor
    `__12Unk_800B8730`, first own field at 0x20).
  - `Unk_800EC440` (0x60 bytes, no vtable): what tu_8D9F0's `func_800C5610` loads a
    `<name>.OBB` file into. tu_BA380's `func_800F3EE4` makes one per name; a game object of
    tu_C2F00 keeps one at 0xD8. Ten setters size its arrays (from seg3's free heap
    `D_801258DC` when there is one); the two script arrays come from the script cache
    (`D_80128690`, tu_B31D0) under the holder's name. `func_800EB860` frees everything.
- Strings: `"NULL"` (`D_800B85A0`, unreferenced, kept as a stub at the head of `.rodata`).
- Data owned: `.rodata` `D_800B85A0`, the vtable `_vt.12Unk_800B85A8` (`_vt.12Unk_800B85A8`).
- Types: `include/types/unk_800B85A8.h`, `include/types/unk_800EC440.h` (new);
  `include/types/unk_800B8BC8.h` (stand-in for tu_BFF50's game object: its vtable slots
  only); stand-ins for other owners' element classes: `unk_800CFC7C.h` (tu_97030),
  `unk_800F097C.h` (tu_B8300), `unk_80113180.h` (tu_D9920), `unk_800F7A64.h` (tu_BE2F0).
- Versions: identical.
- TU boundary: the notes' possible cut before `func_800EB860` (between the two classes) has no
  section evidence; the TU stays whole.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800EB4E0` | grow the object array by 20 | tu_A2C70, tu_BA380 | matching | |
| `func_800EB57C` | objects 1.. : vfunc37 | tu_CA860 | matching | |
| `func_800EB5F0` | objects 1.. : vfunc36 | tu_CA860 | matching | |
| `_._12Unk_800B85A8` | destructor | tu_A2C70, tu_BA380 | NON_MATCHING tier 1: matches; needs its atlas name | `_._12Unk_800B85A8` |
| `__12Unk_800B85A8` | constructor | tu_A2C70, tu_BA380 | NON_MATCHING tier 1: matches; stores the vtable by its mangled name | `__12Unk_800B85A8` |
| `func_800EB6CC` | object `i` | tu_103CB0, tu_A80B0 | matching | |
| `func_800EB6E4` | object count | tu_103CB0, tu_A80B0 | matching | |
| `func_800EB6F0` | forget the objects | tu_A2C70, tu_BA380 | matching | |
| `func_800EB700` | vfunc5, empty | vtable | matching | |
| `func_800EB708` | empty | tu_97030 | matching | |
| `func_800EB710` | all objects: vfunc41(arg, 1/6) | tu_97030 | matching | |
| `func_800EB794` | sphere (`pos`, `radius`) touches the player's radius-75 sphere | tu_C2F00 | matching (the player is cast to `GolWorldEntity` until game.h says it is one) | |
| `func_800EB834` | empty | none | matching | |
| `func_800EB83C` | take the world-object factory (`D_801294E0`) and `D_80127670` | tu_A2C70, tu_BA380 | matching | |
| `func_800EB858` | vfunc6, empty | vtable | matching | |
| `func_800EB860` | `Unk_800EC440`: free every array | tu_BA380 | NON_MATCHING tier 1: matches; `delete[]` calls four element destructors still under placeholder names | |
| `func_800EBB70` | size `unk14` (`Unk_80113994`, spheres) | tu_8D9F0 | matching | |
| `func_800EBC78` | make `unk18` (`Unk_800F7A64`) | tu_8D9F0 | matching | |
| `func_800EBCE4` | size `unk28` (`Unk_800CFC7C`) | tu_8D9F0 | matching | |
| `func_800EBDEC` | the second script array, from the cache | tu_8D9F0 | matching | |
| `func_800EBE2C` | size `unk10` (`Unk_80113180`) | tu_8D9F0 | matching | |
| `func_800EBF34` | size `unkC` (`Unk_800F097C`) | tu_8D9F0 | matching | |
| `func_800EC03C` | size `unk2C` (bytes) | tu_8D9F0 | matching | |
| `func_800EC0B0` | size `unk8` (`Unk_800EC514`) | tu_8D9F0 | matching | |
| `func_800EC1B8` | the first script array, from the cache | tu_8D9F0 | matching | |
| `func_800EC1F8` | size `unk1C`/`unk20` (words) | tu_8D9F0 | matching | |
| `func_800EC2B0`..`func_800EC310` | element accessors | tu_BA380 | matching | |
| `func_800EC328` | `unk8[i].unk8`, 0x27 without the array | tu_C2F00 | matching | |
| `func_800EC354`/`func_800EC374` | `unk18` lookups | tu_C2F00, tu_CA860 | matching | |
| `func_800EC398`..`func_800EC3D0` | element accessors | tu_C2F00 | matching | |
| `func_800EC3E0` | the first-array script of a token | tu_C2F00 | matching | |
| `_._12Unk_800EC440` | destructor (empty) | tu_BA380, tu_C2F00 | NON_MATCHING tier 1: matches; needs its atlas name | `_._12Unk_800EC440` |
| `__12Unk_800EC440` | constructor | tu_BA380 | matching | `__12Unk_800EC440` |
| `func_800EC4A0` | script `i` of the first array | tu_BA380, tu_C2F00 | matching | |
| `func_800EC4B0` | set the first script array and `unk8` with their counts | none | matching | |
| `func_800EC4C8` | set the name | tu_8D9F0 | matching | |

## Open questions
- `D_80127670`'s type (tu_9C470; a pointer whose 0x8 tu_A80B0 reads): declared `void*` in a new
  `src/seg2/tu_9C470.h`.
- Slot 4 of `Unk_800B85A8` takes an `s32` (tu_BA380's override uses it; the UI hub's ignores it).

## Reported to the coordinator
- Renames: `_._12Unk_800B85A8 _._12Unk_800B85A8 auto`, `__12Unk_800B85A8 __12Unk_800B85A8 auto`,
  `_vt.12Unk_800B85A8 _vt.12Unk_800B85A8 auto`, `_._12Unk_800EC440 _._12Unk_800EC440 auto`,
  `__12Unk_800EC440 __12Unk_800EC440 auto` (vtable store / `flags & 1` delete).
- `Unk_800B6950_Base` (tu_A2C70's header) is `Unk_800B85A8`: `Unk_800B6950` should derive from
  it (its vfunc4 then takes the `s32`).
- New stand-in headers of classes other workers own (`unk_800B8BC8.h` R1, `unk_800CFC7C.h` L,
  `unk_800F097C.h` R1, `unk_80113180.h` E, `unk_800F7A64.h` R2): merge with the owners'.
