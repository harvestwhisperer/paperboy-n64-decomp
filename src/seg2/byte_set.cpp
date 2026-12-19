#include "common.h"
#include "types/route.h"

ByteSet::~ByteSet() {
}

ByteSet::ByteSet() {
    count = 0;
    items = NULL;
}

void ByteSet::clear() {
    count = 0;
    if (items != NULL) {
        delete[] items;
        items = NULL;
    }
}

// Whether `v` is in the set.
s32 ByteSet::contains(s32 v) {
    for (s32 i = 0; i < count; i++) {
        if (items[i] == v) {
            return TRUE;
        }
    }
    return FALSE;
}

// The index of `v` (count if absent).
s32 ByteSet::indexOf(s32 v) {
    s32 i;
    for (i = 0; i < count; i++) {
        if (items[i] == v) {
            break;
        }
    }
    return i;
}

void ByteSet::setAt(s8 v, s8 i) {
    items[i] = v;
}

#ifdef NON_MATCHING
void ByteSet::alloc(s32 n) {  // differs: the count's store and the size's mask
    count = n;
    items = new s8[(u8)n];
}
#else
INCLUDE_ASM("src/seg2/byte_set", alloc__7ByteSetl);
#endif
