#include "common.h"
#include "types/unk_8004a6ac.h"

// Counts the slots with flag 30 set.
u32 Unk_8004A6AC::func_8004A620() {
    u32 n = 0;
    for (u32 i = 0; i < 32; i++) {
        if (this->slots[i].unkBit30) {
            n++;
        }
    }
    return n;
}

// Counts the slots with flag 31 set.
u32 Unk_8004A6AC::func_8004A650() {
    u32 n = 0;
    for (u32 i = 0; i < 32; i++) {
        if (this->slots[i].unkBit31) {
            n++;
        }
    }
    return n;
}

// The same as func_8004A620.
u32 Unk_8004A6AC::func_8004A67C() {
    u32 n = 0;
    for (u32 i = 0; i < 32; i++) {
        if (this->slots[i].unkBit30) {
            n++;
        }
    }
    return n;
}

Unk_8004A6AC::Unk_8004A6AC() {
    this->unk0 = 0;
    memset(this->slots, 0, sizeof(this->slots));
}
