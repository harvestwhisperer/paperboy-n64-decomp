#include "common.h"
#include "types/heap.h"
#include "src/main/tu_4BF70.h"

// The compiler's static constructor of D_800768F0 (HeapPool's constructor); it starts the TU's
// .text, so the global's definition belongs to a TU of its own.
INCLUDE_ASM("src/main/tu_4BF70", func_8004B370);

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
