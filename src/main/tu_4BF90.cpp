#include "common.h"
#include "types/heap.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_4BF90.h"

// The heap-id stack: operator new allocates from the heap on top (-1: none pushed).
s32 D_80076B00[16] = { -1 };
s32 D_80076B40 = -1;

// Pops the heap-id stack.
void func_8004B390(void) {
    D_80076B00[D_80076B40] = -1;
    D_80076B40--;
}

// Pushes a heap id: allocations go to that heap until it is popped.
void func_8004B3BC(s32 heapId) {
    if (++D_80076B40 < 16) {
        D_80076B00[D_80076B40] = heapId;
    }
}

void __builtin_delete(void* p) {
    D_800768F0.freePtr(p);
}

void* __builtin_new(u32 size) {
    return D_800768F0.allocFrom(D_80076B00[D_80076B40], size);
}
