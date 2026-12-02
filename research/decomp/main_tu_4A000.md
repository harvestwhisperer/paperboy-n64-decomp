# src/main/tu_4A000 — Unk_800051A0, the Controller Pak file system

## Summary
- Purpose: `Unk_800051A0` (paperboy-n64's `Otter`), the concrete `Unk_800048D0`: one
  controller port's `OSPfs`, driven through `N64ControllerSystem` (`unkC->unk4`). Init/repair,
  find, delete (by name or `FileInfo`), list (`vfunc9` fills a `FileInfo` from
  `osPfsFileState`), file and free-block counts. Every result goes through the same
  `PFS_ERR_*` → state mapping (`func_80049B58`). `func_80049980` splits "NAME.EXT" into the
  pak's 16-byte name and 4-byte extension.
- Data owned: `.rodata` six jump tables (the state mapping, inlined per method),
  `_vt.12Unk_800051A0`, junk (`pad/main_800052DC`).
- Types: `Unk_800051A0`, `Unk_800051A0_Sub` in `include/types/unk_800051A0.h`.
- Versions: identical code; pal's junk after the vtable differs.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80049400` | `vfunc5`: delete a file by name | vtable | matching | |
| `func_8004954C` | `vfunc6`: delete a file by `FileInfo` | vtable | matching | |
| `func_800496DC` | `vfunc8`: free blocks | vtable | matching | |
| `func_80049790` | `vfunc9`: file i's `FileInfo` | vtable | matching | |
| `func_800498B8` | `vfunc7`: file counts | vtable | matching | |
| `func_80049980` | split a path into pak name and extension (static) | | matching | |
| `func_80049A74` | `vfunc4`: find a file | vtable | matching | |
| `func_80049B50` | forgets the controller system | destructor | matching | |
| `func_80049B58` | `PFS_ERR_*` → state | | matching | |
| `func_80049BC8` | `vfunc3`: repair id, then re-init | vtable | matching | |
| `func_80049C24` | `vfunc2`: init the pak if present | vtable | matching | |
| `func_80049CC4` | attach to a controller system and port | | matching | |
| `_._12Unk_800051A0`, `__12Unk_800051A0` | destructor, constructor | | matching | |
| `func_80049DA0`, `func_80049DAC`, `func_80049DB4` | accessors (sub, `&pfs`, has sub) | | matching, emitted as `func_80049DA0__12Unk_800051A0` etc. | see below |

## Reported to the coordinator
- `func_80049DA0`/`func_80049DAC`/`func_80049DB4` are in-class inline bodies; the compiler emits
  them with mangled names (`func_80049DA0__12Unk_800051A0`, ...). They cannot keep the atlas
  names: an asm label on an inline non-virtual method makes cc1pln64 2.8.1 emit no vtable and
  none of the class's inline members (checked with this TU). Rename the rows to the mangled
  names (status auto).
