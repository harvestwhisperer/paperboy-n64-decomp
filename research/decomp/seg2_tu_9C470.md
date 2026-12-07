# src/seg2/tu_9C470 — Unk_800D4674, the round's camera rig

## Summary
- Purpose: `Unk_800D4674` (0x40 bytes, no vtable; constructor `__12Unk_800D4674` stores `this` in
  `D_80127670`, destructor clears it; built by `tu_86D20`). `func_800D4090` sets it up: the
  platform factory (`GameContext::unk48->unk6C`, `Unk_80003278`) makes two `N64Camera`s, both
  registered with the track-object manager's render device (`D_801272D0->device`, slot 9):
  `unkC` a fixed camera (eye (0,0,32), fov 60, clip 5..900, window ±2 x ±1.5) and `unk8` the
  game view (eye `unk18` (30,30,30), clip distances and view angle from `GameSubContext`
  0xB8..0xC0, a 4:3 window). Then up to two round objects (`Unk_800B4B20`, `unk10`) drive the
  cameras; `unk3C` selects one, whose orientation/projection getters the rest forward to;
  `func_800D45C8(dt)` runs each one's slot 60 (with "selected" as the second argument);
  `func_800D4564` gives the cameras back to the factory.
- The camera setters (`node->vfunc18` + dirty flag, etc.) are inlined copies of
  `GolCameraBase`'s (`tu_146D0` emits them): file-local `static inline` helpers here.
- Strings: none. Data owned: `.rodata` `func_800D4090`'s literals (the last, `D_800B55B4`, a
  stub with the linker junk after it); `.data` `D_80127670` (the instance; the 16-byte piece
  also holds `D_80127680`, a button map that only `tu_9D0B0`'s data points to: its owner is
  open).
- Types: `Unk_800D4674` (`include/types/unk_800D4674.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800D4090` | set up the two cameras | `tu_86D20` | NON_MATCHING tier 1 | |
| `func_800D4450`..`func_800D44D4` | selected object's project / orientation / up / forward | | matching | |
| `func_800D4500` | set object `i`; select it if none selected | `tu_86D20` | matching | |
| `func_800D452C` | select object `i` and reset it | `tu_86D20` | matching | |
| `func_800D4564` | release the cameras | | matching | |
| `func_800D45C8` | update the objects (slot 60) | | matching | |
| `_._12Unk_800D4674` | destructor | | matching (alias) | `_._12Unk_800D4674` |
| `__12Unk_800D4674` | constructor (asm label) | `tu_86D20` | matching | `__12Unk_800D4674` |

## Open questions
- The viewport `func_800D4090` builds from the device surface's size is never passed on (a
  dead local the original kept).

## Reported to the coordinator
- Renames: `_._12Unk_800D4674 -> _._12Unk_800D4674` (auto), optionally `__12Unk_800D4674 ->
  __12Unk_800D4674`.
