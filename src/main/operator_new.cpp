#include "common.h"
#include "types/heap.h"
#include "src/main/heap_pool_global.h"
#include "src/main/operator_new.h"

// The heap-id stack: operator new allocates from the heap on top (-1: none pushed).
s32 gHeapIdStack[16] = { -1 };
s32 gHeapIdStackTop = -1;

void* __builtin_new(u32 size) {
    return gHeapPool.allocFrom(gHeapIdStack[gHeapIdStackTop], size);
}

void __builtin_delete(void* p) {
    gHeapPool.freePtr(p);
}

#ifdef MODERN_GCC
// The names a current GCC gives operator new and delete.
void* operator new(__SIZE_TYPE__ size) {
    return __builtin_new(size);
}

void* operator new[](__SIZE_TYPE__ size) {
    return __builtin_new(size);
}

void operator delete(void* p) {
    __builtin_delete(p);
}

void operator delete[](void* p) {
    __builtin_delete(p);
}
#endif

// Pushes a heap id: allocations go to that heap until it is popped.
void Heap_PushId(s32 heapId) {
    if (++gHeapIdStackTop < 16) {
        gHeapIdStack[gHeapIdStackTop] = heapId;
    }
}

// Pops the heap-id stack.
void Heap_PopId(void) {
    gHeapIdStack[gHeapIdStackTop] = -1;
    gHeapIdStackTop--;
}
