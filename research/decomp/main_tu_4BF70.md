# src/main/tu_4BF70 — the global HeapPool `D_800768F0`

## Summary
- Purpose: the definition of the game's one `HeapPool` (`D_800768F0`, 0x210 bytes of `.data`),
  and nothing else: its static constructor `_GLOBAL_.I.D_800768F0` (calls `HeapPool::HeapPool`) is the
  TU's only function. `operator new`/`delete` and the heap-id stack are `tu_4BF90`.
- Data owned: `.data` `D_800768F0` (`HeapPool`).
- Types: `HeapPool` (`include/types/heap.h`), unchanged.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_GLOBAL_.I.D_800768F0` | static constructor of `D_800768F0` | `.ctors` (`link/main_ctors`) | asm: `HeapPool D_800768F0;` compiles to the same code, but the compiler names it `_GLOBAL_.I.D_800768F0` (rename needed) | `_GLOBAL_.I.D_800768F0` |

## Open questions
- TU boundary (cut at ROM 0x4BF90, pass 3): a static constructor is emitted after a TU's
  ordinary functions, yet `_GLOBAL_.I.D_800768F0` is this range's first function, and `D_800768F0` is
  the range's first `.data` object (0x800768F0-0x80076B00, ending on a 16-byte boundary).

## Reported to the coordinator
- Rename `_GLOBAL_.I.D_800768F0 _GLOBAL_.I.D_800768F0` (named: the compiler's own name for the static
  constructor of a TU whose first global is `D_800768F0`); then the TU is `HeapPool D_800768F0;`.
