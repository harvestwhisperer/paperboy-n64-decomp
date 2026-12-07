# src/seg2/tu_BA380 — the round's object manager

## Summary
- Purpose: `Unk_800B8730` (vtable `_vt.12Unk_800B8730`, 0x4E4 bytes; one instance `D_801286E0`, the
  game session's `unk34`) derives from tu_B38C0's object list (`Unk_800B85A8`). It makes the
  game object of each track object (`func_800F252C`: a switch on the description's kind at
  0x64 over twelve small factories, each building one subclass of tu_BFF50's
  `Unk_800B8BC8` and handing it its world object from the world-object factory), runs the
  objects each frame (vfunc4/5/6) and shares the `.OBB` holders (`Unk_800EC440`) and `.ODB`
  databases (`Unk_800C6CA0`) by name: a 200-entry name table (`index`, the same inline as
  `Unk_800B46D8::index` in tu_90C10), with reference counts at 0x24 and the objects at 0x1B4.
- Strings: `"TrackObj"`, `""`, `"OBB"`/`"OBF"` (holder file extensions), `"ODB"`, `"COLLIDE"`
  (a track object's collision part, `func_800F2E90`).
- Data owned: `.rodata` literals, `jtbl_800B86C8` (`func_800F252C`), the vtable `_vt.12Unk_800B8730`.
  `"OBB"` (`D_800B86C0`) and `"ODB"` (`D_800B871C`) stay stubs and are named by the compiled
  code (the ROM places them where `func_800F252C`'s inline helpers put them).
- Types: `include/types/unk_800B8730.h` (new); `unk_800B8BC8.h` (stand-in, flags at 0x94,
  `unk70`, four methods); `Unk_800C6CA0` gained its constructor and two methods (tu_BCAA0).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800F1FA0` | vfunc4: run the objects (near ones by distance) | vtable | asm: needs `D_801274D0`/`D_8012765C`/`D_801274A0` fields | |
| `func_800F21C0` | vfunc5: draw objects in front of the camera, fading 124..128 | vtable | asm: render device chain (`D_8006AB04`) untyped | |
| `func_800F23B4` | per-object holder setup | `func_800F252C` | asm | |
| `func_800F252C` | make a track object's game object | tu_94AA0, tu_96EA0, 6 more | asm (666 lines); takes a third argument (`unk4D4`) the declaration lacks | |
| `func_800F2E90` | factory for kind 20 (with `"COLLIDE"`) | `func_800F252C` | asm | |
| `func_800F2F98` | vfunc6: objects' vfunc28; holders within 128 of the player: `func_80101A30` | vtable | matching | |
| `func_800F30DC` | object visible in this game mode | `func_800F3484` | asm: needs `Unk_801274A0::unk4`, `Unk_800F79A8::unkB05` | |
| `func_800F31FC` | message 0x2E from objects within 50 units | tu_CA860 | asm: `Unk_800CB950` has no constructor from `Unk_800B4700*` | |
| `func_800F3378` | `func_800F92BC(flags)` on all objects | tu_94AA0 | matching | |
| `func_800F33E4` | sum of `func_80100FF0(0x41)` | tu_94AA0 | matching | |
| `func_800F3484` | retire objects `func_800F30DC` rejects | tu_94AA0 | matching | |
| `func_800F3524`, `func_800F35A0` | mode/count tests | none | asm (as `func_800F30DC`) | |
| `func_800F362C`, `func_800F36A4` | holder objects: `func_800FB8D0`, `func_80100EB8` | tu_97030, tu_86D20 | matching | |
| `func_800F3710`..`func_800F3B5C` | the twelve factories | `func_800F252C` | asm: need `Unk_800CEAC0`'s 0x4/0x8 typed and the subclasses' headers | |
| `func_800F3C08` | drop an `.ODB` reference | tu_C2F00, tu_DE2B0 | matching | |
| `func_800F3CE8` | get an `.ODB` by name | tu_DE2B0 | asm: `Unk_800C6CA0` is 0x14 bytes (header says 0x10) | |
| `func_800F3DFC` | drop an `.OBB` reference | tu_C2F00 | NON_MATCHING tier 1: path arguments in the other order; needs `_._12Unk_800EC440` | |
| `func_800F3EE4` | get an `.OBB` holder by name | `func_800F252C` | matching | |
| `func_800F3FF0` | name index | none | matching | |
| `func_800F4078` | remove and delete one object | `func_800F4558` | matching | |
| `func_800F40D4`, `func_800F40DC` | setter, empty | tu_85BC0 | matching | |
| `func_800F40E4`, `func_800F41F4`, `func_800F42F0` | per-object holder element setup from a bit word | `func_800F252C` | asm: an on-stack bit reader (`func_800CB080` on a 16-byte local) | |
| `func_800F4400` | vfunc27(flags) of objects with flags 0 and 8 | none | matching | |
| `func_800F4484` | draw the kind-9 object | tu_90C10 | asm (render device) | |
| `func_800F4524` | kind-9 object's vfunc26(steps) | tu_85BC0 | matching | |
| `func_800F4558` | free all objects | tu_86D20 | matching | |
| `func_800F45E8` | init: factory, 200-name table | tu_86D20 | matching | |
| `_._12Unk_800B8730` | destructor | vtable | NON_MATCHING tier 1: matches; needs its atlas name | `_._12Unk_800B8730` |
| `__12Unk_800B8730` | constructor | tu_86D20 | NON_MATCHING tier 1: matches; stores the vtable by its mangled name | `__12Unk_800B8730` |
| `func_800F469C` | `unk4DC` | none | matching | |
| `func_800F46A8` | `D_801286E0` | none | matching | |

## Reported to the coordinator
- Renames: `_._12Unk_800B8730 _._12Unk_800B8730 auto`, `__12Unk_800B8730 __12Unk_800B8730 auto`,
  `_vt.12Unk_800B8730 _vt.12Unk_800B8730 auto`.
- `D_801286E0` (tu_CA860.h, `void*`) is `Unk_800B8730*`; so is `Unk_800B4860::unk48` /
  `Unk_800B4960::unk48`.
- `Unk_800F3CE8` (unk_800BC418.h) is `Unk_800C6CA0`; `Unk_800C6CA0` is 0x14 bytes.
- `Unk_800F252C` is the game object `Unk_800B8BC8`; `func_800F252C` takes a third `s32`.
- `Unk_800CEAC0`: 0x4 is the track object's `Unk_800C79C0*`, 0x8 its `u8` variant.
- `Unk_801274A0`: 0x4 the game mode (0..2), 0x18 a flag; `Unk_800F79A8`: 0xB05 a count.
- `Unk_800CB950` needs a constructor from `Unk_800B4700*` for `func_800F31FC`.
