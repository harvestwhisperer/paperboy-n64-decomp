#include "common.h"
#include "types/route.h"

void ByteSet::alloc(s32 n) {
    count = n;
    items = new s8[count];
}

void ByteSet::setAt(s32 v, s8 i) {
    items[i] = v;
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

// Whether `v` is in the set.
s32 ByteSet::contains(s32 v) {
    for (s32 i = 0; i < count; i++) {
        if (items[i] == v) {
            return TRUE;
        }
    }
    return FALSE;
}

void ByteSet::clear() {
    count = 0;
    if (items != NULL) {
        delete[] items;
        items = NULL;
    }
}

ByteSet::ByteSet() {
    count = 0;
    items = NULL;
}

ByteSet::~ByteSet() {
}
