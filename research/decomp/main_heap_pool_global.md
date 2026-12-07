# src/main/heap_pool_global — the global HeapPool `gHeapPool`

## Summary
- Purpose: the definition of the game's one `HeapPool` (`gHeapPool`, 0x210 bytes of `.data`),
  and nothing else: its static constructor `_GLOBAL_.I.gHeapPool` (calls `HeapPool::HeapPool`) is the
  TU's only function. `operator new`/`delete` and the heap-id stack are `operator_new`.
- Data owned: `.data` `gHeapPool` (`HeapPool`).
- Types: `HeapPool` (`include/types/heap.h`), unchanged.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_GLOBAL_.I.gHeapPool` | static constructor of `gHeapPool` | `.ctors` (`link/main_ctors`) | asm: `HeapPool gHeapPool;` compiles to the same code, but the compiler names it `_GLOBAL_.I.gHeapPool` (rename needed) | `_GLOBAL_.I.gHeapPool` |

## Open questions
- TU boundary (cut at ROM 0x4BF90, pass 3): a static constructor is emitted after a TU's
  ordinary functions, yet `_GLOBAL_.I.gHeapPool` is this range's first function, and `gHeapPool` is
  the range's first `.data` object (0x800768F0-0x80076B00, ending on a 16-byte boundary).

## Reported to the coordinator
- Rename `_GLOBAL_.I.gHeapPool _GLOBAL_.I.gHeapPool` (named: the compiler's own name for the static
  constructor of a TU whose first global is `gHeapPool`); then the TU is `HeapPool gHeapPool;`.
