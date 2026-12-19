# src/main/boot_ctors — the static constructor and destructor runners

## Summary
- Purpose: call every function of the linker-built lists `link/main_ctors` (`D_80005F40`) and `link/main_dtors` (`D_80005F90`, ending at
  `addr_80005FD0`), one 0x10 slot per object.
- TU boundary (pass 19): cut from `boot` without a pad, at a 16-aligned address: `mainproc` calls both, which `-O3` would inline in one object.
- Data owned: none. Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `Boot_RunDestructors` | runs the static destructors | main thread | matching | |
| `Boot_RunConstructors` | runs the static constructors | main thread | matching | |
