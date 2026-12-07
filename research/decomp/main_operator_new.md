# src/main/operator_new — operator new/delete over the global HeapPool, the heap-id stack

## Summary
- Purpose: the game's `__builtin_new`/`__builtin_delete` (GCC 2.x operator new/delete):
  allocate from the global `HeapPool` (`gHeapPool`, `heap_pool_global`) in the heap on top of a
  16-entry heap-id stack (`gHeapIdStack`, top `gHeapIdStackTop`), free through `HeapPool::freePtr`.
  TUs push their own heap id (a per-TU `.data` word, -1 until set) around their allocations
  (`Heap_PushId`/`Heap_PopId`).
- Strings: none.
- Data owned: `.data` `gHeapIdStack` (`s32[16]`, first -1), `gHeapIdStackTop` (top, -1), defined in
  the C; 12 bytes of linker padding after them (`pad/main_80076B44`).
- Types: `HeapPool` (`include/types/heap.h`), unchanged.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `Heap_PopId` | pops the heap-id stack (writes -1) | many | matching | `Heap_PopId` (tentative) |
| `Heap_PushId` | pushes a heap id (ignored past 16) | many | matching | `Heap_PushId` (tentative) |
| `__builtin_delete` | `gHeapPool.freePtr(p)` | | matching | |
| `__builtin_new` | `gHeapPool.allocFrom(top id, size)` | | matching | |

## Reported to the coordinator
- Names (tentative, behaviour): `Heap_PushId` `Heap_PushId`, `Heap_PopId` `Heap_PopId`.
- `src/main/heap_pool_global.h` includes `operator_new.h` until the 48 TUs that include it for these
  functions include `operator_new.h` themselves.
