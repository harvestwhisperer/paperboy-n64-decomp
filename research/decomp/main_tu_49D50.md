# src/main/tu_49D50 — Unk_800050C0, the Controller Pak manager

## Summary
- Purpose: `Unk_800050C0` (paperboy-n64's Boobook): the controller system, the game's company
  and game codes, one `Unk_800050E8` pak file system (an `Unk_800051A0`, paperboy-n64's
  Sugarglider) per port and the plugged-in bitmask from `osPfsIsPlug`. `func_80049208`
  attaches it (each pak gets the manager, its port and whether it is plugged), `func_80049170`
  detaches everything. Its vptr is at 0: it implements an interface of three pure virtuals
  (`Unk_800050C0_Base`), the destructor being its own fourth slot.
- Strings: none.
- Data owned: `.rodata` `_vt.12Unk_800050C0`, the local copy `_vt.12Unk_800050E8` (made by
  the constructor), then 8 bytes of junk (a stale vtable entry `{0, func_8003F78C}`).
- Types: new `Unk_800050C0`, `Unk_800050C0_Base`, `Unk_800050E8`
  (`include/types/unk_800050C0.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `func_80049150` | slot 3: port i's file system | matching, kept asm (key function, see below) | |
| `func_80049168` | slot 2: 4 ports | matching | |
| `func_80049170` | slot 1: detach all | matching | |
| `func_800491D0` | plugged bit of a port | matching | |
| `func_800491E4` | refresh the plugged bitmask (`pfsIsPlug`) | matching | |
| `func_80049208` | attach to a controller system with the codes | matching | |
| `_._12Unk_800050C0` | destructor: detach all, destroy the paks | matching | |
| `__12Unk_800050C0` | constructor | NON_MATCHING tier 2 | |
| `func_800493B0`…`func_800493D4` | accessors: game code, company code, system, has system | matching | |
| `_._12Unk_800050E8` | local copy of `Unk_800050E8`'s implicit destructor | asm (made with the constructor) | |

## Open questions
- The constructor matches once `Unk_800051A0`'s constructor and destructor are not inline in
  its header: the ROM calls `__12Unk_800051A0`/`_._12Unk_800051A0`. Verified: with the two
  bodies moved out of the class into `src/main/tu_4A000.cpp` as `inline` definitions right
  after its includes (before every other inline body, so `tu_4A000`'s emission order is kept),
  `__12Unk_800050C0` and `_._12Unk_800050E8` match. Until then the constructor is a draft, and
  `func_80049150` (the key function) stays asm too so that both vtables stay asm, in order.

## Reported to the coordinator
- `Unk_800051A0` (tu_4A000): move its constructor and destructor bodies out of the class into
  `tu_4A000.cpp` (`inline`, before the other inline bodies); then drop the drafts here.
- `Unk_800051A0_Sub` is a partial view of `Unk_800050C0` (`unk4` = `system`, the u16 at 0xA
  = the low half of `companyCode`, `gameCode` at 0xC): `Unk_800051A0::unkC` should be an
  `Unk_800050C0*` (`func_80049208` casts for now).
