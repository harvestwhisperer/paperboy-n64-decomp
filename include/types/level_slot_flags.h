#ifndef LEVEL_SLOT_FLAGS_H
#define LEVEL_SLOT_FLAGS_H

#include "common.h"

/* One of LevelSlotFlags's 32 slots: two flags on top of a 30-bit value. */
struct LevelSlotFlags_Slot {
    s32 used : 1;
    s32 subscribed : 1;
    u32 unkBits : 30;
};
SIZE_ASSERT(LevelSlotFlags_Slot, 0x4);
#define LEVELSLOT_SUBSCRIBED 0x40000000 // `subscribed` in the slot read as a word

/* 32 flagged slots (level_slot_flags); seg2's LevelRecord holds one at 0xB8. */
class LevelSlotFlags {
  public:
    /* 0x00 */ u32 saved;
    /* 0x04 */ LevelSlotFlags_Slot slots[32];

    u32 countSubscribed();
    u32 countUsed();
    u32 countSubscribedCopy();
    LevelSlotFlags();
};
SIZE_ASSERT(LevelSlotFlags, 0x84);

#endif
