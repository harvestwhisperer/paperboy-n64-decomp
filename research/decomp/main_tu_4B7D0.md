# src/main/tu_4B7D0 — HeapPool: carves one arena into up to 16 Heaps

## Summary
- Purpose: `HeapPool` keeps a free list of 64-byte-aligned regions and up to 16 `Heap`s bound
  to regions taken from it. Heaps sharing an id (`mergeIds`) form a group: `allocFrom` falls back
  to the other heaps of the group.
- Strings: `D_80005410` is the empty string `alloc`/`bind` pass to the assert handler (then 12
  junk bytes: a stale copy of a vtable tail).
- Data owned: `D_80005410` (.rodata).
- Types: `HeapPool`, `FreeRegion` (`include/types/heap.h`), unchanged.
- Versions: same code in us and pal.
- Source: paperboy-n64 `src/heap_pool.cpp`.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `alloc__8HeapPoollUl` | takes a region for a new heap (first fit), binds a free heap slot | asm (C matches; see below) |
| `free__8HeapPooll` | returns a heap's region to the free list, merging neighbours | matching |
| `maxFreeSize__8HeapPool` | largest free region, rounded down to 64 | matching |
| `bumpId__8HeapPooll` | gives a heap a fresh group id | matching |
| `mergeIds__8HeapPoolll` | puts two heaps' groups under one new id | matching |
| `freePtr__8HeapPoolPv` | frees a pointer in whichever heap holds it | matching |
| `allocFrom__8HeapPoollUl` | allocates from a heap, then from the rest of its group | matching |
| `initHeap__8HeapPooll` | `Heap::init` on one slot | matching |
| `bind__8HeapPoolUlPUcUl` | binds a free heap slot to caller memory | asm (C matches; see below) |
| `reset__8HeapPool` | resets every bound heap | matching |
| `init__8HeapPoolPUcUlUl` | sets the arena (64-aligned) as one free region | matching |
| `__8HeapPool` | constructor | matching |

## Open questions
- `alloc` and `bind` call the assert handler at 0x800079A8 (paperboy-n64 `__assert`), which has
  no atlas row: splat labels it `func_800079A8` in us and `func_pal_800079A8` in pal (an alternate
  entry inside `func_800078DC`, tu_7FE0). paperboy-n64's C for both matches (`compare_func`, us),
  calling it as `func_800079A8("", 0, 0, 0)`; they go in, and `D_80005410` becomes a `literal`
  (with `RODATA_JUNK("0x00, 0x00, 0x00")` after it and an `obj_fit` pad for the other 12 bytes),
  once the row exists.

## Reported to the coordinator
- Atlas row needed: `func_800079A8` (us/pal 800079A8, tu_7FE0), proposed name `__assert`
  (tentative: paperboy-n64; prints "%s,\nfile %s, line %d, (%s)" and breaks).
