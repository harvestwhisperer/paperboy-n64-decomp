# src/seg2/tu_90C10 — Unk_800B46D8, the track-object manager

## Summary
- Purpose: the track-object manager (`D_801272D0`), a seg2 name table (`Unk_800B48A8`,
  tu_96380): each resource file (`.TDB` texture tables, `.MDB` material sets, `.GDB` models,
  `.SDB` skeletons, `.BBB` part bounds, `.ADB` animation sets, `.BDB`, `.BVB` bounding volumes;
  the `.xDF` text forms when not `binary`) is loaded once through the platform factory and
  counted (`refs`/`items`, 1500 slots, indexed by the name table's value - 1). It makes and
  deletes track objects (`func_800CAA20`, `func_800CA9D4`) and the entities of the one being
  loaded (`cur`). It keeps the house sets "ssnons", "sssubs", "ssdelv" (non-subscribers,
  subscribers, delivered) and "generic" for the whole track, with a material table each.
- Strings: "TrackObj", "S" (heap tags pushed on `D_801272F0` while the house sets load),
  "GAMEDATA\\TRACKS\\" + track name + ".WDF", "GAMEDATA" (current directory), "BG" (in the
  frame function `func_800C9C7C`).
- Data owned: `.rodata` "NULL" (unreferenced, stays a stub), the literals (scope `literal`),
  the vtable `_vt.12Unk_800B46D8` (INCLUDE_RODATA: `#pragma interface` keeps the compiler from emitting
  it; it sits between the literals of the functions before and after), two literals after it.
  `.data` `D_801272B0`..`D_801272D0` (stays asm while stubs remain).
- Types: `Unk_800B46D8` (`include/types/unk_800B46D8.h`); `Unk_800B48A8` and `Unk_800BCC90`
  minimal definitions for their owners (S2, S1).
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_800C8830` | loads the house sets, makes their material tables | NON_MATCHING tier 1 (two instructions swapped) |
| `func_800C8AEC` | sets the track directory | NON_MATCHING tier 1 (register) |
| `func_800C8BFC` | releases the house sets | matching code, kept asm with the two above (their literals' order) |
| `func_800C8D94`/`func_800C8EE8` | TDB acquire/release | matching |
| `func_800C8FF8`/`func_800CA83C` | MDB acquire/release | matching |
| `func_800C9130`/`func_800C9358` | SDB (+ BBB data) acquire/release | matching |
| `func_800C9564`/`func_800C9788` | ADB acquire (0.8 scale unless full size)/release | matching |
| `func_800C98A4`/`func_800CA72C` | BDB acquire/release | matching |
| `func_800C99D8`/`func_800C9B64` | GDB acquire (shared or own)/release | matching |
| `func_800C9C7C` | per-frame draw of the world (background "BG", camera, fog) | asm: needs the world-object class of tu_BFF50 (vptr 0x30, slot at 0xD8), `GolRenderDevice` slots past 0x190, tu_A2C70 declarations |
| `func_800C9F54`/`func_800CA2DC` | BVB acquire/release | matching |
| `func_800CA08C` | makes the billboard (`GolBillboard`) of a Master.EDB record (`D_80129580->func_8011BF40(name)`: its size at 0x24/0x28) | asm: `Unk_8011AFC4` (tu_E3450) has no fields past 0x1C |
| `func_800CA1B4`..`func_800CA230` | delete/make the `unk3C` objects (tu_E0240's trail `Unk_80119048`, `Unk_8012480C`) | matching (pass 4) |
| `func_800CA254`..`func_800CA6D4` | delete/make the entities and material tables | matching, `func_800CA59C` too (pass 4) |
| `func_800CA94C` | index of a file name | matching |
| `func_800CA9D4`, `func_800CAA20` | delete / make and load a track object | matching |
| `func_800CAAAC` | sets the clear colour | matching |
| `_._12Unk_800B46D8` | destructor | NON_MATCHING (matches; base destructor still `_._12Unk_800B48A8`) |
| `__12Unk_800B46D8` | constructor | matching (asm label) |
| `func_800CAB50`..`func_800CAB7C` | accessors | matching |

## Reported to the coordinator
- Renames: `_vt.12Unk_800B46D8 -> _vt.12Unk_800B46D8`, `_._12Unk_800B46D8 -> _._12Unk_800B46D8`,
  `__12Unk_800B46D8 -> __12Unk_800B46D8` (auto); S2's `_._12Unk_800B48A8 -> _._12Unk_800B48A8`.
- Signatures changed (ROM call sites): `Unk_80000BF8`/`Unk_80003278::vfunc3/4/5/7` return the
  texture table (`Unk_800034F8`), material set (`Unk_80002BC8`), model (`Unk_80002C58`) and
  `Unk_800BCC90`; `vfunc16/17/18/20` take them (the factory's slot 1 is its destructor, so
  `vfuncN` is slot N+1); `Unk_800BD150::vfunc8()` -> `(GolRenderDevice*, const char*, s32)`;
  `Unk_800BD420::vfunc5()` -> `(const char*, s32)`.
- Field types (not changed): `GolApp::unk78` is the `GolRenderDevice*` (cast here);
  `GolModelEntity::overrideAnim[0]` holds a `GolModelMaterialTable*` (tu_8FDA0, tu_DE960);
  `GolModelBase::vfunc8`'s third argument is the binary flag (`s32`), not a parser.
