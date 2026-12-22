#include "common.h"
#include "types/game.h"
#include "types/level_table.h"
#include "src/main/pak_note_name.h"
#include "src/main/name_utils.h"
#include "src/seg2/level_table.h"
#include "types/game_object_manager.h"
#include "src/seg2/game_object_manager.h"
#include "types/game_state.h"
#include "types/round_clock.h"
#include "types/tutorial.h"
#include "types/route.h"
#include "src/main/game_context.h"
#include "src/seg2/game_state.h"
#include "src/seg2/ldb_reader.h"
#include "src/seg2/udb_reader.h"
#include "src/seg2/game_settings.h"
#include "src/seg2/round_clock.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/route_map.h"
#include "src/seg2/cheat_codes.h"
#include "src/seg2/tutorial.h"
#include "src/seg2/player.h"
#include "ids/levels.h"

LevelTable* gLevelTable = NULL;

// The level that opens each level (isLevelOpen), -1 for none.
s32 gLevelPrerequisites[28] = {
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 11, 11,
    11, 11, 11, 11, -1, 18, 18, 18, 18, 18, 18, 18, 18, -1,
};

// Each level's far clip distance, set by LevelTable_InitFarClips.
f32 gLevelFarClip[28] = { 0.0f };

// Each level's display type (getHudType).
s32 gLevelHudTypes[28] = {
    8, 9, 4, 9, 4, 9, 5, 9, 8, 9, 2, 0, 9, 8,
    9, 7, 9, 10, 0, 9, 4, 9, 6, 9, 3, 9, 1, 0,
};

// The base name of `name`.
static inline void toBase(char* out, const char* name) {
    Name8_ToBaseName(out, name);
}

static inline GameSubContext* subContext() {
    return gGameSubContext;
}

// The settings' summary of the current round.
static inline RoundSummary* roundSummary() {
    return &gGameSettings->roundSummary;
}

static inline LevelRecord* recordAt(GameSubContext* sub, u32 i) {
    return &sub->levelRecords[i];
}

static inline u32 currentLevel(GameSubContext* sub) {
    return sub->levelIndex;
}

// The number of flags level `level` has.
static inline s8 flagCount(GameSubContext* sub, u8 level) {
    return sub->countCoins(level);
}

// Stores a counter through its address.
static inline void put(s32* p, s32 v) {
    *p = v;
}

s32 LevelTable::getLastGrade() {
    return grade;
}

LevelTable* LevelTable_GetInstance(void) {
    return gLevelTable;
}

GameObjectManager* LevelTable::getObjectManager() {
    return objects;
}

void* LevelTable::getWorld() {
    return objects;
}

LevelInfo* LevelTable::getLevel(s32 i) {
    return levels[i];
}

s32 LevelTable::getBonusTotal() {
    return this->bonusTotal;
}

s32 LevelTable::getGrade() {
    return grade;
}

s32 LevelTable::getScore() {
    return this->score;
}

s32 LevelTable::getObjectScore() {
    return this->objectScore;
}

s32 LevelTable::getHuntScore() {
    return this->huntScore;
}

s32 LevelTable::func_800CDD1C() {
    return unk74;
}

s32 LevelTable::func_800CDD10() {
    return unk78;
}

s32 LevelTable::getObstacleScore() {
    return this->obstacleScore;
}

s32 LevelTable::getBossScore() {
    return this->bossScore;
}

s32 LevelTable::getStuntScore() {
    return this->stuntScore;
}

s32 LevelTable::getDeliveryScore() {
    return this->deliveryScore;
}

s32 LevelTable::getTotalScore() {
    return this->score + getExtraScore();
}

void LevelTable::addObjectScore(s32 n) {
    this->score += n;
    this->objectScore += n;
}

void LevelTable::addHuntScore(s32 n) {
    this->score += n;
    this->huntScore += n;
}

void LevelTable::func_800CDC60(s32 n) {
    this->score += n;
    unk74 += n;
}

void LevelTable::func_800CDC44(s32 n) {
    this->score += n;
    unk78 += n;
}

void LevelTable::addObstacleScore(s32 n) {
    this->score += n;
    this->obstacleScore += n;
}

void LevelTable::addBossScore(s32 n) {
    this->score += n;
    this->bossScore += n;
}

void LevelTable::addStuntScore(s32 n) {
    this->score += n;
    this->stuntScore += n;
}

void LevelTable::addDeliveryScore(s32 n) {
    this->score += n;
    this->deliveryScore += n;
}

u32 LevelTable::getCount() {
    return count;
}

LevelTable::LevelTable() {
    objects = 0;
    levels = NULL;
    count = 0;
    capacity = 0;
    this->remaining = 0;
    this->bonusTotal = 0;
    grade = 0;
    coinObjectCount = 0;
    objects = 0;
    gLevelTable = this;
    for (u32 i = 0; i < 3; i++) {
        coinObjects[i] = NULL;
    }
}

LevelTable::~LevelTable() {
    gLevelTable = NULL;
}

// Appends a new level and returns it, growing the table by 32 entries when it is full.
LevelInfo* LevelTable::addLevel() {
    if (count == capacity) {
        LevelInfo** old = levels;
        levels = new LevelInfo*[count + 32];
        if (count != 0) {
            memcpy(levels, old, capacity * sizeof(LevelInfo*));
            delete[] old;
        }
        capacity += 32;
    }
    LevelInfo* level = new LevelInfo;
    levels[count] = level;
    count++;
    return level;
}

void* LevelTable::createObject(ObjectRecord* arg, s32 a2) {
    return objects->makeObject(arg, a2);
}

// Whether level `level` can be played at this difficulty: 0..11 always, 12..18 not on easy.
s32 LevelTable::isAllowedAtDifficulty(u8 level) {
    if (level < 12) {
        return 1;
    }
    if (level < 19 && gGameSettings->difficulty == 0) {
        return 0;
    }
    return 1;
}

// Whether level `level` is unlocked by one of gCheatCodes's flags (all, 19 or 12 levels).
s32 LevelTable::isUnlockedByCheat(u8 level) {
    CheatCodes* c = gCheatCodes;

    if (c->unlockAll != 0) {
        return level < LEVEL_COUNT;
    }
    if (c->unlockFirst19 != 0) {
        return level < 19;
    }
    if (c->unlockFirst12 != 0) {
        return level < 12;
    }
    return 0;
}

// Level `level`'s gLevelFarClip value (45 while the cheat magoo is on), else 1023.
f32 LevelTable::getFarClip(u8 level) {
    if (level < LEVEL_COUNT) {
        if (gCheatCodes->magoo != 0) {
            return 45.0f;
        }
        return gLevelFarClip[level];
    }
    return 1023.0f;
}

// The level's measure for its grade, kept in remaining: what is left of gRoute's count (kind 0)
// or stuntScore (kind 1).
s32 LevelTable::calcRemaining() {
    switch (levels[gGameSubContext->levelIndex]->kind) {
        case 0: {
            Route* o = gRoute;
            s32 n;
            o->updateStats();
            n = o->subscribers;
            o->updateStats();
            this->remaining = n - o->deliveredSubs;
            break;
        }
        case 1:
            this->remaining = this->stuntScore;
            break;
    }
    return this->remaining;
}

// Loads the levels of `path` (a LEVELS\*.UDB) and the current level's database
// (levels\<name>.LDB, or .LDF from text), then resets the score.
void LevelTable::load(const char* path) {
    GameSubContext* sub = subContext();
    LevelInfo* level;
    char base[8];
    char file[8];
    char name[16];

    sub->getState();
    objectDescs = gObjectDescDb;
    objects = gGameObjectManager;
    this->route = new Route;
    Udb_Read(path, 1);
    level = getLevel(sub->levelIndex);
    if (sub->maxSubs != -1) {
        level->setStartSubscribers(sub->maxSubs);
    }
    toBase(base, level->name);
    GameState* state = gGameState;
    if (state->loadsLevelData() == 0) {
        Name8_Copy(base, "Empty");
    }
    this->route->load(base);
    this->route->loadSubscriptions(&sub->levelRecords[sub->levelIndex].slots);
    toBase(file, level->name);
    Name8_ToString(name, file);
    if (state->loadsLevelData() == 0) {
        strcpy(name, "Empty");
    }
    char full[32] = "levels\\";
    strcat(full, name);
    if (gGameContextPtr->binaryFiles != 0) {
        strcat(full, ".LDB");
    } else {
        strcat(full, ".LDF");
    }
    Ldb_Read(full, this, 0, 1);
    this->route->joinAll();
    objects->retireOutOfMode();
    this->bonusTotal = this->remaining = objects->sumBonus();
    this->score = 0;
    this->objectScore = 0;
    this->huntScore = 0;
    unk74 = 0;
    unk78 = 0;
    this->obstacleScore = 0;
    this->bossScore = 0;
    this->stuntScore = 0;
    this->deliveryScore = 0;
}

// Unloads: in game state 5 (unless a demo plays or records, or the level was abandoned) keeps the level's slots, then frees the
// level objects and the table.
void LevelTable::unload() {
    GameSubContext* sub = gGameSubContext;
    u32 i;

    if (sub->getState() == 5 && sub->playingDemo == 0 && sub->recordingDemo == 0 && sub->levelAbandoned == 0) {
        this->route->finish(0);
        this->route->saveSubscriptions(&sub->levelRecords[sub->levelIndex].slots);
        if (levels[sub->levelIndex]->kind == 0) {
            gRouteMap->markDeliveries();
            gRouteMap->markLostSubscribers();
            Route* o = gRoute;
            RouteMap* t = gRouteMap;
            o->updateStats();
            s32 v = o->subPct;
            t->deliveredPct = v;
        }
    }
    this->route->clear();
    delete this->route;
    clearStrings();
    for (i = 0; i < count; i++) {
        if (levels[i] != NULL) {
            delete levels[i];
        }
    }
    if (capacity != 0 && levels != NULL) {
        delete[] levels;
    }
    objects = 0;
}

// Whether level `level` is open: the first two and level 3 always; one with a prerequisite
// (gLevelPrerequisites) once that one is open and finished; else by its kind.
s32 LevelTable::isLevelOpen(u8 level) {
    GameSubContext* sub = gGameSubContext;

    if (sub->allLevelsOpen == 1) {
        return 1;
    }
    if (level < 2) {
        return 1;
    }
    if (level == 3) {
        return 1;
    }
    if (gLevelPrerequisites[level] != -1) {
        s32 r = isLevelOpen((u8)gLevelPrerequisites[level]) != 0;
        if (gGameSettings->goalMet[(u8)gLevelPrerequisites[level]] == 0) {
            r = 0;
        }
        if (sub->maxSubs != -1) {
            r = 1;
        }
        return r;
    }
    switch ((u32)levels[level]->kind) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            return (s8)sub->countCoins(level - 1) > 2;
        case 0:
        case 7:
            return sub->getScoreTotal() >= levels[level]->getUnlockScore();
    }
    return 1;
}

// Adds the bonus of the level's kind to the score.
void LevelTable::addKindBonus() {
    switch (getLevel(gGameSubContext->levelIndex)->kind) {
        case 2:
            addHuntScore(250);
            break;
        case 4:
            func_800CDC60(250);
            break;
        case 7:
            addBossScore(2500);
            break;
        case 3:
            addObstacleScore(1000);
            break;
        case 5:
            func_800CDC44(500);
            break;
    }
    this->remaining = objects->sumBonus();
    gRoundHud->flashCount();
}

// Whether the level's goal is met (remaining down to 0), or, on level 0, that the tutorial's exit was reached.
s32 LevelTable::isGoalMet() {
    u8 index = gGameSubContext->levelIndex;

    switch ((u32)levels[index]->kind) {
        case 0:
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
            if (calcRemaining() == 0) {
                return 1;
            }
            break;
    }
    if (index == 0) {
        if (gTutorial->exitReached != 0) {
            return 1;
        }
    }
    return 0;
}

// The level's grade 0..3: its measure against the level's three thresholds.
s32 LevelTable::calcGrade() {
    LevelInfo* level = getLevel(currentLevel(subContext()));
    s32 v = 0;

    switch (level->kind) {
        case 2:
        case 4:
        case 5:
            v = getBonusTotal() - this->remaining;
            break;
        case 3:
        case 6:
            if (isGoalMet() != 0) {
                v = gRoundClock->left;
                break;
            }
        case 0:
        case 7:
            return 0;
        case 1:
            v = getStuntScore();
            break;
    }
    if (v >= level->grade1) {
        return 3;
    }
    if (v >= level->grade2) {
        return 2;
    }
    if (v >= level->grade3) {
        return 1;
    }
    return 0;
}

// Enters `score` with the player's name into the level's five best; whether it beats the best.
s32 LevelTable::enterHighScore(u32 score) {
    LevelRecord* e = &gGameSubContext->levelRecords[gGameSubContext->levelIndex];
    u32 best = e->entries[0].score;
    LevelHighScore tab[6];
    u32 i;

    for (i = 0; i < 5; i++) {
        tab[i].score = e->entries[i].score;
        strcpy(tab[i].name, e->entries[i].name);
    }
    tab[5].score = score;
    strcpy(tab[5].name, gGameSettings->name);
    qsort(tab, 6, sizeof(LevelHighScore), LevelTable_CompareScores);
    for (i = 0; i < 5; i++) {
        e->entries[i].score = tab[i].score;
        strcpy(e->entries[i].name, tab[i].name);
    }
    return best < score;
}

// Stores the round's results in the level's record.
void LevelTable::storeResults() {
    GameSubContext* sub = subContext();
    LevelRecord* e = recordAt(sub, (u8)sub->levelIndex);

    e->score = getTotalScore();
    put(&e->objectScore, getObjectScore());
    put(&e->huntScore, getHuntScore());
    put(&e->unk10, func_800CDD1C());
    put(&e->unk14, func_800CDD10());
    put(&e->obstacleScore, getObstacleScore());
    put(&e->bossScore, getBossScore());
    put(&e->stuntScore, getStuntScore());
    put(&e->deliveryScore, getDeliveryScore());
    e->unk28 = 0;
    e->remaining = calcRemaining();
    e->bonusTotal = getBonusTotal();
    e->roundGrade = getGrade();
    sub->timeLeft = gRoundClock->shown;
}

// Fills the settings' level record (gGameSettings->roundSummary) for the current level.
void LevelTable::beginRoundSummary() {
    GameSubContext* sub = subContext();
    RoundSummary* r = roundSummary();
    u32 cur = currentLevel(sub);
    u8 index = cur;

    r->kind = getLevel(index)->kind;
    r->level = cur;
    r->newBest = 0;
    LevelRecord* e = recordAt(sub, index);
    r->bestGrade = e->bestGrade;
    r->gradeBefore = e->bestGrade;
    r->firstCoin = 0;
    r->secondCoin = 0;
    if (flagCount(sub, index) == 1) {
        r->firstCoin = 1;
    }
    if (flagCount(sub, index) == 2) {
        r->secondCoin = 1;
    }
}

// Updates the settings' level record after a round.
void LevelTable::endRoundSummary() {
    GameSubContext* sub = gGameSubContext;
    RoundSummary* r = &gGameSettings->roundSummary;
    u32 cur = sub->levelIndex;
    u8 index = cur;

    r->kind = getLevel(index)->kind;
    r->level = cur;
    Route* route = gRoute;
    route->updateStats();
    s32 pct = route->subPct;
    r->deliveryPct = pct;
    if (r->firstCoin == 0) {
        if ((s8)sub->countCoins(index) == TRUE) {
            r->firstCoin = TRUE;
        }
    } else {
        r->firstCoin = 0;
    }
    if (r->secondCoin == 0) {
        if ((s8)sub->countCoins(index) == 2) {
            r->secondCoin = 1;
        }
    } else {
        r->secondCoin = 0;
    }
    if (getGrade() > r->bestGrade) {
        r->newBest = 1;
        r->bestGrade = getGrade();
    }
}

// Resets the per-level values of gLevelFarClip (levels 11, 18 and 27: 255).
void LevelTable_InitFarClips(void) {
    f32 v = gCameraFar;
    gLevelFarClip[0] = v;
    gLevelFarClip[1] = v;
    gLevelFarClip[2] = v;
    gLevelFarClip[3] = v;
    gLevelFarClip[4] = v;
    gLevelFarClip[5] = v;
    gLevelFarClip[6] = v;
    gLevelFarClip[7] = v;
    gLevelFarClip[8] = v;
    gLevelFarClip[9] = v;
    gLevelFarClip[10] = v;
    gLevelFarClip[11] = 255.0f;
    gLevelFarClip[12] = v;
    gLevelFarClip[13] = v;
    gLevelFarClip[14] = v;
    gLevelFarClip[15] = v;
    gLevelFarClip[16] = v;
    gLevelFarClip[17] = v;
    gLevelFarClip[18] = 255.0f;
    gLevelFarClip[19] = v;
    gLevelFarClip[20] = v;
    gLevelFarClip[21] = v;
    gLevelFarClip[22] = v;
    gLevelFarClip[23] = v;
    gLevelFarClip[24] = v;
    gLevelFarClip[25] = v;
    gLevelFarClip[26] = v;
    gLevelFarClip[27] = 255.0f;
}

s32 LevelTable::updateGrade() {
    return grade = calcGrade();
}

// The level called name, or NULL.
LevelInfo* LevelTable::find(const char* name) {
    LevelInfo* found = NULL;
    for (u32 i = 0; i < count; i++) {
        if (Name8_ICompare(name, levels[i]->name) == 0) {
            found = levels[i];
            break;
        }
    }
    return found;
}

// The index of the level called name, or -1.
u32 LevelTable::findIndex(const char* name) {
    for (u32 i = 0; i < count; i++) {
        if (Name8_ICompare(name, levels[i]->name) == 0) {
            return i;
        }
    }
    return (u32)-1;
}

s32 LevelTable::getExtraScore() {
    return 0;
}

// The current level's best score.
s32 LevelTable::getBestScore() {
    GameSubContext* sub = subContext();
    return recordAt(sub, sub->levelIndex)->entries[0].score;
}

// qsort comparator of enterHighScore: entries by their first word, largest first.
int LevelTable_CompareScores(const void* a, const void* b) {
    u32 x = *(const u32*)a;
    u32 y = *(const u32*)b;
    if (x < y) {
        return 1;
    }
    if (x == y) {
        return 0;
    }
    return -1;
}

s32 LevelTable::getTotalBestScore() {
    s32 sum = 0;
    u32 i = 0;
    LevelRecord* e = gGameSubContext->levelRecords;

    while (1) {
        if (i >= LEVEL_COUNT) {
            break;
        }
        i++;
        sum += e->entries[0].score;
        e++;
    }
    return sum;
}

// The sum of every level's best score.
s32 LevelTable::sumBestScores() {
    s32 sum = 0;
    u32 i = 0;
    LevelRecord* e = gGameSubContext->levelRecords;

    while (1) {
        if (i >= LEVEL_COUNT) {
            break;
        }
        i++;
        sum += e->entries[0].score;
        e++;
    }
    return sum;
}

void LevelTable::addCoinObject(GameObject* obj) {
    coinObjects[coinObjectCount] = obj;
    coinObjectCount++;
}

// The index of obj in coinObjects, or -1.
u32 LevelTable::findCoinObject(GameObject* obj) {
    for (u32 i = 0; i < coinObjectCount; i++) {
        if (coinObjects[i] == obj) {
            return i;
        }
    }
    return (u32)-1;
}

// How many of the level's coins are found.
s32 LevelTable::countFoundCoins() {
    u32 i = 0;
    GameSubContext* sub = gGameSubContext;
    s32 n = 0;
    while (i < coinObjectCount) {
        if (sub->isCoinFound(i)) {
            n++;
        }
        i++;
    }
    return n;
}

void LevelTable::storeGoalMet() {
    GameSettings* s = gGameSettings;
    u8 index = gGameSubContext->levelIndex;

    s->goalMet[index] = isGoalMet();
}

s32 LevelTable::getHudType(u8 level) {
    return gLevelHudTypes[level];
}

// Whether the arrow to the nearest house shows: in a level, with the pause menu's "Arrows: On", not on the
// first level.
s32 LevelTable::showsTargetArrow() {
    GameSettings* s = gGameSettings;
    GameSubContext* sub = subContext();

    if (sub->getState() != 5) {
        return 0;
    }
    if (gRouteMap->arrowsShown == 0) {
        return 0;
    }
    LevelInfo* level = levels[sub->levelIndex];
    if (sub->levelIndex == 0) {
        return 0;
    }
    s32 kind = level->kind;
    if (kind == 7 || kind == 3 || kind == 1 || (kind == 0 && s->difficulty == 0)) {
        return 0;
    }
    return 1;
}

// Whether level `level`'s count (its slots', else its own) reaches its target.
s32 LevelTable::isTargetReached(u8 level) {
    LevelSlotFlags* s = &gGameSubContext->levelRecords[level].slots;
    LevelInfo* l = gLevelTable->getLevel(level);
    u8 n;

    if (s->saved == 0) {
        n = l->startSubscribers;
    } else {
        n = s->countSubscribed();
    }
    return n >= (u8)l->houseCount;
}
