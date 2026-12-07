#include "common.h"
#include "types/heap.h"
#include "src/main/heap_pool_global.h"

// The pool operator new/delete allocate from; its constructor runs from the static-constructor
// list (_GLOBAL_.I.gHeapPool, this TU's only code).
HeapPool gHeapPool;
