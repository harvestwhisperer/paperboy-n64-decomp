#include "common.h"
#include "types/odb_file.h"

void TokenList::resize(u8 count) {
    if (count >= 4) {
        data = new u8[count];
    } else {
        data = inl;
    }
    this->count = count;
}

void TokenList::setAt(s32 token, s8 index) {
    data[index] = token;
}

// The index of the first byte equal to `value`, 0xFF if none.
u8 TokenList::indexOf(s32 value) {
    for (u8 i = 0; i < count; i++) {
        if (data[i] == value) {
            return i;
        }
    }
    return 0xFF;
}

void TokenList::clear() {
    if (data != NULL && count >= 4) {
        delete[] data;
    }
    data = NULL;
    count = 0;
}

TokenList::TokenList() {
    count = 0;
    data = NULL;
}

TokenList::~TokenList() {
}

s32 TokenList::getAt(s32 i) {
    return data[i];
}
