# src/main/tu_318E0 — N64RenderContext, the N64 render device

## Summary
- Purpose: `N64RenderContext : GolRenderDevice` (paperboy-n64's name; 0xCD50 bytes), the device
  the N64 draw state (`Unk_800025D0::inner2`) renders through. It builds F3DEX2 display lists in
  two `Unk_8002BD80` buffers (`dl[frame]`), submits each frame as an `OSScTask` (`task[frame]`:
  rspboot + F3DEX2.NoN fifo, fifo buffer `D_8008CF10`, yield buffer `D_800ACF10`) to the
  scheduler's command queue and counts tasks in flight (`tasksPending`, `doneQueue`).
  - Frame: `vfunc23`/`func_80036D84` begin (wait for a free task, `func_80031FFC`: z-buffer clear
    through `zbuffer` (`Unk_80003A08`), colour image, optional fill, RSP/RDP init, camera,
    render-state caches), `vfunc60` ends and submits, `vfunc61` waits for all tasks.
  - Camera: `func_80031D18` (viewport and projection from an `N64Camera` into the `unkBA0`/
    `unk3A0` rings, perspective normalisation, scissor), `vfunc9` sets the camera, `vfunc24`/
    `func_80037000` re-apply it.
  - Entities: `vfunc35`/`vfunc43`/`vfunc44` draw a `GolModelEntity` (`func_80031170`: model
    matrix into the 640-entry `mtx` ring, billboard projection for vertex arrays of type 2/3,
    skeleton bones through `func_80037840`/`func_800379A0`, then the model's own draw calls,
    `Unk_80002C58`); `vfunc36` draws a tree-sorted entity (`func_8011DC28`'s front/back lists);
    `vfunc45` a billboard (`func_800383C0`, tu_38BD0); `vfunc37`/`vfunc39` draw with a callback
    (`Unk_80033FD8`) that gets transformed vertices (`func_800341F0`).
  - Materials: `func_80034F64` emits a material's render state (combine, render mode from the
    table `D_80003028`, alpha compare, texture filter, texture/TLUT loads) only where it changed
    since the last one (`unk130`..`unk150`, `unk14C` the last texture); `func_80034B58` the
    lights (`unk1140` ring of `Lights3`, ambient `unk2D40`, light colours `unk2D44`).
  - 2D: `vfunc26`..`vfunc32` set the full-screen scissor and call the font and blit routines
    (tu_18120, tu_2DC10); `vfunc34` draws one screen-space triangle; `func_80033528` loads a
    texture (called from tu_2D1C0/tu_2DC10).
  - `func_80036108` is a thread (started once by `func_80031B58`, the open call) that waits for
    the pre-NMI message and stops task submission (`D_80072C28`) and ROM reads.
- Data owned: `.rodata` float literals (scope `literal` once their function is C), the vtable,
  `D_80003018`/`func_80037824` (the compiler's local copy of `Unk_80003018`'s vtable and implicit
  destructor), `D_80003028` (64 render-mode words; the last 8 bytes of the piece are not part of
  it). `.data` `D_80072C20` (heap id), `D_80072C24` (thread started), `D_80072C28` (submit
  enabled), `D_80072C2C` (display list size), `D_80072C30` (ortho `Mtx`). `.bss` the RSP stack,
  fifo and yield buffers, the pre-NMI thread's queue, messages, `OSThread`, stack, `OSScClient`.
- Types: `N64RenderContext`, `N64RenderContext_Msg`, `Unk_80003018`, `Unk_80033FD8` (+ `_Batch`,
  `_Vertex`), `Unk_80033098`, `Unk_8011DC28_Node`, `Unk_80002AC8`, `Unk_800263C0` in
  `include/types/render/gol_render_device.h`; `N64Camera` (`types/camera/n64_camera.h`),
  `Unk_80002C58` (`types/unk_80002C58.h`), `Unk_800316E4` (`types/gol_model_entity.h`).
- Versions: `func_80036108` differs (`docs/version_diffs.md`); in `pal` its 1.0f literal lies
  after the vtable, so `pal` keeps its asm.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80030CE0` | reset all state, ortho matrix, display list size | ctor, `vfunc7` | matching | |
| `func_80030E88` | `vfunc43`: draw a model entity with two angles | vtable | NON_MATCHING tier 1 | |
| `func_80031170` | draw a model entity (billboard, skeleton) | `vfunc35`, `vfunc44`, Unk_80003560 | NON_MATCHING tier 2 | |
| `func_800316E4` | `vfunc36`: draw a tree-sorted entity | vtable | NON_MATCHING tier 2 | |
| `func_80031A0C` | `vfunc45`: draw a billboard | vtable | matching | |
| `func_80031B58` | open on a draw state and surface; z-buffer; start the pre-NMI thread | `Unk_800025D0::vfunc10` | matching | |
| `func_80031D18` | apply a camera into a display list | `func_80031FFC`, `vfunc24` | matching | |
| `func_80031FFC` | begin a frame | `vfunc23`, `func_80036D84` | matching | |
| `func_8003284C` | `vfunc60`: end the frame, submit the task | vtable | matching | |
| `func_80032CD0` | the nine surface formats (I4..CI8) | open | matching | |
| `func_80032FC0` | `vfunc57`: z-buffer on | vtable | matching | |
| `func_80033098` | `vfunc34`: one screen-space triangle | vtable | NON_MATCHING tier 1 | |
| `func_80033528` | load a texture into TMEM | tu_2D1C0, tu_2DC10 | NON_MATCHING tier 2 | |
| `func_80033FD8` | `vfunc37`: draw with a callback | vtable, `vfunc39` | NON_MATCHING tier 2 | |
| `func_800341F0` | transform vertices for the callback | (callbacks) | matching | |
| `func_8003471C`, `func_80034884` | scissor to the camera viewport / full surface | 2D slots | matching | |
| `func_800349E4` | `vfunc13`: add a light | vtable | matching | |
| `func_80034B58` | lights into the display list | `func_80034F64` | matching | |
| `func_80034F64` | material render state | z-buffer switches | NON_MATCHING tier 1 | |
| `func_80036108` | pre-NMI thread | `osCreateThread` | matching (`pal`: tier 2) | |
| `func_80036158`, `func_800361E8` | lighting off/on | model draws | matching | |
| `func_80036280`...`func_800363A0` | colour, vfunc46/47, callback hooks, `vfunc39`, `vfunc61` | | matching | |
| `func_80036420`...`func_80036878` | `vfunc32`..`vfunc26`: 2D draws | vtable | matching | |
| `func_8003692C`...`func_80036974` | `vfunc67`..`vfunc62`: format capabilities | vtable | matching | |
| `func_8003697C`, `func_80036AEC` | z-buffer off; on/off | | matching | |
| `func_80036A54`...`func_80036C00` | `vfunc6`, `vfunc52`, `vfunc2`, `func_80036BF4` (heap id), `vfunc8` | | matching | |
| `func_80036A68` | `vfunc1` | vtable | NON_MATCHING tier 1 (matches; waits for the vtable) | |
| `func_80036C18`, `func_80036D84`, `func_80036E64` | `vfunc23` begin frame, begin on a target, wait | | matching | |
| `func_80036EC4`...`func_80037104` | `vfunc53`..`vfunc56` (flags, colour dither), camera re-apply, `vfunc24` | | matching | |
| `func_80037208`...`func_80037598` | projection matrix, display lists, `vfunc7`, model matrix, `vfunc44`, `vfunc35`, `vfunc9`, `vfunc5`, dl size | | matching | |
| `_._16N64RenderContext` | destructor | | matching | |
| `__16N64RenderContext` | constructor | | NON_MATCHING tier 1 (matches; waits for the vtable) | |
| `func_800376D4`...`func_800377F8` | accessors, ring allocators | | matching | |
| `func_80037824` | local copy of `Unk_80003018`'s destructor | `D_80003018` | asm (compiler-generated) | |

## Open questions
- Whole-TU: as C, `vfunc1` emits `_vt.16N64RenderContext` after the literals and the constructor
  emits `D_80003018`/`func_80037824`; the ROM then has `D_80003028`, which the compiler emits only
  when a compiled function uses it, i.e. once `func_80034F64` matches. Under `NON_MATCHING` the
  TU compiles complete.
- `doneMsg` has a word-sized type (`sw`), unlike libultra's `OSScMsg`.
- `func_80031B58` passes the base of the pre-NMI thread's stack (`D_800ADD20`) as its top: the
  stack grows down over the `OSThread` before it (a bug; harmless while the thread uses little).
- The 0x234 word and `unk344` are unused padding as far as this TU goes.

## Reported to the coordinator
- `GolCameraBase::vfunc11` takes no argument (changed: `N64Camera`'s slot 11 ignores `$a1`).
- `N64Camera` (tu_2A930, W5): fields 0x230 projection, 0x270 device, 0x278 viewport, 0x288
  perspective normalisation (u16) are in `types/camera/n64_camera.h`; merge with W5's class.
- `Unk_80002C58` (the N64 model, tu_2F750, W3): the draw calls are declared as its methods in
  `types/unk_80002C58.h`; `Unk_80002AC8` (skeleton, tu_2EBF0, W3) is `Unk_80025E7C_Item` plus
  `unk10` bones of `GolTransform` from `unk18`; `WorldNode`/`SceneTarget` in
  `gol_camera_base.h` are `Unk_80025E7C_Item`/`GolModelEntity`.
- `GolMaterial::linked` is the material's texture (`GolSurface`), cast here.
- `GolSurface` probably had inline `u32` width/height accessors (`Surface_width`/`_height` here).

## Pass 3
- `func_80034F64` matches: the `gSPTexture` after a texture change takes the shifted width and
  height from locals (`u32 tw = Surface_width(tex) << 9; u32 th = ...`). With it, `vfunc1`
  (`func_80036A68`), the constructor and `func_80037824` compiled (stubs for
  `_vt.16N64RenderContext`, `D_80003018`, `D_80003028` dropped, an `obj_fit` pad of 8 bytes after
  the `.rodata`), us matches as a whole. pal does not: its `func_80036108` 1.0f literal lies
  between `_vt.16N64RenderContext` and `D_80003018` (the assembler's literal pool flushed at the
  vtable's section switch?), so all four stay parked until that is placed.
