# src/main/pak_save_file — PakSaveFile, a SaveGameFile on a Controller Pak file

## Summary
- Purpose: `PakSaveFile` (paperboy-n64's `Penguin`): a `SaveGameFile` whose raw I/O goes
  through `N64ControllerSystem`'s `osPfs*` wrappers on the `PakFileSystem` file system it was
  opened on (`unk30`) and a pak file number (`fileNo`). `vfunc17` splits the path into name and
  extension and allocates (write) or finds (read) the pak file, mapping `PFS_ERR_*` codes.
- Data owned: `.rodata` `_vt.11PakSaveFile`, junk (`pad/main_800050B8`).
- Types: `PakSaveFile` in `include/types/pak_save_file.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `openPakFile__11PakSaveFileP13PakFileSystemPCcl` | `vfunc17`: open/allocate the pak file | vtable | matching | |
| `seek__11PakSaveFileUl`, `sync__11PakSaveFile` | | vtable | matching | |
| `rawWrite__11PakSaveFilePvl`, `rawRead__11PakSaveFilePvlPl` | `pfsReadWriteFile` | vtable | matching | |
| `rawClose__11PakSaveFile` | forgets file and file system | vtable | matching | |
| `__11PakSaveFile`, `_._11PakSaveFile` | constructor, implicit destructor | | matching | |
