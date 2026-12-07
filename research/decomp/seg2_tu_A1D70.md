# src/seg2/tu_A1D70 — headline lists (Unk_800DA074) and their entries (Unk_800D9EF4)

## Summary
- Purpose: the named lists of `headline.hdb` (read by tu_4ACE0's `func_8004A0E0`, one list per
  level, kept in tu_A2470's `Unk_800DA834`) and the picking of the next headline from a list.
- An entry (`Unk_800D9EF4`, 0x14 bytes): a kind (0x101..0x107), a value (the headline's
  number), a used flag, a condition key (0..11) and an operand (`value2`, s8).
- A list (`Unk_800DA074`, 0x14 bytes): the entries (`new[]`), their count (u8), the kind it
  picks next (0x101 when built; tu_A2470 moves it on), an 8-character name.
- Strings: none. Data: the three jump tables of the two pickers; `D_800B612C` (us only) is a
  junk word ("TARG") after the last one.
- Types: `include/types/unk_800da074.h`.
- Versions: identical code.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800D9990` | whether entry i's condition holds: key 0 always; 1..11 test the save/progress object `D_801274A0` (+4 mode 1/2, +0x18, +0x20[] per-item flags, a block at +0x90) and the headlines' unk84 (kind 0x102); key 9 asks `D_80128720` (`func_800F6A30`, then its +0xB14 < 50) | `func_800D9B94` | asm: needs fields of `D_801274A0`'s class (L's `Unk_800CE964`), see below | |
| `func_800D9B94` | picks the first unused entry of a kind whose condition holds, marks it used, returns its value; kinds 0x105/0x106 only one time in four (random table); 0x102 only the one whose value is the headlines' unk84; 0x107: a random general headline (`func_800DA5C0`) | `Unk_800DA834::func_800DA090` | NON_MATCHING tier 2: the constant 1 of the stores is not kept in a saved register | |
| `_._12Unk_800D9EF4`, `__12Unk_800D9EF4` | entry destructor (empty), constructor (kind 0x100, value2 -1) | `new[]`/`delete[]` below | NON_MATCHING tier 1: match, need their atlas names | `_._12Unk_800D9EF4`, `__12Unk_800D9EF4` |
| `func_800D9F18` | entry i | tu_4ACE0, tu_A2470 | matching | |
| `func_800D9F34` | frees the entries | `Unk_800DA834::func_800DA6A8` | matching | |
| `func_800D9FAC` | empty | none | matching | |
| `func_800D9FB4` | allocates count entries | `Unk_800DA834::func_800DA770` | matching | |
| `_._12Unk_800DA074`, `__12Unk_800DA074` | list destructor (empty), constructor | tu_A2470 | NON_MATCHING tier 1: match, need their atlas names | `_._12Unk_800DA074`, `__12Unk_800DA074` |

## Open questions
- The fields of `D_801274A0` that `func_800D9990` reads: +0x04 (s32, 1 or 2), +0x18 (s32, 0/1),
  +0x20 (u32 per item, indexed by the u8 at +0x91), and a block at +0x90: +0x91 (u8, compared
  with `value2`), +0x92 (u8, == 3), +0x94 (s32), +0x98 (s32), +0x9C (s32), +0xA0 (u8, == 100).
  The class is L's (`Unk_801274A0`, merged into `Unk_800CE964` this pass).

## Reported to the coordinator
- Renames: `_._12Unk_800D9EF4 -> _._12Unk_800D9EF4`, `__12Unk_800D9EF4 -> __12Unk_800D9EF4`,
  `_._12Unk_800DA074 -> _._12Unk_800DA074`, `__12Unk_800DA074 -> __12Unk_800DA074` (auto; the
  compiler's names). Then the four drafts become plain C++ and the `.set` aliases go.
- Fields of `D_801274A0`'s class needed by `func_800D9990` (above).
