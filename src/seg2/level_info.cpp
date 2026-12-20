#include "common.h"
#include "types/level_table.h"
#include "src/main/pak_note_name.h"
#include "src/main/name_utils.h"

LevelInfo::LevelInfo() {
    unk28 = 100;
    pickCount = 0;
    picks = NULL;
    title = NULL;
    number = 0;
    unlockScore = 0;
    timeLimit = 0;
    startSubscribers = 0;
    this->kind = 0;
    allowsClockStop = 0;
    untimed = 0;
    grade1 = 0;
    grade2 = 0;
    grade3 = 0;
    name[0] = 0;
    track[0] = 0;
    bgColor1.r = 0xC2;
    bgColor1.g = 0xCF;
    bgColor1.b = 0xFE;
    bgColor1.a = 0xFF;
    bgColor2.r = 0x12;
    bgColor2.g = 0x88;
    bgColor2.b = 0xCC;
    bgColor2.a = 0xFF;
    bgColor3.r = 0xC2;
    bgColor3.g = 0xCF;
    bgColor3.b = 0xFE;
    bgColor3.a = 0xFF;
    bgColor4.r = 0x12;
    bgColor4.g = 0x88;
    bgColor4.b = 0xCC;
    bgColor4.a = 0xFF;
}

LevelInfo::~LevelInfo() {
    if (title != NULL) {
        delete[] title;
    }
    if (picks != NULL) {
        delete[] picks;
    }
}

// Sets the title to a copy of s.
void LevelInfo::setTitle(const char* s) {
    if (title != NULL) {
        delete[] title;
    }
    title = new char[strlen(s) + 1];
    strcpy(title, s);
}

u32 LevelInfo::getUnlockScore() {
    return unlockScore;
}

s32 LevelInfo::getStartSubscribers() {
    return startSubscribers;
}

void LevelInfo::setStartSubscribers(s32 v) {
    startSubscribers = v;
}

s32 LevelInfo::getTimeLimit() {
    return timeLimit;
}

// One of the pickCount entries of `picks`, at random (the gRandTable table).
u8 LevelInfo::pickRandomEntry() {
    gRandIndex = (gRandIndex + 1) & (RAND_TABLE_SIZE - 1);
    return picks[(u8)gRandTable[gRandIndex] % pickCount];
}
