#ifndef LEVEL_TABLE_H
#define LEVEL_TABLE_H

#pragma interface

#include "common.h"
#include "types/surface/color.h"
#include "types/level_db.h"

struct Route;

// A level of the level table (constructor __9LevelInfo, destructor _._9LevelInfo), read from
// `LEVELS\*.UDB`.
class LevelInfo {
  public:
    /* 0x00 */ char* title;        // set by func_800CDE30 (a copy)
    /* 0x04 */ char name[8];      // also the level file's name (`levels\<name>.LDB`)
    /* 0x0C */ char track[8];
    /* 0x14 */ s32 number;
    /* 0x18 */ u32 unlockScore;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 startSubscribers;
    /* 0x24 */ s32 kind;         // kind (0..7)
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 grade1;
    /* 0x34 */ s32 grade2;
    /* 0x38 */ s32 grade3;
    /* 0x3C */ u8 pickCount;          // entries of unk40
    /* 0x3D */ u8 pad3D[3];
    /* 0x40 */ u8* picks;
    /* 0x44 */ ColorRGBA bgColor1;   // background colour
    /* 0x48 */ ColorRGBA bgColor2;
    /* 0x4C */ ColorRGBA bgColor3;
    /* 0x50 */ ColorRGBA bgColor4;
    /* 0x54 */ s32 unk54;
    /* 0x58 */ s32 unk58;

    LevelInfo();
    ~LevelInfo();

    u8 pickRandomEntry();
    s32 func_800CDE04() asm("func_800CDE04");
    void setStartSubscribers(s32 v);
    s32 getStartSubscribers();
    u32 func_800CDE24() asm("func_800CDE24");
    void func_800CDE30(const char* s) asm("func_800CDE30");
};
SIZE_ASSERT(LevelInfo, 0x5C);

// The level table (paperboy-n64's level loader, level_table): the levels of a `LEVELS\*.UDB`
// (vfunc16 of the game session picks EASY/MEDIUM/HARD) and the current level's database
// (`levels\%s.LDB`/`.LDF`) and score. Its one instance is D_80127330.
class LevelTable : public LevelDb {
  public:
    /* 0x48 */ GameObjectManager* unk48; // gGameObjectManager
    /* 0x4C */ LevelInfo** levels;
    /* 0x50 */ u32 count;
    /* 0x54 */ u32 capacity;
    /* 0x58 */ s32 unk58;
    /* 0x5C */ s32 unk5C;
    /* 0x60 */ Route* unk60;
    /* 0x64 */ s32 unk64;
    /* 0x68 */ s32 unk68;         // score: the sum of unk6C..unk88
    /* 0x6C */ s32 unk6C;
    /* 0x70 */ s32 unk70;
    /* 0x74 */ s32 unk74;
    /* 0x78 */ s32 unk78;
    /* 0x7C */ s32 unk7C;
    /* 0x80 */ s32 unk80;
    /* 0x84 */ s32 unk84;
    /* 0x88 */ s32 unk88;
    /* 0x8C */ s32 unk8C;
    /* 0x90 */ s32 unk90[3];

    LevelTable();
    ~LevelTable();
    virtual void* createObject(ObjectRecord* arg, s32 a2);
    virtual void* getWorld();

    void load(const char* path);
    void unload();
    s32 isLevelOpen(u8 level);
    void addKindBonus();
    s32 isGoalMet();
    s32 calcGrade();
    s32 enterHighScore(u32 score);
    void storeResults();
    void beginRoundSummary();
    void endRoundSummary();
    s32 isTargetReached(u8 level);
    s32 isScoredLevel();
    s32 sumBestScores();
    s32 getTotalBestScore();
    s32 getBestScore();
    s32 getHazard(u8 level);
    void storeGoalMet();
    s32 countAcceptedIds();
    u32 findId(s32 v);
    void addId(s32 v);
    s32 getExtraScore();
    u32 findIndex(const char* name);
    LevelInfo* find(const char* name);
    s32 updateGrade();
    s32 calcRemaining();
    f32 getFarClip(u8 level);
    s32 isUnlockedByCheat(u8 level);
    s32 isAllowedAtDifficulty(u8 level);
    LevelInfo* addLevel();
    u32 getCount();
    void func_800CDBD4(s32 n) asm("func_800CDBD4");
    void func_800CDBF0(s32 n) asm("func_800CDBF0");
    void func_800CDC0C(s32 n) asm("func_800CDC0C");
    void func_800CDC28(s32 n) asm("func_800CDC28");
    void func_800CDC44(s32 n) asm("func_800CDC44");
    void func_800CDC60(s32 n) asm("func_800CDC60");
    void func_800CDC7C(s32 n) asm("func_800CDC7C");
    void func_800CDC98(s32 n) asm("func_800CDC98");
    s32 getTotalScore();
    s32 func_800CDCE0() asm("func_800CDCE0");
    s32 func_800CDCEC() asm("func_800CDCEC");
    s32 func_800CDCF8() asm("func_800CDCF8");
    s32 func_800CDD04() asm("func_800CDD04");
    s32 func_800CDD10() asm("func_800CDD10");
    s32 func_800CDD1C() asm("func_800CDD1C");
    s32 func_800CDD28() asm("func_800CDD28");
    s32 func_800CDD34() asm("func_800CDD34");
    s32 getScore();
    s32 getGrade();
    s32 func_800CDD58() asm("func_800CDD58");
    LevelInfo* getLevel(s32 i);
    GameObjectManager* getObjectManager();
    s32 getLastGrade();
};
SIZE_ASSERT(LevelTable, 0x9C);

#endif
