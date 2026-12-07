#include "common.h"
#include "types/heap.h"
#include "src/main/heap_pool_global.h"
#include "src/main/operator_new.h"

// The heap-id stack: operator new allocates from the heap on top (-1: none pushed).
s32 gHeapIdStack[16] = { -1 };
s32 gHeapIdStackTop = -1;

// Pops the heap-id stack.
void Heap_PopId(void) {
    gHeapIdStack[gHeapIdStackTop] = -1;
    gHeapIdStackTop--;
}

// Pushes a heap id: allocations go to that heap until it is popped.
void Heap_PushId(s32 heapId) {
    if (++gHeapIdStackTop < 16) {
        gHeapIdStack[gHeapIdStackTop] = heapId;
    }
}

void __builtin_delete(void* p) {
    gHeapPool.freePtr(p);
}

void* __builtin_new(u32 size) {
    return gHeapPool.allocFrom(gHeapIdStack[gHeapIdStackTop], size);
}
