# src/seg2/game_state — the game state base class, seg3 overlay management

## Summary
- Purpose: `GameState`, the base of the six game states Game_RunState creates (state at
  0x08, vtable at 0x0C; instance pointer `gGameState`). Its non-virtual methods give seg3's
  memory either to the overlay (DMA from `seg3_ROM_START`, then six seg3 start-up functions)
  or, for a state that doesn't run seg3's code (`vfunc1` false), to a heap bound on that memory
  (`gHeapPool.bind`).
- Data owned: `.data` `gGameState` (instance), `gSeg3Loaded` (seg3 loaded), `gSeg3HeapBound` (heap
  bound), `gSeg3HeapId` (its heap id); `.rodata` the vtable `_vt.9GameState` (stub).
- Types: `include/types/game_state.h` (was game.h's `Unk_800BFF50`, named after
  Game_RunState before its vtable was known).
- Versions: pal's vtable stub carries one more `{0, 0x800C0794}` entry: linker junk (it points
  into GameState_Get), as do the other states' (see `level_state`).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `loadSeg3__9GameState` | load seg3 and start it | `prepareSeg3__9GameState` | matching | |
| `GameState_IsStartHeldAtBoot` | poll the controllers 3 x 0.1 s, then whether pad 0 holds 0x3000000C | game_state_machine | matching | |
| `update__9GameStatel`, `draw__9GameState` | `vfunc6(dt)`, `vfunc5`: empty | vtables, subclasses | matching | |
| `bindSeg3Heap__9GameState`, `freeSeg3Heap__9GameState` | bind / free seg3's memory as a heap | `prepareSeg3__9GameState` | matching | |
| `unloadSeg3__9GameState` | mark seg3 unloaded | `prepareSeg3__9GameState` | matching | |
| `prepareSeg3__9GameState` | give seg3's memory to the overlay or the heap per `vfunc1` | subclass constructors | matching | |
| `exit__9GameState`, `enter__9GameState` | `vfunc4`/`vfunc3`: set unk4 / unk0 | subclasses | matching | |
| `_._9GameState` | destructor | | NON_MATCHING tier 1: matches, waits for its name | `_._9GameState` |
| `__9GameState` | constructor | subclasses | NON_MATCHING tier 1: matches, waits for the vtable's name | `__9GameState` |
| `isInGame__9GameState`, `loadsLevelData__9GameState` | `vfunc8`, `vfunc7`: 0 | vtable | matching | |
| `GameState_Get` | the instance | | matching | |
| `GameState_IsSeg3Loaded`, `GameState_IsSeg3LoadedCopy` | seg3 loaded (twice) | | matching | |
| `usesSeg3__9GameState` | `vfunc1`: 1 (uses seg3) | vtable | matching | |

## Reported to the coordinator
- Renames: `_vt.9GameState -> _vt.9GameState`, `__9GameState -> __9GameState`,
  `_._9GameState -> _._9GameState`.
- M1 needs `gGameState` (declared here as `GameState*`) for func_8004B460.
