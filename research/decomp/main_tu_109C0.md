# src/main/tu_109C0 — boot, the idle/main threads and the static constructor lists

## Summary
- Purpose: the entry point's `boot` (`boot`: `osInitialize`, starts the idle thread
  `idle`), which starts the VI/PI managers and the main thread `mainproc` (inside
  `idle`'s asm: only reached as a thread entry, so not a function start in the atlas).
  The main thread runs the static constructors, sets up the heap pool over the memory after
  `.bss`, splits the argument string (`Boot_ParseArgs`) and calls `Game_Main(argc, argv)`
  (the game's main), then the static destructors.
- `__pure_virtual`: the C++ runtime's empty pure-virtual handler (every pure vtable slot).
- Data owned: `.data` `gHeapSize` (heap size), the entry point's stack (top `D_8006F5F8`);
  `.bss` the argument buffer `sArgBuffer`, `argc` `sArgc`, `argv` `sArgv[32]`, the
  idle thread `sIdleThread` and its stack `sIdleStack` (0x2000), the main thread `sMainThread` and
  its stack `sMainStack` (0x4000), the PI message queue `sPiMesgQueue` and its buffer `sPiMesgBuf`.
- Uses the linker-built lists `link/main_ctors` (`D_80005F40`) and `link/main_dtors`
  (`D_80005F90`, ending at `addr_80005FD0`), one 0x10 slot per object.
- Ported from paperboy-n64 `src/109C0.c`; C here is C++ with C linkage (`tu_109C0.h`).
- Versions: identical code.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `Boot_ParseArgs` | splits `sArgBuffer` at spaces into `argv`/`argc` (max 32) | main thread | matching | |
| `__pure_virtual` | empty | vtables | matching | |
| `boot` | boot: `osUnmapTLBAll`, `osInitialize`, starts the idle thread | entry | matching | `boot` (tentative: SDK sample name, paperboy-n64) |
| `idle` | idle thread: VI/PI managers, starts the main thread, idles | thread | matching | `idle` (tentative: SDK sample) |
| `mainproc` | main thread: static constructors, heap over RAM after seg3, argv, `main`, static destructors | thread | matching | `mainproc` (tentative: SDK sample) |
| `Boot_RunDestructors` | runs the static destructors | main thread | matching | |
| `Boot_RunConstructors` | runs the static constructors | main thread | matching | |

## Open questions
- `mainproc` (new row) was folded into `idle` (the idle loop never returns).
- The heap starts at the end of seg3 in RAM: new `segsym` row `seg3_VRAM_END`
  (`include/segment_symbols.h`). `(u32)seg3_VRAM_END - 0x80000000` matches;
  `OS_K0_TO_PHYSICAL` folds the subtraction into the relocation.
- Data, now in the C++: `.data` `gHeapSize` (heap size, read by `tu_7FE0`), `gBootStack`
  (new row: the 0x2000-byte boot stack; `entrypoint` sets `$sp` to its end `D_8006F5F8`, which
  is now the first word of `pad/main_8006F5F8`), `.bss` the command line, argc/argv, the idle
  and main threads, their stacks, the PI message queue, all static. Their layout needed the
  assembler fix below.
- Toolchain: ASN64 aligns `.lcomm`/`.comm` objects of 16 bytes or more to 16 (argv, 128 bytes,
  follows the 4-byte argc 16 bytes on); `tools/modern-asn64` aligned them to 8. Fixed there;
  every TU still matches.

## Reported to the coordinator
- `D_8006F5F8` is an address (the boot stack's end) used by `boot/entry.s`, not an object:
  make it a `const` row (`addr_8006F5F8`) or write `gBootStack + 0x2000` in `entry.s`.
