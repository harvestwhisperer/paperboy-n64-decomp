# src/main/save_file_system — SaveFileSystem, the Controller Pak file-system base

## Summary
- Purpose: `SaveFileSystem` (paperboy-n64's `Sentry`): an abstract file-system front end with a
  state code (`state`, 0x0) and an error flag (0x4). Four virtuals return 6 (unsupported); the
  rest are pure. The state setters (`setMode12`…`setMode19`) store the codes that
  `PakFileSystem` (`pak_file_system`) maps from libultra's `PFS_ERR_*` results.
- Data owned: `.rodata` `_vt.14SaveFileSystem`.
- Types: `SaveFileSystem`, `FileInfo` in `include/types/save_file_system.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `deleteFileInfo__14SaveFileSystemP8FileInfo` | `vfunc6`: returns 6 | vtable | matching | |
| `getFileInfo__14SaveFileSystemlP8FileInfo` | `vfunc9`: returns 6 | vtable | matching | |
| `getFreeBlocks__14SaveFileSystemPl` | `vfunc8`: returns 6 | vtable | matching | |
| `getFileCounts__14SaveFileSystemPlT1` | `vfunc7`: returns 6 | vtable | matching | |
| `_._14SaveFileSystem` | destructor | | matching | |
| `__14SaveFileSystem` | constructor: clears state and flag | `PakFileSystem` | matching | |
| `clearFlag__14SaveFileSystem`…`reset__14SaveFileSystem` | flag/state accessors and setters | | matching | |
