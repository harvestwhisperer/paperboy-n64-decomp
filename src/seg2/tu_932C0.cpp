#include "common.h"
#include "types/game.h"

s32 LevelRecord::countSubscribers() {
    LevelSlotFlags* s = &slots;
    s32 ret = 0;
    if (s->unk0 != 0) {
        ret = s->countFlag30();
    }
    return ret;
}

s32 LevelRecord::getSubscriberCount() {
    LevelSlotFlags* s = &slots;
    s32 ret = 0;
    if (s->unk0 != 0) {
        ret = s->countFlag30Copy();
    }
    return ret;
}

s32 LevelRecord::countMarked() {
    LevelSlotFlags* s = &slots;
    s32 ret = 0;
    if (s->unk0 != 0) {
        ret = s->countFlag31();
    }
    return ret;
}

LevelRecord::~LevelRecord() {
}

LevelRecord::LevelRecord()
    : unk0(0), unk4(NULL), unk8(0), unkC(0), unk10(0), unk14(0), unk18(0), unk1C(0), unk20(0),
      unk24(0), unkAC(-1), unkB0(0), unkB4(0) {
    unk13C = 0;
    unk140 = 0;
    for (s32 i = 0; i < 5; i++) {
        entries[i].unk0 = 0;
        strcpy(entries[i].name, "NONE");
    }
}

// The linker filled the rest of the word after the TU's one literal with junk.
#if defined(VERSION_PAL)
RODATA_JUNK("0x00, 0xFE, 0x8C");
#else
RODATA_JUNK("0x00, 0x00, 0x00");
#endif

void LevelRecord::setFlag(s32 bit, s32 set) {
    if (set) {
        *unk4 |= 1 << bit;
    } else {
        *unk4 &= ~(1 << bit);
    }
}

s32 LevelRecord::testFlag(s32 bit) {
    return ((1 << bit) & *unk4) != 0;
}
