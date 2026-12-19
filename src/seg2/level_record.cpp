#include "common.h"
#include "types/game.h"

LevelRecord::LevelRecord()
    : roundGrade(0), score(0), objectScore(0), huntScore(0), unk10(0), unk14(0), obstacleScore(0), bossScore(0), stuntScore(0),
      deliveryScore(0), unkAC(-1), unkB0(0), unkB4(0) {
    coins = 0;
    bestGrade = 0;
    for (s32 i = 0; i < 5; i++) {
        entries[i].score = 0;
        strcpy(entries[i].name, "NONE");
    }
}

LevelRecord::~LevelRecord() {
}

s32 LevelRecord::countUsed() {
    LevelSlotFlags* s = &slots;
    s32 ret = 0;
    if (s->saved != 0) {
        ret = s->countUsed();
    }
    return ret;
}

s32 LevelRecord::getSubscriberCount() {
    LevelSlotFlags* s = &slots;
    s32 ret = 0;
    if (s->saved != 0) {
        ret = s->countSubscribedCopy();
    }
    return ret;
}

s32 LevelRecord::countSubscribers() {
    LevelSlotFlags* s = &slots;
    s32 ret = 0;
    if (s->saved != 0) {
        ret = s->countSubscribed();
    }
    return ret;
}

// The linker filled the rest of the word after the TU's one literal with junk.
#if defined(VERSION_PAL)
RODATA_JUNK("0x00, 0xFE, 0x8C");
#else
RODATA_JUNK("0x00, 0x00, 0x00");
#endif
