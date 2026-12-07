# src/main/pak_file_system — PakFileSystem, the Controller Pak file system

## Summary
- Purpose: `PakFileSystem` (paperboy-n64's `Otter`), the concrete `SaveFileSystem`: one
  controller port's `OSPfs`, driven through `N64ControllerSystem` (`unkC->unk4`). Init/repair,
  find, delete (by name or `FileInfo`), list (`vfunc9` fills a `FileInfo` from
  `osPfsFileState`), file and free-block counts. Every result goes through the same
  `PFS_ERR_*` → state mapping (`setStateFromPfsError__13PakFileSysteml`). `splitPath__13PakFileSystemPCcPcT2` splits "NAME.EXT" into the
  pak's 16-byte name and 4-byte extension.
- Data owned: `.rodata` six jump tables (the state mapping, inlined per method),
  `_vt.13PakFileSystem`, junk (`pad/main_800052DC`).
- Types: `PakFileSystem`, `PakFileSystem_Sub` in `include/types/pak_file_system.h`.
- Versions: identical code; pal's junk after the vtable differs.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `deleteFile__13PakFileSystemPCc` | `vfunc5`: delete a file by name | vtable | matching | |
| `deleteFileInfo__13PakFileSystemP8FileInfo` | `vfunc6`: delete a file by `FileInfo` | vtable | matching | |
| `getFreeBlocks__13PakFileSystemPl` | `vfunc8`: free blocks | vtable | matching | |
| `getFileInfo__13PakFileSystemlP8FileInfo` | `vfunc9`: file i's `FileInfo` | vtable | matching | |
| `getFileCounts__13PakFileSystemPlT1` | `vfunc7`: file counts | vtable | matching | |
| `splitPath__13PakFileSystemPCcPcT2` | split a path into pak name and extension (static) | | matching | |
| `findFile__13PakFileSystemPCc` | `vfunc4`: find a file | vtable | matching | |
| `detach__13PakFileSystem` | forgets the controller system | destructor | matching | |
| `setStateFromPfsError__13PakFileSysteml` | `PFS_ERR_*` → state | | matching | |
| `repair__13PakFileSystem` | `vfunc3`: repair id, then re-init | vtable | matching | |
| `mount__13PakFileSystem` | `vfunc2`: init the pak if present | vtable | matching | |
| `attach__13PakFileSystemP10PakManagerll` | attach to a controller system and port | | matching | |
| `_._13PakFileSystem`, `__13PakFileSystem` | destructor, constructor | | matching | |
| `getManager`, `getPfs`, `hasManager` | accessors (sub, `&pfs`, has sub) | | matching, emitted as `func_80049DA0__12Unk_800051A0` etc. | see below |

## Reported to the coordinator
- `getManager`/`getPfs`/`hasManager` are in-class inline bodies; the compiler emits
  them with mangled names (`func_80049DA0__12Unk_800051A0`, ...). They cannot keep the atlas
  names: an asm label on an inline non-virtual method makes cc1pln64 2.8.1 emit no vtable and
  none of the class's inline members (checked with this TU). Rename the rows to the mangled
  names (status auto).
