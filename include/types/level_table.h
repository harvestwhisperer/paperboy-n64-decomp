#ifndef LEVEL_TABLE_H
#define LEVEL_TABLE_H

#include "common.h"
#include "types/surface/color.h"
#include "types/level_db.h"

struct Route;

// A level of the level table, read from
// `LEVELS\*.UDB`.
class LevelInfo {
  public:
    /* 0x00 */ char* title;        // set by setTitle (a copy)
    /* 0x04 */ char name[8];      // also the level file's name (`levels\<name>.LDB`)
    /* 0x0C */ char track[8];
    /* 0x14 */ s32 number;
    /* 0x18 */ u32 unlockScore;
    /* 0x1C */ s32 timeLimit;
    /* 0x20 */ s32 startSubscribers;
    /* 0x24 */ s32 kind;         // kind (0..7)
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 houseCount;
    /* 0x30 */ s32 grade1;
    /* 0x34 */ s32 grade2;
    /* 0x38 */ s32 grade3;
    /* 0x3C */ u8 pickCount;          // entries of picks
    /* 0x3D */ u8 pad3D[3];
    /* 0x40 */ u8* picks;
    /* 0x44 */ ColorRGBA bgColor1;   // background colour
    /* 0x48 */ ColorRGBA bgColor2;
    /* 0x4C */ ColorRGBA bgColor3;
    /* 0x50 */ ColorRGBA bgColor4;
    /* 0x54 */ s32 allowsClockStop;
    /* 0x58 */ s32 untimed;

    LevelInfo();
    ~LevelInfo();

    u8 pickRandomEntry();
    s32 getTimeLimit();
    void setStartSubscribers(s32 v);
    s32 getStartSubscribers();
    u32 getUnlockScore();
    void setTitle(const char* s);
};
SIZE_ASSERT(LevelInfo, 0x5C);

// The level table (paperboy-n64's level loader, level_table): the levels of a `LEVELS\*.UDB`
// (GameSession::create picks EASY/MEDIUM/HARD) and the current level's database
// (`levels\%s.LDB`/`.LDF`) and score. Its one instance is gLevelTable.
class LevelTable : public LevelDb {
  public:
    /* 0x48 */ GameObjectManager* objects; // gGameObjectManager
    /* 0x4C */ LevelInfo** levels;
    /* 0x50 */ u32 count;
    /* 0x54 */ u32 capacity;
    /* 0x58 */ s32 remaining;
    /* 0x5C */ s32 bonusTotal;
    /* 0x60 */ Route* route;
    /* 0x64 */ s32 grade;
    /* 0x68 */ s32 score;         // score: the sum of objectScore..deliveryScore
    /* 0x6C */ s32 objectScore;
    /* 0x70 */ s32 huntScore;
    /* 0x74 */ s32 unk74;
    /* 0x78 */ s32 unk78;
    /* 0x7C */ s32 obstacleScore;
    /* 0x80 */ s32 bossScore;
    /* 0x84 */ s32 stuntScore;
    /* 0x88 */ s32 deliveryScore;
    /* 0x8C */ s32 coinObjectCount;
    /* 0x90 */ GameObject* coinObjects[3];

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
    s32 showsTargetArrow();
    s32 sumBestScores();
    s32 getTotalBestScore();
    s32 getBestScore();
    s32 getHudType(u8 level);
    void storeGoalMet();
    s32 countFoundCoins();
    u32 findCoinObject(GameObject* obj);
    void addCoinObject(GameObject* obj);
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
    void addDeliveryScore(s32 n);
    void addStuntScore(s32 n);
    void addBossScore(s32 n);
    void addObstacleScore(s32 n);
    void func_800CDC44(s32 n) asm("func_800CDC44");
    void func_800CDC60(s32 n) asm("func_800CDC60");
    void addHuntScore(s32 n);
    void addObjectScore(s32 n);
    s32 getTotalScore();
    s32 getDeliveryScore();
    s32 getStuntScore();
    s32 getBossScore();
    s32 getObstacleScore();
    s32 func_800CDD10() asm("func_800CDD10");
    s32 func_800CDD1C() asm("func_800CDD1C");
    s32 getHuntScore();
    s32 getObjectScore();
    s32 getScore();
    s32 getGrade();
    s32 getBonusTotal();
    LevelInfo* getLevel(s32 i);
    GameObjectManager* getObjectManager();
    s32 getLastGrade();
};
SIZE_ASSERT(LevelTable, 0x9C);

#endif
