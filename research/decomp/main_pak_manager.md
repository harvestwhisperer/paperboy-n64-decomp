# src/main/pak_manager — PakManager, the Controller Pak manager

## Summary
- Purpose: `PakManager` (paperboy-n64's Boobook): the controller system, the game's company
  and game codes, one `PakSlot` pak file system (an `PakFileSystem`, paperboy-n64's
  Sugarglider) per port and the plugged-in bitmask from `osPfsIsPlug`. `attach__10PakManagerP19N64ControllerSystemUll`
  attaches it (each pak gets the manager, its port and whether it is plugged), `detachAll__10PakManager`
  detaches everything. Its vptr is at 0: it implements an interface of three pure virtuals
  (`PakManager_Base`), the destructor being its own fourth slot.
- Strings: none.
- Data owned: `.rodata` `_vt.10PakManager`, the local copy `_vt.7PakSlot` (made by
  the constructor), then 8 bytes of junk (a stale vtable entry `{0, destroyVoice__12MusSoundBankP13MusSoundVoice}`).
- Types: new `PakManager`, `PakManager_Base`, `PakSlot`
  (`include/types/pak_manager.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `getPak__10PakManagerl` | slot 3: port i's file system | matching, kept asm (key function, see below) | |
| `getPortCount__10PakManager` | slot 2: 4 ports | matching | |
| `detachAll__10PakManager` | slot 1: detach all | matching | |
| `isPlugged__10PakManagerl` | plugged bit of a port | matching | |
| `refreshPlugged__10PakManager` | refresh the plugged bitmask (`pfsIsPlug`) | matching | |
| `attach__10PakManagerP19N64ControllerSystemUll` | attach to a controller system with the codes | matching | |
| `_._10PakManager` | destructor: detach all, destroy the paks | matching | |
| `__10PakManager` | constructor | NON_MATCHING tier 2 | |
| `getGameCode__10PakManager`…`hasSystem__10PakManager` | accessors: game code, company code, system, has system | matching | |
| `_._7PakSlot` | local copy of `PakSlot`'s implicit destructor | asm (made with the constructor) | |

## Open questions
- The constructor matches once `PakFileSystem`'s constructor and destructor are not inline in
  its header: the ROM calls `__13PakFileSystem`/`_._13PakFileSystem`. Verified: with the two
  bodies moved out of the class into `src/main/pak_file_system.cpp` as `inline` definitions right
  after its includes (before every other inline body, so `pak_file_system`'s emission order is kept),
  `__10PakManager` and `_._7PakSlot` match. Until then the constructor is a draft, and
  `getPak__10PakManagerl` (the key function) stays asm too so that both vtables stay asm, in order.

## Reported to the coordinator
- `PakFileSystem` (pak_file_system): move its constructor and destructor bodies out of the class into
  `pak_file_system.cpp` (`inline`, before the other inline bodies); then drop the drafts here.
- `PakFileSystem_Sub` is a partial view of `PakManager` (`unk4` = `system`, the u16 at 0xA
  = the low half of `companyCode`, `gameCode` at 0xC): `PakFileSystem::unkC` should be an
  `PakManager*` (`attach__10PakManagerP19N64ControllerSystemUll` casts for now).
