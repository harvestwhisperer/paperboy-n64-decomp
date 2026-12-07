# src/seg3/tu_F5430 — the scene-element base class and the cinema player's bindings

## Summary
- Purpose: `Unk_801296E8`, the base of seg3's scene elements (vtable `_vt.12Unk_801296E8`, 7 slots):
  each element is attached to up to three world objects (any model, a model or bsp model, a
  jointed model), found by name while the cinema player (tu_F5C80) parses its `.ceb` file, or
  handed over by a movie event. Also `Unk_8012D934`, the player's named binding of an element,
  whose methods forward one kind of movie event each to the element.
- Strings: ": unable to find jointed model" (`D_80129690`, also seg3's load address for
  tu_885D0/tu_8660, so it stays a stub), ": unable to find model", ": unable to find bsp model",
  `""` (`__assert`).
- Data owned: `.rodata` only: the strings, the vtable `_vt.12Unk_801296E8` (stub: `#pragma interface`
  keeps the compiler from emitting it until the constructor and destructor carry their names),
  the 1.0f of `func_8012D2A4`; then 4 bytes of linker padding (`pad/seg3_8012972C`).
- Types: `include/types/unk_801296E8.h` (`Unk_801296E8`), `include/types/unk_8012D934.h`
  (`Unk_8012D934`, `Unk_8012D934_Event`).
- Versions: none.

The base virtuals form a chain: attaching a jointed model (vfunc6) falls back to vfunc5, then to
vfunc4, then to vfunc2 (start), each only while the element is not started; subclasses override
them to store the object first (`if (unk == NULL) unk = arg;`). vfunc7 stops the element.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8012D100` | parses tokens 0x5D/0x5E/0x5F: attaches the named jointed model / model / bsp model (asserts if missing); else a parse error | FA220, FAC90, FB9B0, FBD10 parsers | matching | `Unk_801296E8::ParseModel` (tentative) |
| `func_8012D2A4` | world directions of a joint's x and z axes | FA220 | matching | |
| `func_8012D3C8` | world position of a joint (scaled by the model's scale and radius) | FA220, FAC90 | matching | |
| `func_8012D4B4` | vfunc7: stop (empty) | vtable | matching | |
| `func_8012D4BC` | vfunc6(jointed): vfunc5 unless started | vtable | matching | |
| `func_8012D4F4` | vfunc5(entity): vfunc4 unless started | vtable | matching | |
| `func_8012D52C` | vfunc4(entity): vfunc2 unless started | vtable | matching | |
| `func_8012D564` | vfunc3(pos, a, b): vfunc2 unless started | vtable | matching | |
| `func_8012D59C` | vfunc2: start (empty) | vtable | matching | |
| `func_8012D5A4` | clears the attachments and `started` | constructor, subclasses' resets | matching | |
| `_._12Unk_801296E8` | destructor | subclasses' destructors | parked: matches; needs `_._12Unk_801296E8` | |
| `__12Unk_801296E8` | constructor | subclasses' constructors | matching (asm label; the vtable through `.set _vt...`) | |
| `func_8012D61C` | `started = FALSE` | — | matching | |
| `func_8012D624` | `started = TRUE` | — | matching | |
| `func_8012D630` | attach event: by kind, vfunc6 (2), vfunc5 (1, 3) or vfunc4 | F5C80 | matching | |
| `func_8012D700` | event: vfunc2 | F5C80 | matching | |
| `func_8012D750` | event: vfunc2 (same body) | F5C80 | matching | |
| `func_8012D7A0` | place event: vfunc3 with three vectors | F5C80 | matching | |
| `func_8012D848` | event naming an attach event: vfunc6 with its object, else vfunc2 | F5C80 | matching | |
| `func_8012D8D8` | event: vfunc2 (same body) | F5C80 | matching | |
| `func_8012D928` | sets `active` and the element | F5C80 | matching | |
| `__12Unk_8012D934` | binding constructor | F5C80 (`new[]`) | matching (asm label) | |

Each event method stops the element (vfunc7) instead while the binding is inactive.

## Open questions
- The event struct (`Unk_8012D934_Event`) is only what these methods read; its owner is the
  movie code (tu_10A650 / tu_F5C80).
- `D_80129690` is used by tu_885D0 and tu_8660 as seg3's start address: that is the segment's
  `.rodata` start (`seg3_VRAM`), not this string; with a segsym there, the string can become a
  literal.

## Reported to the coordinator
- Renames: `_._12Unk_801296E8 -> _._12Unk_801296E8`, `__12Unk_801296E8 -> __12Unk_801296E8`,
  `__12Unk_8012D934 -> __12Unk_8012D934`, `_vt.12Unk_801296E8 -> _vt.12Unk_801296E8` (auto).
