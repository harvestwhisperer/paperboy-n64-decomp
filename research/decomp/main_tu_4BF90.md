# src/main/tu_4BF90 — operator new/delete over the global HeapPool, the heap-id stack

## Summary
- Purpose: the game's `__builtin_new`/`__builtin_delete` (GCC 2.x operator new/delete):
  allocate from the global `HeapPool` (`D_800768F0`, `tu_4BF70`) in the heap on top of a
  16-entry heap-id stack (`D_80076B00`, top `D_80076B40`), free through `HeapPool::freePtr`.
  TUs push their own heap id (a per-TU `.data` word, -1 until set) around their allocations
  (`func_8004B3BC`/`func_8004B390`).
- Strings: none.
- Data owned: `.data` `D_80076B00` (`s32[16]`, first -1), `D_80076B40` (top, -1), defined in
  the C; 12 bytes of linker padding after them (`pad/main_80076B44`).
- Types: `HeapPool` (`include/types/heap.h`), unchanged.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8004B390` | pops the heap-id stack (writes -1) | many | matching | `Heap_PopId` (tentative) |
| `func_8004B3BC` | pushes a heap id (ignored past 16) | many | matching | `Heap_PushId` (tentative) |
| `__builtin_delete` | `D_800768F0.freePtr(p)` | | matching | |
| `__builtin_new` | `D_800768F0.allocFrom(top id, size)` | | matching | |

## Reported to the coordinator
- Names (tentative, behaviour): `func_8004B3BC` `Heap_PushId`, `func_8004B390` `Heap_PopId`.
- `src/main/tu_4BF70.h` includes `tu_4BF90.h` until the 48 TUs that include it for these
  functions include `tu_4BF90.h` themselves.
