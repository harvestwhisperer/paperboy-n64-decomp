#include "common.h"
#include "types/level_slot_flags.h"

LevelSlotFlags::LevelSlotFlags() {
    this->saved = 0;
    memset(this->slots, 0, sizeof(this->slots));
}

// The same as countFlag30.
u32 LevelSlotFlags::countSubscribedCopy() {
    u32 n = 0;
    for (u32 i = 0; i < 32; i++) {
        if (this->slots[i].subscribed) {
            n++;
        }
    }
    return n;
}

// Counts the slots with flag 31 set.
u32 LevelSlotFlags::countUsed() {
    u32 n = 0;
    for (u32 i = 0; i < 32; i++) {
        if (this->slots[i].used) {
            n++;
        }
    }
    return n;
}

// Counts the slots with flag 30 set.
u32 LevelSlotFlags::countSubscribed() {
    u32 n = 0;
    for (u32 i = 0; i < 32; i++) {
        if (this->slots[i].subscribed) {
            n++;
        }
    }
    return n;
}
