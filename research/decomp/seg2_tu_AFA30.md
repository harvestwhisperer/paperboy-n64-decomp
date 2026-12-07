# src/seg2/tu_AFA30 — the UI element base class

## Summary
- Purpose: `Unk_800B7570`, the base of every menu/HUD element (constructor `__12Unk_800B7570`,
  vtable `_vt.12Unk_800B7570`, 76 slots, 0x184 bytes). It derives from tu_C2F00's `Unk_800B9300`, which
  derives from tu_BFF50's world object `Unk_800B8BC8` (through `Unk_800B4700`). It adds a
  name (0x150), eleven links to other elements (0x158; `func_800E7650` looks a link up by the
  name its record gives, on first use) and seventeen virtuals: fifteen pure ones the screen
  manager (tu_A2C70) calls for focus changes and pad actions, and two that play an animation
  by id (0x4D, 0xB8). Subclasses: tu_9F5C0 (`D_800B5968`), tu_9F7C0 (`_vt.12Unk_800B5BF0`), tu_AEDE0
  (`_vt.12Unk_800B72C0`), tu_B1680 (`_vt.12Unk_800B7B50`), tu_B1CC0 (`_vt.12Unk_800B7DD8`), seg3 (`_vt.12Unk_8012B938`, ...).
- Strings: `D_800B7540` ("NULL", "OPMM", "SCD", "CCD", "SND", "END": no reference; literals of
  inline members of headers this TU includes, like the "NULL" at the head of tu_A2C70's
  `.rodata`), " END" (end-of-list marker in a record's text), "EB1", the delimiters " \n".
- Data owned: `.rodata` the vtable `_vt.12Unk_800B7570` (kept asm: `#pragma interface` in
  `unk_800B7570.h`), floats 0.5 and 1.5 (`func_800E7730`, after the vtable).
- Types: `include/types/unk_800B7570.h`; the properties block (`Unk_800B8BC8::props`) is
  `Unk_800F1B78_Props` (`unk_800F1B78_props.h`). The element kind is `Unk_800C79C0::unk64`
  (`desc`); the model's animation ids are `((Unk_800BC418*)obj)->data`, tu_B3770's
  `Unk_800EB3C8`. `func_800E7958`/`7974` (Props4's vector at 0x7C), `func_800E7990`/`7998` (the
  block's `hidden` and colour) and `func_800E7A18` (Props2's option index) are methods of the
  properties block, not of the element: every caller passes a block (`obj->props`,
  `rec->props`) in `$a0`.
- Versions: identical code.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800E7650` | link `slot` (lazy lookup by name); a kind-3 element that ends a list goes "back" to the screen manager's previous screen | tu_A2C70, subclasses | matching | `Unk_800B7570::getLink` (tentative) |
| `func_800E7730` | write text line by line (split at ' '/'\n'), centred | subclasses | NON_MATCHING tier 1: matches, layout | |
| `func_800E787C` | set the name at 0x150 (not "EB1") | tu_A2C70 | NON_MATCHING tier 1: matches, layout | |
| `func_800E78D8` | show this element and the ones after it | subclasses | NON_MATCHING tier 1 | |
| `func_800E7918` | hide them | subclasses | NON_MATCHING tier 1 | |
| `func_800E7958`, `func_800E7974` | set/get the Vec3f at 0x7C | | matching | |
| `func_800E7990` | set 0x50 | | matching | |
| `func_800E7998` | set the four bytes at 0x4B (a colour) | | matching | |
| `func_800E79BC` | the record | tu_A2C70 | matching | |
| `func_800E79C8` | whether links[8] is a kind-8 element | | NON_MATCHING tier 2 | |
| `func_800E7A04` | whether this is a kind-8 element | tu_A2C70 | matching | |
| `func_800E7A18` | step the byte counter 0x55 modulo 0x54 | | matching | |
| `func_800E7A40` | clear the links | | matching | |
| `_._12Unk_800B7570` | destructor | vtable, subclasses | NON_MATCHING tier 1: matches, needs names | `_._12Unk_800B7570` |
| `__12Unk_800B7570` | constructor | subclasses | matching (asm label) | `__12Unk_800B7570` |
| `func_800E7AE0` | vfunc27: `Unk_800B8BC8::vfunc27` (skips Unk_800B9300's) | vtable | matching | |
| `func_800E7AFC` | play the animation with id `id`, if the model has it | | matching | |
| `func_800E7B84`, `func_800E7C0C` | vfunc76/vfunc75: the same for ids 0x4D, 0xB8 | vtable | matching | |
| `func_800E7C94`, `func_800E7CB0` | vfunc24, vfunc26: call Unk_800B9300's | vtable | matching | |
| `func_800E7CCC` | vfunc57: Unk_800B9300's, then clear 0x14C | vtable | matching | |

## Open questions
- The pure virtuals' meanings (focus in/out, actions 0..17 of `Unk_800B6950::func_800DD8D8`).
- `Unk_800B8BC8` 0x4B..0x55 lie inside its tu_D9670 member at 0x38 (constructor
  `__12Unk_801113AC`); that member's layout decides their names.
- Matching the whole TU (the vtable compiled) needs the bodies from `func_800E7730` on to be
  inline in reverse order (its floats follow the vtable), which needs every one of them to match.

## Reported to the coordinator
- Renames: `_vt.12Unk_800B7570 _vt.12Unk_800B7570`, `_._12Unk_800B7570 _._12Unk_800B7570`,
  `__12Unk_800B7570 __12Unk_800B7570` (auto; then delete the `.set` alias in `tu_AFA30.cpp` and
  un-park the destructor once `_._12Unk_800B9300` is `_._12Unk_800B9300`).
- New skeleton headers for classes other workers own: `unk_800B8BC8.h` (tu_BFF50),
  `unk_800B9300.h` (tu_C2F00), `unk_800B85A8.h` (tu_B38C0); `Unk_801158A8` (tu_DBE20) got
  fields 0x8/0xC/0x14 and three methods.
