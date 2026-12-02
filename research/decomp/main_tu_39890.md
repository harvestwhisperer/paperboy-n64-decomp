# src/main/tu_39890 — Unk_80003278, the N64 platform object and its factory

## Summary
- Purpose: `Unk_80003278` (global instance `D_80079460`, built by `tu_D730`'s static init) is
  the N64 platform: it embeds the draw state (`Unk_800025D0` at 8; `vfunc1` returns it; this
  is `Unk_80000B78::inner`, whose `subA8` was the same member) and is a factory: slots 2-14
  create the platform objects with `new` under heap `D_80074080` (`func_80038C90` sets it) and
  assert on failure; slots 15-27 delete them in mirror order (slot `15+k` deletes what slot
  `2+k` creates). Created classes (size, constructor, owner): 2 `Unk_80003AD8` (0x118,
  `tu_3C030`, W3), 3 `Unk_800034F8` (0x20, `tu_3A620`, W2), 4 `__12Unk_80002BC8` (0x20,
  `tu_2F430`, W3), 5 `__12Unk_80002C58` (0x58, `tu_2F750`, W3), 6 `Unk_80003140` (0x1C,
  `tu_38440`), 7 `func_8011EFD8` (0x2C, seg2 `tu_E5AB0`), 8 `N64Camera` (0x290, `tu_2A930`),
  9 `Unk_80003560` (0x140, `tu_3A950`, W4: a render device, vptr 0x12C), 10 `func_8002DFA8`
  (0x54, `tu_2DC10`, W2), 11 `__12Unk_80002A08` (0x50, `tu_2D1C0`, W2), 12 a `GolBillboard`
  subclass (0x68; local vtable copy `D_800031C0`, its `vfunc20` is `func_80037FD0` in
  `tu_38BD0`, W4), 13 `Unk_80002AC8` (0x1C, `tu_2EBF0`, W3), 14 `__12Unk_800029A8` (0x28,
  `tu_2CD50`, W2). The vptr offsets the delete slots use: 0xEC, 8, 8, 0x48, 8, 0x28, 0x11C,
  0x12C, 0x4C, 0x3C, none (plain delete for 12), 8, 8.
- Strings: `""` (`__assert`).
- Data owned: `.rodata` `D_800031C0` (the subclass's local vtable), `""`,
  `_vt.12Unk_80003278`, `D_80003360` (`Unk_80000BF8`'s local vtable); `.data` `D_80074080`.
- Types: `Unk_80000BF8`/`Unk_80003278` in `include/types/app.h` (layout fixed, slot types for
  the camera and `Unk_80003140`).
- Emission: `vfunc1` is the key function; defining it emits the vtable, the implicit
  destructor `_._12Unk_80003278` and `Unk_80000BF8`'s inline destructor `func_8003947C` with
  its local vtable copy `D_80003360` (all three match under `NON_MATCHING`). So the TU can only
  switch to C++ as a whole, once the 22 slots that construct or delete other workers' classes
  are written.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_80038C90` | set the heap id | matching |
| `func_80038DB0`, `func_80038E10` | delete a camera / an `Unk_80003140` | NON_MATCHING tier 1 (code matches) |
| `func_8003922C`, `func_80039164` | new `Unk_80003140` / `N64Camera` | NON_MATCHING tier 1 (code matches) |
| `func_80039420` | `vfunc1`: the draw state | NON_MATCHING tier 1 (key function) |
| `_._12Unk_80003278`, `func_8003947C` | implicit destructor, `Unk_80000BF8`'s inline destructor | compiler-generated; match under `NON_MATCHING` |
| the other 20 slots | create/delete other workers' classes | asm (need those classes) |

## Reported to the coordinator
- Renames: `D_80003360 _vt.12Unk_80000BF8` and `func_8003947C _._12Unk_80000BF8` (local
  copies, scope static), as `tu_D730`'s copy is named.
