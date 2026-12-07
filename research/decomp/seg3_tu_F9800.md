# src/seg3/tu_F9800 — the screen scene element and the image element

## Summary
- Purpose: two classes on the scene-element base `Unk_801296E8`:
  - `Unk_80129AF0` (vtable `_vt.12Unk_80129AF0`, abstract: slots 8 and 9 `__pure_virtual`): an element
    drawn on the screen. Its rectangle (position and size in screen fractions) starts from the
    file's values, moves by `vel` and grows by `grow` per second while running (flag 0x40); the
    first draw (flag 0x80) centres it in the camera's viewport on every axis the file left
    open, measuring the content through vfunc8. The draw (`func_80131648`, called by the
    cinema player tu_F5C80) skips rectangles that leave the screen and hands the pixel
    rectangle and the content's scale to vfunc9.
  - `Unk_80129B60` (vtable `_vt.12Unk_80129B60`, ": Unable to find image"): draws the device's tiled
    texture named by token 0x4D (`GolRenderDevice::func_8002669C`), tinted by the element's
    colour while flag 0x100 is set.
- Strings: ": Unable to find image", `""` (`__assert`).
- Data owned: `.rodata`: the jump table of `func_801314D0`, both vtables (stubs: the headers'
  `#pragma interface` keeps the compiler from emitting them while the constructors and
  destructors wait for their names), the strings.
- Types: `include/types/unk_80129AF0.h`, `include/types/unk_80129B60.h`. tu_FB4B0's text element
  `Unk_80129D10` derives from `Unk_80129AF0` and uses its fields 0x48..0x53.
- Versions: none.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_801314D0` | parses a screen-element token (0x43..0x4C, 0x66), else a parse error | image and text parsers | matching | |
| `func_80131648` | draws the element (lays it out first if needed) | F5C80 `func_801308E8` | matching | |
| `func_80131828` | centres the rectangle in the viewport where the file gave no value | `func_80131648` | matching | |
| `func_801319CC` | update(dt): moves and grows the rectangle | F5C80 `func_8013038C` | matching | |
| `func_80131A40` | vfunc7: stops (clears 0x40) | vtables | matching | |
| `func_80131A54` | vfunc2: starts from the file's position and size | vtables | matching | |
| `func_80131AA4` | clears the screen fields (destructor's copy) | destructor | matching | |
| `func_80131AF0` | clears the screen fields | constructor, subclasses | matching | |
| `_._12Unk_80129AF0` | `Unk_80129AF0` destructor | subclasses' destructors | parked: matches; needs `_._12Unk_80129AF0` | |
| `__12Unk_80129AF0` | `Unk_80129AF0` constructor | subclasses' constructors | matching (asm label) | |
| `func_80131BC0` | image vfunc9: draws the texture (`GolRenderDevice::vfunc30`) | vtable | matching | |
| `func_80131C7C` | image vfunc8: the texture's size | vtable | matching | |
| `func_80131C98` | image reset (and the bases') | destructor | matching | |
| `func_80131CCC` | finds the image on the device; asserts if missing | F5C80 `func_80130F34` | matching | |
| `func_80131D48` | parses the image's block | F5C80 `func_8012FE28` | matching | |
| `func_80131E44` | image init | constructor | matching | |
| `_._12Unk_80129B60` | `Unk_80129B60` destructor | vtable | parked: matches; needs `_._12Unk_80129B60` | |
| `__12Unk_80129B60` | `Unk_80129B60` constructor | F5C80 | matching (asm label) | |

## Open questions
- Flags 1/2 and 4/8 (tokens 0x45/0x46 vs 0x43/0x44) select per axis between a given position
  and centring; only 4 and 8 are tested here.

## Reported to the coordinator
- Renames (auto): `_._12Unk_80129AF0 -> _._12Unk_80129AF0`, `__12Unk_80129AF0 -> __12Unk_80129AF0`,
  `_._12Unk_80129B60 -> _._12Unk_80129B60`, `__12Unk_80129B60 -> __12Unk_80129B60`,
  `_vt.12Unk_80129AF0 -> _vt.12Unk_80129AF0`, `_vt.12Unk_80129B60 -> _vt.12Unk_80129B60`.
