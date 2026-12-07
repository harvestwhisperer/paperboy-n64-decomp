# src/main/heap_pool — HeapPool: carves one arena into up to 16 Heaps

## Summary
- Purpose: `HeapPool` keeps a free list of 64-byte-aligned regions and up to 16 `Heap`s bound
  to regions taken from it. Heaps sharing an id (`mergeIds`) form a group: `allocFrom` falls back
  to the other heaps of the group.
- Strings: `D_80005410` is the empty string `alloc`/`bind` pass to `__assert` (a `literal`);
  the 3 bytes after it are linker junk (`RODATA_JUNK`, per version), the next 12 the pad
  `pad/main_80005414` (us: a stale copy of a vtable tail).
- Data owned: `D_80005410` (.rodata).
- Types: `HeapPool`, `FreeRegion` (`include/types/heap.h`), unchanged.
- Versions: same code in us and pal.
- Source: paperboy-n64 `src/heap_pool.cpp`.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `alloc__8HeapPoollUl` | takes a region for a new heap (first fit), binds a free heap slot | matching |
| `free__8HeapPooll` | returns a heap's region to the free list, merging neighbours | matching |
| `maxFreeSize__8HeapPool` | largest free region, rounded down to 64 | matching |
| `bumpId__8HeapPooll` | gives a heap a fresh group id | matching |
| `mergeIds__8HeapPoolll` | puts two heaps' groups under one new id | matching |
| `freePtr__8HeapPoolPv` | frees a pointer in whichever heap holds it | matching |
| `allocFrom__8HeapPoollUl` | allocates from a heap, then from the rest of its group | matching |
| `initHeap__8HeapPooll` | `Heap::init` on one slot | matching |
| `bind__8HeapPoolUlPUcUl` | binds a free heap slot to caller memory | matching |
| `reset__8HeapPool` | resets every bound heap | matching |
| `init__8HeapPoolPUcUlUl` | sets the arena (64-aligned) as one free region | matching |
| `__8HeapPool` | constructor | matching |

## Open questions
- None.

## Reported to the coordinator
- Nothing (the `__assert` row was added in pass 1's merge).
