# src/seg3/menu_name_entry — MenuNameEntry, the name-entry field and its keys

## Summary
- Purpose: a menu item (ui_element's `UiElement`, 0x1A4 bytes, the UI hub's kind 3, made by
  `makeNameEntry__9UiManagerP12ObjectRecord`) used both as the text field of the name-entry screen and as its keys. A key
  has a link 8 (the field): pressing it (slot 62) appends its caption to the field
  (`appendText__13MenuNameEntryPCc`, up to 10 letters), "\x27" deletes the last letter (`deleteLetter__13MenuNameEntry`),
  "\x26" adds a space and " END" ends the entry (`finishEntry__13MenuNameEntry`). Drawing (slot 27) shows a
  key's caption ("\xNN": the character of decimal code NN, via `atoi`/`sprintf("%c")`) or the
  field's `name`. Focus plays animations 0xC2/0xC3 and sound 0xEC and clears the entry; losing
  it plays 0xC4/0x4D; pressing plays 0xB7/0x4D and sound 0xED.
- Ending the entry (`finishEntry__13MenuNameEntry`) looks at the element that opened the screen
  (`gUiManager->prevFocus`): "SCEC" checks a secret code with the cheat table `gCheatCodes`
  (sound 0x104 and "SCOK" shown, or sound 0xFB and "SCNO"), applies it (`showCodes__10CheatCodes` after);
  "NGN" stores the player's name (`gGameSettings->setName__12GameSettingsPCc`) as the opener's caption and, for
  "PAPERBOY" or "PAPERGIRL", switches the character (`setGirl__12GameSettingsl(0/1)`), animates "BY" and
  "BYWV" and steps "NGG"'s options; any other opener takes the name as its caption.
- Strings: "NULL" (of an unused inline function), "" (the `\xNN` number buffer), "%c", " END", "\\x27", "\\x26", " ",
  "SCEC", "SCOK", "SCNO", "NGN", "PAPERBOY", "BY", "BYWV", "NGG", "PAPERGIRL".
- Data owned: `.rodata` "NULL", the literals, the vtable `_vt.13MenuNameEntry` (the two words after
  it, 10.0f and 45.0f, are linker junk: `pad/seg3_8012A778`).
- Types: `include/types/menu_name_entry.h`. `setName__13MenuNameEntryPCc` (the ui_manager call in
  `enterScreen__9UiManagerP9UiElement`) is now `MenuNameEntry::setName__13MenuNameEntryPCc`; the TU's header `menu_name_entry.h` is gone.
- Bug: slot 27 sets the text colour to 5 while focused and then to 1 unconditionally.
- Emission: built `-O3` (`O3_SRCS`): `focusIn`, `render`, `select`, `finishEntry` in place, the rest after the vtable in
  reverse source order. `focusIn` is in place only with its world object read through `getWorldObject`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `focusIn__13MenuNameEntry` | slot 60: gains the focus | vtable | matching | |
| `render__13MenuNameEntry` | slot 27: draws the caption or the name | vtable | matching | |
| `select__13MenuNameEntry` | slot 62: pressed; edits the field | vtable | matching | |
| `finishEntry__13MenuNameEntry` | ends the entry ("SCEC", "NGN", others) | slot 62 | matching | |
| `decLength__13MenuNameEntry` | one letter less | `deleteLetter__13MenuNameEntry` | matching | |
| `setName2__13MenuNameEntryPCc` | sets `name2` | | matching | |
| `setName__13MenuNameEntryPCc` | sets `name` | ui_manager `enterScreen__9UiManagerP9UiElement` | matching | |
| `deleteLetter__13MenuNameEntry` | deletes the last letter | slot 62 | matching | |
| `appendText__13MenuNameEntryPCc` | appends text (fewer than 10 letters) | slot 62 | matching | |
| `getCaption__13MenuNameEntry` | the caption (`props->text`) | slots 27, 62 | matching | |
| `focusOut__13MenuNameEntry` | slot 61: loses the focus | vtable | matching | |
| `_._13MenuNameEntry` | destructor | vtable | matching | `_._13MenuNameEntry` |
| `__13MenuNameEntry` | constructor | `makeNameEntry__9UiManagerP12ObjectRecord` | matching | `__13MenuNameEntry` |
| `pressRight__13MenuNameEntry`, `pressLeft__13MenuNameEntry`, `pressUp__13MenuNameEntry` | slots 63, 65, 67: `return 1` | vtable | matching | |
| `pressDown__13MenuNameEntry` | slot 69: sets `unk19C` when the hub's `getChild__9UiManagerP9UiElement` finds a link | vtable | matching | |
| `release__13MenuNameEntry`, `advance__13MenuNameEntryl`, `reset__13MenuNameEntry` | slots 24, 26, 57 | vtable | matching | |
| `func_80137080`..`incLength__13MenuNameEntry` | `unk19C` 0/1, `len`, `name`, `len++` | (none) | matching | |
| `pressCRight__13MenuNameEntry`..`releaseRight__13MenuNameEntry` | slots 74..64: empty | vtable | matching | |
