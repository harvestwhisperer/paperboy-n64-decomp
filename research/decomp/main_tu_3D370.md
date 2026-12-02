# src/main/tu_3D370 — Unk_80003BF8, the sound player interface, and Unk_80003BA0

## Summary
- Purpose: the base class of the libmus sound player (`Unk_80003E38`, `tu_3DE40`): flags at
  0x00 (bit 0 initialised), two singly linked listener lists (`unk4` linked by `next`,
  `unk8` "active" linked by `activeNext`), two floats `unkC`/`unk10` (1.0). Defines the list
  operations (`vfunc11`/`vfunc12` add/remove an active listener, `func_8003C804`/
  `func_8003C870` remove/add a listener), `vfunc2` (reset), the constructor and destructor,
  and the inline accessors.
- The TU is the `#pragma implementation` of `include/types/unk_80003BF8.h`: that is why it
  carries the vtable and the inline destructor of `Unk_80003BA0` (the song player's abstract
  base; nothing here uses it), and why `tu_3EE50`'s destructor calls `_._12Unk_80003BA0`
  instead of a local copy.
- Data owned: `.rodata` `_vt.12Unk_80003BA0`, `_vt.12Unk_80003BF8`, the literals `1.0f`
  (`D_80003C70`, `D_80003C74`, scope `literal`), then junk (`pad/main_80003C78`).
- Types: `Unk_80003BF8`, `Unk_80003BA0` (was `Unk_80004028_Base`), `Unk_8003C700` in
  `include/types/unk_80003BF8.h`.
- Versions: identical.
- Emission: the vtables precede the literals, so every body from `vfunc2` on is inline: the
  constructor, destructor and `vfunc2` are `inline` in the .cpp, the accessors in the header
  (defined in reverse ROM order), `~Unk_80003BA0` in class.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8003C770` | `vfunc12(l)`: unlink `l` from the active list | vtable | matching | |
| `func_8003C7D0` | `vfunc11(l)`: push `l` on the active list unless present | vtable | matching | |
| `func_8003C804` | unlink `l` from the listener list, return it (or NULL) | `Unk_80003E38::vfunc10` | matching | |
| `func_8003C870` | push `l` on the listener list unless present | none seen | matching | |
| `func_8003C8A4` | `vfunc2`: reset flags, active list, floats | destructor, `Unk_80003E38::vfunc2` | matching | |
| `_._12Unk_80003BF8` | destructor (`vfunc2`) | subclass destructor | matching | |
| `__12Unk_80003BF8` | constructor | subclass constructor | matching | |
| `_._12Unk_80003BA0` | `Unk_80003BA0`'s destructor (empty) | `_._12Unk_80004028` | matching | |
| `func_8003C970`…`func_8003C9AC` | flag accessors: test/clear/set bit 2, test bit 1, test bit 0 | none seen | matching | |
| `func_8003C9B8`…`func_8003C9D8` | get/set `unk10`, `unkC` | none seen | matching | |

## Open questions
- What `unkC`/`unk10` scale (both 1.0 at reset: master volumes?), and flag bits 1 and 2.

## Reported to the coordinator
- Renames: none.
- `Unk_80004028_Base` is `Unk_80003BA0` (its vtable and destructor are the atlas's
  `_vt.12Unk_80003BA0`/`_._12Unk_80003BA0`); forward declarations of `Unk_80004028_Base`
  remain in `include/types/app.h`, `gol_file_source.h`, `unk_80000680.h`,
  `render/draw_state.h` (harmless, could go).
