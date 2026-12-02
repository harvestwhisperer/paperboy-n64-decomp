# src/main/tu_4BF70 — operator new/delete over the global HeapPool, the heap-id stack

## Summary
- Purpose: the game's `__builtin_new`/`__builtin_delete` (GCC 2.x operator new/delete):
  allocate from the global `HeapPool` (`D_800768F0`) in the heap on top of a 16-entry heap-id
  stack (`D_80076B00`, top `D_80076B40`), free through `HeapPool::freePtr`. TUs push their own
  heap id (a per-TU `.data` word, -1 until set) around their allocations
  (`func_8004B3BC`/`func_8004B390`).
- Strings: none.
- Data owned: `.data` `D_800768F0` (`HeapPool`, 0x210), `D_80076B00` (`s32[16]`, first -1),
  `D_80076B40` (top, -1), then 12 zero bytes. Still asm while `func_8004B370` is.
- Types: `HeapPool` (`include/types/heap.h`), unchanged.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8004B370` | static constructor of `D_800768F0` (`HeapPool::HeapPool`) | `.ctors` | asm (see below) | |
| `func_8004B390` | pops the heap-id stack (writes -1) | many | matching | |
| `func_8004B3BC` | pushes a heap id (ignored past 16) | many | matching | |
| `__builtin_delete` | `D_800768F0.freePtr(p)` | | matching | |
| `__builtin_new` | `D_800768F0.allocFrom(top id, size)` | | matching | |

## Open questions
- TU boundary: `func_8004B370` is the compiler's static constructor of `D_800768F0`
  (listed in `link/main_ctors`). The compiler writes it after a TU's ordinary functions, yet it
  is this TU's first function; and `D_800768F0` is the first `.data` object here. So
  `HeapPool D_800768F0;` and its constructor are a TU of their own, ending at 0x8004B390 (ROM
  0x4BF90) and owning `.data` 0x800768F0-0x80076B00; the rest is a second TU from 0x4BF90.
  Until that cut, `func_8004B370` stays asm and so does the TU's `.data`.

## Reported to the coordinator
- TU cut at ROM 0x4BF90 (us; pal 0x4BFD0), above.
- Names (tentative, behaviour): `func_8004B3BC` `Heap_PushId`, `func_8004B390` `Heap_PopId`.
