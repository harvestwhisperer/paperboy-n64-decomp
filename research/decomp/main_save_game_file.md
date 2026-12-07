# src/main/save_game_file — SaveGameFile, a buffered stream on a Controller Pak file system

## Summary
- Purpose: `SaveGameFile` (paperboy-n64's behaviour name), a `RomFile` whose open goes through
  an `PakFileSystem` (Controller Pak file system, `pak_file_system`): `openOnPak__12SaveGameFileP13PakFileSystemPCclll` resets the stream,
  calls the subclass's `vfunc17` to open the pak file, then (re)allocates the stream buffer from
  heap `gGolStreamHeapId`. `close` frees the buffer unless it was supplied (flag 0x20).
- Data owned: `.rodata` `_vt.12SaveGameFile`, then junk (`pad/main_800049B8`).
- Types: `SaveGameFile` in `include/types/save/save_game_file.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `close__12SaveGameFile` | frees the buffer, closes, clears state | vtable | matching | |
| `openOnPak__12SaveGameFileP13PakFileSystemPCclll` | `vfunc18`: open on a pak file system with a buffer | vtable | matching | |
| `open__12SaveGameFilePCcll` | returns 8 (path open unsupported) | vtable | matching | |
| `func_80045934` | returns 8 | | matching | |
| `_._12SaveGameFile` | destructor | | matching | |
