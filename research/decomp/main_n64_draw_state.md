# src/main/n64_draw_state — N64DrawState, the N64 draw state (VI mode, scheduler)

## Summary
- Purpose: `N64DrawState : GolCommonDrawState` (paperboy-n64 `StructYYSubA8`): owns the libultra
  scheduler (`osCreateScheduler` on the first mode set), the double-buffered display surface
  (`inner1`, `N64FrameBuffer`) and the `N64RenderContext` (`inner2`). Slot 1 picks the VI mode from
  the draw-state flags (interlace, anti-alias, 32-bit, height > 240, PAL/MPAL) and patches its
  width and scale; it also sets the VI special features (gamma, dither, divot).
- Data owned: `.rodata` three float literals (`D_800025C0`…`D_800025C8`: 640, 480, 640),
  `_vt.12N64DrawState`, the mode table `sViModeTable` (static).
- Versions: `pal`'s table row for PAL uses the FPAL modes (`OS_VI_FPAL_*`), and `vfunc1` does not
  set `unkD03C` (the flag that unblanks the screen on the first buffer swap).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `applyVideoMode__12N64DrawState` | `vfunc1`: set the VI mode | vtable | matching | |
| `applyViFeatures__12N64DrawState` | VI special features from the flags | | matching | |
| `disableDitherFilter__12N64DrawState`, `enableDitherFilter__12N64DrawState` | `vfunc4`, `vfunc3`: dither filter off / on | vtable | matching | |
| `startRenderContext__12N64DrawState` | `vfunc10`: start or reset the render context | vtable | matching | |
| `_._12N64DrawState`, `__12N64DrawState` | destructor, constructor | | matching | |
| `clearUnblankOnSwap__12N64DrawState`…`getSchedulerCmdQueue__12N64DrawState` | `unkD03C`, the scheduler and its command queue | | matching | |
