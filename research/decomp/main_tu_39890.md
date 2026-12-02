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
  `tu_38440`), 7 `__12Unk_800BCC90` (0x2C, seg2 `tu_E5AB0`), 8 `N64Camera` (0x290, `tu_2A930`),
  9 `Unk_80003560` (0x140, `tu_3A950`, W4: a render device, vptr 0x12C), 10 `__12Unk_80002A78`
  (0x54, `tu_2DC10`, W2), 11 `__12Unk_80002A08` (0x50, `tu_2D1C0`, W2), 12 a `GolBillboard`
  subclass (0x68; local vtable copy `_vt.12Unk_800031C0`, its `vfunc20` is `func_80037FD0` in
  `tu_38BD0`, W4), 13 `Unk_80002AC8` (0x1C, `tu_2EBF0`, W3), 14 `__12Unk_800029A8` (0x28,
  `tu_2CD50`, W2). The vptr offsets the delete slots use: 0xEC, 8, 8, 0x48, 8, 0x28, 0x11C,
  0x12C, 0x4C, 0x3C, none (plain delete for 12), 8, 8.
- Strings: `""` (`__assert`).
- Data owned: `.rodata` `""` (`D_80003270`, now a literal), `_vt.12Unk_80003278`, `D_80003360`
  (`Unk_80000BF8`'s local vtable); `.data` `D_80074080`. `_vt.12Unk_800031C0` at the start of the
  piece is not this TU's (below).
- Types: `Unk_80000BF8`/`Unk_80003278` in `include/types/app.h`: every slot typed (slots 2-14
  return the class they create, 15-27 take it); `Unk_800BCC90` (seg2 `tu_E5AB0`'s class, size
  0x2C, vptr 0x28, constructor `__12Unk_800BCC90`) in `include/types/unk_800BCC90.h`, the minimum
  this TU needs.
- Emission: `vfunc1` is the key function; defining it emits the vtable, the implicit
  destructor `_._12Unk_80003278` and `Unk_80000BF8`'s inline destructor `func_8003947C` with
  its local vtable copy `D_80003360`. All 27 slots match; `vfunc1` stays parked
  (`NON_MATCHING`, matching under it, with the build matching) because `gen_c --check` cannot
  tell that an implicit destructor is defined while the TU still has a stub (`_vt.12Unk_800031C0`).

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_80038C90` | set the heap id | matching |
| `func_80038C9C`…`func_80038ED0` | slots 27-15: delete the object slot `k-13` made (virtual destructor; slot 25 a plain `delete`: `GolBillboard` has no destructor) | matching |
| `func_80038F00`…`func_800393BC` | slots 14-2: `new` under heap `D_80074080`, assert on failure | matching |
| `func_80039420` | `vfunc1`: the draw state | NON_MATCHING tier 1 (matches; key function, see above) |
| `_._12Unk_80003278`, `func_8003947C` | implicit destructor, `Unk_80000BF8`'s inline destructor | compiler-generated; match under `NON_MATCHING` |

## TU boundary
- `_vt.12Unk_800031C0` is `Unk_800031C0`'s vtable (0xB0 bytes: 21 slots), not a local copy: its key
  function `vfunc20` (`func_80037FD0`) is in `tu_38BD0`, which emits it after its literals
  (0.5, 1.0, 65536.0 end at 0x800031C0); this TU's `.rodata` then starts at 0x80003270
  (16-aligned) with `__assert`'s `""`, the usual first item. A local copy here would come after
  `""` with the other vtables. The C++ calls it `_vt.12Unk_800031C0` (`vfunc12` inlines the
  implicit constructor): aliased to `_vt.12Unk_800031C0` with `.set` until the rename.

## Reported to the coordinator
- `_vt.12Unk_800031C0 -> _vt.12Unk_800031C0` (tentative: vtable of `Unk_800031C0`), owner `tu_38BD0`
  (drop that header's `#pragma interface`, or an `INCLUDE_RODATA` at the end of `tu_38BD0.cpp`
  while `func_800383C0` is a draft). Then this TU drops its stub and the `.set` alias, `vfunc1`
  leaves `NON_MATCHING`, and the TU carries its `.data` (`D_80074080`).
- `gen_c --check`: an implicit destructor (`_._12Unk_80003278`) should count as defined when
  the TU defines a method of its class and emits the vtable, as a vtable does.
- Renames: `D_80003360 _vt.12Unk_80000BF8` and `func_8003947C _._12Unk_80000BF8` (local
  copies, scope static), as `tu_D730`'s copy is named.
