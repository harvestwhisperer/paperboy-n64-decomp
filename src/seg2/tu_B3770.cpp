#include "common.h"
#include "types/unk_800C6CA0.h"

s32 Unk_800EB3C8::func_800EB390(s32 i) {
    return data[i];
}

Unk_800EB3C8::~Unk_800EB3C8() {
}

Unk_800EB3C8::Unk_800EB3C8() {
    count = 0;
    data = NULL;
}

void Unk_800EB3C8::func_800EB3D8() {
    if (data != NULL && count >= 4) {
        delete[] data;
    }
    data = NULL;
    count = 0;
}

// The index of the first byte equal to `value`, 0xFF if none.
u8 Unk_800EB3C8::func_800EB424(s32 value) {
    for (u8 i = 0; i < count; i++) {
        if (data[i] == value) {
            return i;
        }
    }
    return 0xFF;
}

void Unk_800EB3C8::func_800EB46C(s32 token, s8 index) {
    data[index] = token;
}

void Unk_800EB3C8::func_800EB484(u8 count) {
    if (count >= 4) {
        data = new u8[count];
    } else {
        data = inl;
    }
    this->count = count;
}
