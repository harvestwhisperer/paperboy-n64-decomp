# src/main/tu_4B2F0 — Heap: a first-fit block allocator over one memory region

## Summary
- Purpose: `Heap` manages one region as a list of blocks with an 8-byte (or alignment-sized)
  header (`HeapBlock`: id/used/size bit-fields, physical predecessor, free-list links). `alloc`
  splits the first free block that fits, `free` merges with both physical neighbours.
- Strings: none. Data owned: none.
- Types: `Heap`, `HeapBlock` (`include/types/heap.h`), unchanged.
- Versions: same code in us and pal.
- Source: paperboy-n64 `src/heap.cpp`, unchanged.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `alloc__4HeapUl` | first-fit allocation, splits a block when 0x10+ bytes remain | matching |
| `free__4HeapPv` | frees a block, merges with the next and previous free blocks | matching |
| `freeBlockCount__4Heap` | length of the free list | matching |
| `maxFreeBlockSize__4Heap` | largest free block | matching |
| `reset__4Heap` | clears every field | matching |
| `init__4Heap` | makes the whole region one free block | matching |
| `bind__4HeapPUcUlUlUl` | sets region, size, id, alignment, then `init` | matching |
| `__4Heap` | constructor | matching |

## Open questions
- None for this pass.
