# src/seg3/cinema_image — the image scene element

## Summary
- Purpose: `CinemaImage` (vtable `_vt.11CinemaImage`), a `CinemaScreenElement`: draws the device's tiled texture named by token 0x4D
  (`GolRenderDevice::findTiledSurface__15GolRenderDevicePCc`), tinted by the element's colour while flag 0x100 is set.
- Strings: ": Unable to find image", `""` (`__assert`).
- Data owned: `.rodata`: the strings, the vtable.
- Cut from `cinema_screen_element` in pass 18 (evidence in its notes).
- Built `-O3`: every function is in the tail, the source in reverse ROM order.
- Types: `include/types/cinema_image.h`.
- Versions: none.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `drawContent__11CinemaImageP15GolRenderDevicellllff` | image vfunc9: draws the texture (`GolRenderDevice::vfunc30`) | vtable | matching | |
| `measure__11CinemaImagePlT1` | image vfunc8: the texture's size | vtable | matching | |
| `resetImage__11CinemaImage` | image reset (and the bases') | destructor | matching | |
| `bindImage__11CinemaImageP15GolRenderDevice` | finds the image on the device; asserts if missing | cinema_scene `bindImages__11CinemaScene` | matching | |
| `parseImage__11CinemaImageP13GolFileParserP11CinemaSceneP15GolRenderDevice` | parses the image's block | cinema_scene `readImages__11CinemaSceneP13GolFileParser` | matching | |
| `initImage__11CinemaImage` | image init | constructor | matching | |
| `_._11CinemaImage` | `CinemaImage` destructor | vtable | matching | |
| `__11CinemaImage` | `CinemaImage` constructor | cinema_scene | matching (asm label) | |
