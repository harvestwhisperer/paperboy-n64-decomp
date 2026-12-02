# src/seg2/tu_885D0 — the game state base class, seg3 overlay management

## Summary
- Purpose: `Unk_800B1B40`, the base of the six game states func_800BFF50 creates (state at
  0x08, vtable at 0x0C; instance pointer `D_801258D0`). Its non-virtual methods give seg3's
  memory either to the overlay (DMA from `seg3_ROM_START`, then six seg3 start-up functions)
  or, for a state that doesn't run seg3's code (`vfunc1` false), to a heap bound on that memory
  (`D_800768F0.bind`).
- Data owned: `.data` `D_801258D0` (instance), `D_801258D4` (seg3 loaded), `D_801258D8` (heap
  bound), `D_801258DC` (its heap id); `.rodata` the vtable `_vt.12Unk_800B1B40` (stub).
- Types: `include/types/unk_800B1B40.h` (was game.h's `Unk_800BFF50`, named after
  func_800BFF50 before its vtable was known).
- Versions: pal's vtable stub carries one more `{0, 0x800C0794}` entry: linker junk (it points
  into func_800C065C), as do the other states' (see `tu_89500`).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800C01F0` | load seg3 and start it | `func_800C04E8` | matching | |
| `func_800C02F4` | poll the controllers 3 x 0.1 s, then whether pad 0 holds 0x3000000C | tu_88330 | matching | |
| `func_800C0434`, `func_800C043C` | `vfunc6(dt)`, `vfunc5`: empty | vtables, subclasses | matching | |
| `func_800C0444`, `func_800C04A0` | bind / free seg3's memory as a heap | `func_800C04E8` | matching | |
| `func_800C04DC` | mark seg3 unloaded | `func_800C04E8` | matching | |
| `func_800C04E8` | give seg3's memory to the overlay or the heap per `vfunc1` | subclass constructors | matching | |
| `func_800C05D8`, `func_800C05E4` | `vfunc4`/`vfunc3`: set unk4 / unk0 | subclasses | matching | |
| `_._12Unk_800B1B40` | destructor | | NON_MATCHING tier 1: matches, waits for its name | `_._12Unk_800B1B40` |
| `__12Unk_800B1B40` | constructor | subclasses | NON_MATCHING tier 1: matches, waits for the vtable's name | `__12Unk_800B1B40` |
| `func_800C064C`, `func_800C0654` | `vfunc8`, `vfunc7`: 0 | vtable | matching | |
| `func_800C065C` | the instance | | matching | |
| `func_800C066C`, `func_800C067C` | seg3 loaded (twice) | | matching | |
| `func_800C068C` | `vfunc1`: 1 (uses seg3) | vtable | matching | |

## Reported to the coordinator
- Renames: `_vt.12Unk_800B1B40 -> _vt.12Unk_800B1B40`, `__12Unk_800B1B40 -> __12Unk_800B1B40`,
  `_._12Unk_800B1B40 -> _._12Unk_800B1B40`.
- M1 needs `D_801258D0` (declared here as `Unk_800B1B40*`) for func_8004B460.
