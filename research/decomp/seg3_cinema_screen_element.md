# src/seg3/cinema_screen_element — the screen scene element

## Summary
- Purpose: a class on the scene-element base `CinemaElement`:
  - `CinemaScreenElement` (vtable `_vt.19CinemaScreenElement`, abstract: slots 8 and 9 `__pure_virtual`): an element
    drawn on the screen. Its rectangle (position and size in screen fractions) starts from the
    file's values, moves by `vel` and grows by `grow` per second while running (flag 0x40); the
    first draw (flag 0x80) centres it in the camera's viewport on every axis the file left
    open, measuring the content through vfunc8. The draw (`draw__19CinemaScreenElementP15GolRenderDevice`, called by the
    cinema player cinema_scene) skips rectangles that leave the screen and hands the pixel
    rectangle and the content's scale to vfunc9.
- Data owned: `.rodata`: the jump table of `parseScreenToken__19CinemaScreenElementP13GolFileParserUlP11CinemaSceneP15GolRenderDevice`, the vtable.
- Cut from `cinema_image` in pass 18: `CinemaImage`'s strings and vtable follow this class's vtable at a 16-aligned address,
  its first function starts 16-aligned, and each half is in `-O3` order by itself (as one object the `.rodata` can't come out).
- Built `-O3`: the small functions stand in the source in reverse ROM order (constructor first); the vtable is compiled.
- Types: `include/types/cinema_screen_element.h`, `include/types/cinema_image.h`. cinema_text's text element
  `CinemaText` derives from `CinemaScreenElement` and uses its fields 0x48..0x53.
- Versions: none.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `parseScreenToken__19CinemaScreenElementP13GolFileParserUlP11CinemaSceneP15GolRenderDevice` | parses a screen-element token (0x43..0x4C, 0x66), else a parse error | image and text parsers | matching | |
| `draw__19CinemaScreenElementP15GolRenderDevice` | draws the element (lays it out first if needed) | F5C80 `drawScreen__11CinemaSceneP15GolRenderDevice` | matching | |
| `layout__19CinemaScreenElementP15GolRenderDeviceff` | centres the rectangle in the viewport where the file gave no value | `draw__19CinemaScreenElementP15GolRenderDevice` | matching | |
| `update__19CinemaScreenElementf` | update(dt): moves and grows the rectangle | F5C80 `update__11CinemaScenel` | matching | |
| `stop__19CinemaScreenElement` | vfunc7: stops (clears 0x40) | vtables | matching | |
| `begin__19CinemaScreenElement` | vfunc2: starts from the file's position and size | vtables | matching | |
| `resetScreen__19CinemaScreenElement` | clears the screen fields (destructor's copy) | destructor | matching | |
| `initScreen__19CinemaScreenElement` | clears the screen fields | constructor, subclasses | matching | |
| `_._19CinemaScreenElement` | `CinemaScreenElement` destructor | subclasses' destructors | matching | |
| `__19CinemaScreenElement` | `CinemaScreenElement` constructor | subclasses' constructors | matching (asm label) | |

## Open questions
- Flags 1/2 and 4/8 (tokens 0x45/0x46 vs 0x43/0x44) select per axis between a given position
  and centring; only 4 and 8 are tested here.
