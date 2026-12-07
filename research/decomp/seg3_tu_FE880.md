# src/seg3/tu_FE880 — Unk_8012A510, the name-entry field and its keys

## Summary
- Purpose: a menu item (tu_AFA30's `Unk_800B7570`, 0x1A4 bytes, the UI hub's kind 3, made by
  `func_800DF25C`) used both as the text field of the name-entry screen and as its keys. A key
  has a link 8 (the field): pressing it (slot 62) appends its caption to the field
  (`func_80136DE4`, up to 10 letters), "\x27" deletes the last letter (`func_80136DBC`),
  "\x26" adds a space and " END" ends the entry (`func_80136910`). Drawing (slot 27) shows a
  key's caption ("\xNN": the character of decimal code NN, via `atoi`/`sprintf("%c")`) or the
  field's `name`. Focus plays animations 0xC2/0xC3 and sound 0xEC and clears the entry; losing
  it plays 0xC4/0x4D; pressing plays 0xB7/0x4D and sound 0xED.
- Ending the entry (`func_80136910`) looks at the element that opened the screen
  (`D_80128010->prevFocus`): "SCEC" checks a secret code with the cheat table `D_80128620`
  (sound 0x104 and "SCOK" shown, or sound 0xFB and "SCNO"), applies it (`func_800E801C` after);
  "NGN" stores the player's name (`D_801274A0->func_800CE8E0`) as the opener's caption and, for
  "PAPERBOY" or "PAPERGIRL", switches the character (`func_800CE8AC(0/1)`), animates "BY" and
  "BYWV" and steps "NGG"'s options; any other opener takes the name as its caption.
- Strings: "NULL" (stub), "" (the `\xNN` number buffer), "%c", " END", "\\x27", "\\x26", " ",
  "SCEC", "SCOK", "SCNO", "NGN", "PAPERBOY", "BY", "BYWV", "NGG", "PAPERGIRL".
- Data owned: `.rodata` "NULL", the literals, the vtable `_vt.12Unk_8012A510` (stub; the two words after
  its 76 slots, 10.0f and 45.0f, are junk inside the stub).
- Types: `include/types/unk_8012A510.h`. `func_80136DA0` (the tu_A2C70 call in
  `func_800DDCA4`) is now `Unk_8012A510::func_80136DA0`; the TU's header `tu_FE880.h` is gone.
- Bug: slot 27 sets the text colour to 5 while focused and then to 1 unconditionally.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80136550` | slot 60: gains the focus | vtable | matching | |
| `func_80136644` | slot 27: draws the caption or the name | vtable | matching | |
| `func_80136790` | slot 62: pressed; edits the field | vtable | matching | |
| `func_80136910` | ends the entry ("SCEC", "NGN", others) | slot 62 | NON_MATCHING tier 1 (s0/s2) | |
| `func_80136D6C` | one letter less | `func_80136DBC` | matching | |
| `func_80136D84` | sets `name2` | | matching | |
| `func_80136DA0` | sets `name` | tu_A2C70 `func_800DDCA4` | matching | |
| `func_80136DBC` | deletes the last letter | slot 62 | matching | |
| `func_80136DE4` | appends text (fewer than 10 letters) | slot 62 | matching | |
| `func_80136E44` | the caption (`props->text`) | slots 27, 62 | matching | |
| `func_80136E50` | slot 61: loses the focus | vtable | matching | |
| `_._12Unk_8012A510` | destructor | vtable | NON_MATCHING tier 1: needs its atlas name | `_._12Unk_8012A510` |
| `__12Unk_8012A510` | constructor | `func_800DF25C` | NON_MATCHING tier 1: needs the vtable's name | `__12Unk_8012A510` |
| `func_80136F68`, `func_80136F70`, `func_80136F78` | slots 63, 65, 67: `return 1` | vtable | matching | |
| `func_80136F80` | slot 69: sets `unk19C` when the hub's `func_800DE7A0` finds a link | vtable | matching | |
| `func_80136FC0`, `func_80136FDC`, `func_8013700C` | slots 24, 26, 57 | vtable | matching | |
| `func_80137080`..`func_801370A8` | `unk19C` 0/1, `len`, `name`, `len++` | (none) | matching | |
| `func_801370B8`..`func_801370F0` | slots 74..64: empty | vtable | matching | |

## Reported to the coordinator
- Renames: `_._12Unk_8012A510 -> _._12Unk_8012A510`, `__12Unk_8012A510 -> __12Unk_8012A510`,
  `_vt.12Unk_8012A510 -> _vt.12Unk_8012A510` (auto).
