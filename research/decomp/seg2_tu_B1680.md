# src/seg2/tu_B1680 — Unk_800B7B50, a menu item on another object's skeleton

## Summary
- Purpose: a menu item (tu_AFA30's `Unk_800B7570`, 0x184 bytes, made by the UI hub's
  `func_800DF190`) that places itself on the skeleton root of its object 9 (`func_800E7650(9)`)
  every draw (slot 27), then draws its caption at the item: "EOVAL" items (the shape name in
  `unk70`) write it one word per line in colour 5 (`func_800E7730`), others in colour 1. Its
  "BY", "SBBY" and "BYWV" objects play the boy's (0xBD) or the girl's (0xBF) animation from
  their object database (`func_800EB424`), chosen by `D_801274A0->unk18` (the character).
  Slots 60-62 send events 0x7A, 0x7B, 0x58 to `D_80127970` (`func_800D8A64`).
- Strings: "NULL" (unreferenced, stays a stub), "EOVAL", "BY", "SBBY", "BYWV".
- Data owned: `.rodata` "NULL", the literals of `func_800E92A0`/`func_800E94E8` (still asm),
  the vtable `_vt.12Unk_800B7B50` (77 words: the slot after 76 is junk).
- Types: `include/types/unk_800B7B50.h` (`#pragma interface` keeps the vtable asm until the
  renames); stand-ins `unk_800B7570.h` (U1's), changes to R3's `unk_800B8BC8.h`/`unk_800B9300.h`.
- Emission: the overrides in ROM order, the vtable, destructor and constructor, slots 24/26/57,
  then the empty slots 74..63 in reverse declaration order (an inline tail; written as ordinary
  bodies in ROM order).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800E92A0` | slot 27: place on object 9's skeleton root (offset 0 turned by its rotation, root scaled by the model's unk40, z + 0.1), base draw, caption | vtable | NON_MATCHING tier 1 (s0/s1) | |
| `func_800E94E8` | the character animation of "BY"/"SBBY"/"BYWV" items | slot 57 | NON_MATCHING tier 1 (s0/s1) | |
| `func_800E9628` | slot 62: animations 0xB7 (play) and 0x4D (blend), event 0x58 | vtable | matching | |
| `func_800E96F8`, `func_800E9738` | slots 61/60: events 0x7B/0x7A | vtable | matching | |
| `_._12Unk_800B7B50`, `__12Unk_800B7B50` | destructor, constructor (sets flags bit 0) | hub | NON_MATCHING tier 1: needs atlas names | `_._12Unk_800B7B50`, `__12Unk_800B7B50` |
| `func_800E97D8` | slot 24: base's | vtable | matching | |
| `func_800E97F4` | slot 26 (dt): the model's vfunc3(dt) | vtable | matching | |
| `func_800E9824` | slot 57: base's, then the model's animation 0 (flag 0x10000) and the character animation | vtable | matching | |
| `func_800E9880`..`func_800E98D8` | slots 74..63: empty or `return 1` | vtable | matching | |

## Reported to the coordinator
- Renames: `_._12Unk_800B7B50 -> _._12Unk_800B7B50`, `__12Unk_800B7B50 -> __12Unk_800B7B50`,
  `_vt.12Unk_800B7B50 -> _vt.12Unk_800B7B50` (auto).
