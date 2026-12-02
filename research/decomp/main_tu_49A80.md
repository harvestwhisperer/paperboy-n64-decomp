# src/main/tu_49A80 — Unk_80005020, a SaveGameFile on a Controller Pak file

## Summary
- Purpose: `Unk_80005020` (paperboy-n64's `Penguin`): a `SaveGameFile` whose raw I/O goes
  through `N64ControllerSystem`'s `osPfs*` wrappers on the `Unk_800051A0` file system it was
  opened on (`unk30`) and a pak file number (`fileNo`). `vfunc17` splits the path into name and
  extension and allocates (write) or finds (read) the pak file, mapping `PFS_ERR_*` codes.
- Data owned: `.rodata` `_vt.12Unk_80005020`, junk (`pad/main_800050B8`).
- Types: `Unk_80005020` in `include/types/unk_80005020.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80048E80` | `vfunc17`: open/allocate the pak file | vtable | matching | |
| `seek__12Unk_80005020Ul`, `sync__12Unk_80005020` | | vtable | matching | |
| `rawWrite__12Unk_80005020Pvl`, `rawRead__12Unk_80005020PvlPl` | `pfsReadWriteFile` | vtable | matching | |
| `rawClose__12Unk_80005020` | forgets file and file system | vtable | matching | |
| `__12Unk_80005020`, `_._12Unk_80005020` | constructor, implicit destructor | | matching | |
