# src/main/tu_2A500 — Unk_800025D0, the N64 draw state (VI mode, scheduler)

## Summary
- Purpose: `Unk_800025D0 : GolCommonDrawState` (paperboy-n64 `StructYYSubA8`): owns the libultra
  scheduler (`osCreateScheduler` on the first mode set), the double-buffered display surface
  (`inner1`, `Unk_80002918`) and the `N64RenderContext` (`inner2`). Slot 1 picks the VI mode from
  the draw-state flags (interlace, anti-alias, 32-bit, height > 240, PAL/MPAL) and patches its
  width and scale; it also sets the VI special features (gamma, dither, divot).
- Data owned: `.rodata` three float literals (`D_800025C0`…`D_800025C8`: 640, 480, 640),
  `_vt.12Unk_800025D0`, the mode table `D_800026E0` (static).
- Versions: `pal`'s table row for PAL uses the FPAL modes (`OS_VI_FPAL_*`), and `vfunc1` does not
  set `unkD03C` (the flag that unblanks the screen on the first buffer swap).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80029900` | `vfunc1`: set the VI mode | vtable | matching | |
| `func_80029AEC` | VI special features from the flags | | matching | |
| `func_80029B58`, `func_80029B80` | `vfunc4`, `vfunc3`: dither filter off / on | vtable | matching | |
| `func_80029BA4` | `vfunc10`: start or reset the render context | vtable | matching | |
| `_._12Unk_800025D0`, `__12Unk_800025D0` | destructor, constructor | | matching | |
| `func_80029CDC`…`func_80029D08` | `unkD03C`, the scheduler and its command queue | | matching | |
