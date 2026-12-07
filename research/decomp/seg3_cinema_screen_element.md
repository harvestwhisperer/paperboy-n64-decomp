# src/seg3/cinema_screen_element — the screen scene element and the image element

## Summary
- Purpose: two classes on the scene-element base `CinemaElement`:
  - `CinemaScreenElement` (vtable `_vt.19CinemaScreenElement`, abstract: slots 8 and 9 `__pure_virtual`): an element
    drawn on the screen. Its rectangle (position and size in screen fractions) starts from the
    file's values, moves by `vel` and grows by `grow` per second while running (flag 0x40); the
    first draw (flag 0x80) centres it in the camera's viewport on every axis the file left
    open, measuring the content through vfunc8. The draw (`draw__19CinemaScreenElementP15GolRenderDevice`, called by the
    cinema player cinema_scene) skips rectangles that leave the screen and hands the pixel
    rectangle and the content's scale to vfunc9.
  - `CinemaImage` (vtable `_vt.11CinemaImage`, ": Unable to find image"): draws the device's tiled
    texture named by token 0x4D (`GolRenderDevice::findTiledSurface__15GolRenderDevicePCc`), tinted by the element's
    colour while flag 0x100 is set.
- Strings: ": Unable to find image", `""` (`__assert`).
- Data owned: `.rodata`: the jump table of `parseScreenToken__19CinemaScreenElementP13GolFileParserUlP11CinemaSceneP15GolRenderDevice`, both vtables (stubs: the headers'
  `#pragma interface` keeps the compiler from emitting them while the constructors and
  destructors wait for their names), the strings.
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
| `_._19CinemaScreenElement` | `CinemaScreenElement` destructor | subclasses' destructors | parked: matches; needs `_._19CinemaScreenElement` | |
| `__19CinemaScreenElement` | `CinemaScreenElement` constructor | subclasses' constructors | matching (asm label) | |
| `drawContent__11CinemaImageP15GolRenderDevicellllff` | image vfunc9: draws the texture (`GolRenderDevice::vfunc30`) | vtable | matching | |
| `measure__11CinemaImagePlT1` | image vfunc8: the texture's size | vtable | matching | |
| `resetImage__11CinemaImage` | image reset (and the bases') | destructor | matching | |
| `bindImage__11CinemaImageP15GolRenderDevice` | finds the image on the device; asserts if missing | F5C80 `bindImages__11CinemaScene` | matching | |
| `parseImage__11CinemaImageP13GolFileParserP11CinemaSceneP15GolRenderDevice` | parses the image's block | F5C80 `readImages__11CinemaSceneP13GolFileParser` | matching | |
| `initImage__11CinemaImage` | image init | constructor | matching | |
| `_._11CinemaImage` | `CinemaImage` destructor | vtable | parked: matches; needs `_._11CinemaImage` | |
| `__11CinemaImage` | `CinemaImage` constructor | F5C80 | matching (asm label) | |

## Open questions
- Flags 1/2 and 4/8 (tokens 0x45/0x46 vs 0x43/0x44) select per axis between a given position
  and centring; only 4 and 8 are tested here.

## Reported to the coordinator
- Renames (auto): `_._19CinemaScreenElement -> _._19CinemaScreenElement`, `__19CinemaScreenElement -> __19CinemaScreenElement`,
  `_._11CinemaImage -> _._11CinemaImage`, `__11CinemaImage -> __11CinemaImage`,
  `_vt.19CinemaScreenElement -> _vt.19CinemaScreenElement`, `_vt.11CinemaImage -> _vt.11CinemaImage`.
