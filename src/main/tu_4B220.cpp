#include "common.h"
#include "types/level_slot_flags.h"

// Counts the slots with flag 30 set.
u32 LevelSlotFlags::countFlag30() {
    u32 n = 0;
    for (u32 i = 0; i < 32; i++) {
        if (this->slots[i].unkBit30) {
            n++;
        }
    }
    return n;
}

// Counts the slots with flag 31 set.
u32 LevelSlotFlags::countFlag31() {
    u32 n = 0;
    for (u32 i = 0; i < 32; i++) {
        if (this->slots[i].unkBit31) {
            n++;
        }
    }
    return n;
}

// The same as countFlag30.
u32 LevelSlotFlags::countFlag30Copy() {
    u32 n = 0;
    for (u32 i = 0; i < 32; i++) {
        if (this->slots[i].unkBit30) {
            n++;
        }
    }
    return n;
}

LevelSlotFlags::LevelSlotFlags() {
    this->unk0 = 0;
    memset(this->slots, 0, sizeof(this->slots));
}
