#include "common.h"
#include "types/heap.h"
#include "src/main/tu_4BF70.h"

// The pool operator new/delete allocate from; its constructor runs from the static-constructor
// list (_GLOBAL_.I.D_800768F0, this TU's only code).
HeapPool D_800768F0;
