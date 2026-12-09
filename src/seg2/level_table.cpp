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

// The level's measure for its grade, kept in unk58: what is left of gRoute's count (kind 0)
// or unk84 (kind 1).
static inline s32 calc58(LevelTable* t) {
    switch (t->levels[gGameSubContext->levelIndex]->kind) {
        case 0: {
            Route* o = gRoute;
            s32 n;
            o->updateStats();
            n = o->subscribers;
            o->updateStats();
            t->unk58 = n - o->deliveredSubs;
            break;
        }
        case 1:
            t->unk58 = t->unk84;
            break;
    }
    return t->unk58;
}

#ifdef NON_MATCHING
#else
INCLUDE_RODATA("src/seg2/level_table", D_800B4800);
#endif

#ifdef NON_MATCHING
// Loads the levels of `path` (a LEVELS\*.UDB) and the current level's database
// (levels\<name>.LDB, or .LDF from text), then resets the score.
void LevelTable::load(const char* path) {  // differs: the frame is 0x18 bytes larger and saved registers differ
    GameSubContext* sub = gGameSubContext;
    LevelInfo* level;
    char* name;
    char a[8];
    char b[8];
    char c[8];
    char file[0x20];

    sub->getState();
    unk0 = gObjectDescDb;
    unk48 = gGameObjectManager;
    unk60 = new Route;
    Udb_Read(path, 1);
    level = levels[sub->levelIndex];
    if (sub->unk5EC != -1) {
        level->setStartSubscribers(sub->unk5EC);
    }
    name = level->name;
    Name8_ToBaseName(a, name);
    if (gGameState->loadsLevelData() == 0) {
        Name8_Copy(a, "Empty");
    }
    unk60->load(a);
    unk60->loadSubscriptions(&sub->unk98[sub->levelIndex].slots);
    Name8_ToBaseName(b, name);
    Name8_ToString(c, b);
    if (gGameState->loadsLevelData() == 0) {
        strcpy(c, "Empty");
    }
    {
        char path2[0x20] = "levels\\";
        strcat(path2, c);
        if (gGameContextPtr->unk10 != 0) {
            strcat(path2, ".LDB");
        } else {
            strcat(path2, ".LDF");
        }
        Ldb_Read(path2, this, 0, 1);
    }
    unk60->joinAll();
    unk48->retireOutOfMode();
    unk58 = unk5C = unk48->sumBonus();
    unk68 = 0;
    unk6C = 0;
    unk70 = 0;
    unk74 = 0;
    unk78 = 0;
    unk7C = 0;
    unk80 = 0;
    unk84 = 0;
    unk88 = 0;
}
#else
INCLUDE_ASM("src/seg2/level_table", load__10LevelTablePCc);
#endif

// Unloads: in game mode 5 (unless unk168/unk164/unk5F0) keeps the level's slots, then frees the
// level objects and the table.
#ifdef NON_MATCHING
void LevelTable::unload() {  // differs: the ROM passes 0 in $a1 to finish (declared without arguments)
    GameSubContext* sub = gGameSubContext;
    u32 i;

    if (sub->getState() == 5 && sub->unk168 == 0 && sub->unk164 == 0 && sub->unk5F0 == 0) {
        unk60->finish();
        unk60->saveSubscriptions(&sub->unk98[sub->levelIndex].slots);
        if (levels[sub->levelIndex]->kind == 0) {
            gRouteMap->markDeliveries();
            gRouteMap->markLostSubscribers();
            Route* o = gRoute;
            RouteMap* t = gRouteMap;
            o->updateStats();
            s32 v = o->subPct;
            t->pad0[0x2D] = v;
        }
    }
    unk60->clear();
    delete unk60;
    clearStrings();
    for (i = 0; i < count; i++) {
        if (levels[i] != NULL) {
            delete levels[i];
        }
    }
    if (capacity != 0 && levels != NULL) {
        delete[] levels;
    }
    unk48 = 0;
}
#else
INCLUDE_ASM("src/seg2/level_table", unload__10LevelTable);
#endif

#ifdef NON_MATCHING
// Whether level `level` is open: the first two and level 3 always; one with a prerequisite
// (gLevelPrerequisites) once that one is open and finished; else by its kind.
s32 LevelTable::isLevelOpen(u8 level) {  // differs: the kind tests are laid out differently
    GameSubContext* sub = gGameSubContext;
    s32 kind;

    if (sub->unk120 == 1) {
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
        if (gGameSettings->unk20[(u8)gLevelPrerequisites[level]] == 0) {
            r = 0;
        }
        if (sub->unk5EC != -1) {
            r = 1;
        }
        return r;
    }
    kind = levels[level]->kind;
    if ((u32)kind >= 7) {
        if (kind != 7) {
            return 1;
        }
    } else if (kind != 0) {
        return (s8)sub->countLevelFlags(level - 1) > 2;
    }
    return sub->getScoreTotal(level) >= levels[level]->getUnlockScore();
}
#else
INCLUDE_ASM("src/seg2/level_table", isLevelOpen__10LevelTableUc);
#endif

// Adds the bonus of the level's kind to the score.
void LevelTable::addKindBonus() {
    switch (levels[gGameSubContext->levelIndex]->kind) {
        case 2:
            unk68 += 250;
            unk70 += 250;
            break;
        case 4:
            unk68 += 250;
            unk74 += 250;
            break;
        case 7:
            unk68 += 2500;
            unk80 += 2500;
            break;
        case 3:
            unk68 += 1000;
            unk7C += 1000;
            break;
        case 5:
            unk68 += 500;
            unk78 += 500;
            break;
    }
    unk58 = unk48->sumBonus();
    gRoundHud->flashHighlight();
}

// Whether the level's goal is met (unk58 down to 0), or, on level 0, the tutorial's hidden flag.
s32 LevelTable::isGoalMet() {
    u8 index = gGameSubContext->levelIndex;

    switch ((u32)levels[index]->kind) {
        case 0:
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
            if (calc58(this) == 0) {
                return 1;
            }
            break;
    }
    if (index == 0) {
        if (gTutorial->hidden != 0) {
            return 1;
        }
    }
    return 0;
}

// The level's grade 0..3: its measure against the level's three thresholds.
s32 LevelTable::calcGrade() {
    LevelInfo* level = levels[gGameSubContext->levelIndex];
    s32 v = 0;

    switch (level->kind) {
        case 2:
        case 4:
        case 5:
            v = unk5C - unk58;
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
            v = unk84;
            break;
    }
    if (v >= level->grade1) {
        return 3;
    }
    if (v >= level->grade2) {
        return 2;
    }
    return v >= level->grade3;
}

// Enters `score` with the player's name into the level's five best; whether it beats the best.
s32 LevelTable::enterHighScore(u32 score) {
    LevelRecord* e = &gGameSubContext->unk98[gGameSubContext->levelIndex];
    u32 best = e->entries[0].unk0;
    LevelHighScore tab[6];
    u32 i;

    for (i = 0; i < 5; i++) {
        tab[i].unk0 = e->entries[i].unk0;
        strcpy(tab[i].name, e->entries[i].name);
    }
    tab[5].unk0 = score;
    strcpy(tab[5].name, gGameSettings->name);
    qsort(tab, 6, sizeof(LevelHighScore), LevelTable_CompareScores);
    for (i = 0; i < 5; i++) {
        e->entries[i].unk0 = tab[i].unk0;
        strcpy(e->entries[i].name, tab[i].name);
    }
    return best < score;
}

#ifdef NON_MATCHING
// Stores the round's results in the level's record.
void LevelTable::storeResults() {  // differs: gGameSubContext is reloaded earlier
    GameSubContext* sub = gGameSubContext;
    LevelRecord* e = &sub->unk98[(u8)sub->levelIndex];

    e->unk4 = (u32*)(unk68 + getExtraScore());
    e->unk8 = unk6C;
    e->unkC = unk70;
    e->unk10 = unk74;
    e->unk14 = unk78;
    e->unk18 = unk7C;
    e->unk1C = unk80;
    e->unk20 = unk84;
    e->unk24 = unk88;
    e->unk28 = 0;
    e->unk2C = calc58(this);
    e->unk30 = unk5C;
    e->unk0 = unk64;
    sub->unkF8 = gRoundClock->shown;
}
#else
INCLUDE_ASM("src/seg2/level_table", storeResults__10LevelTable);
#endif

#ifdef NON_MATCHING
// Fills the settings' level record (gGameSettings's unk90) for the current level.
void LevelTable::beginRoundSummary() {  // differs: the record's stores are ordered differently
    GameSubContext* sub = gGameSubContext;
    RoundSummary* r = &gGameSettings->unk90;
    u32 cur = sub->levelIndex;
    u8 index = cur;
    LevelRecord* e;

    r->unk0 = levels[index]->kind;
    r->unk1 = cur;
    r->unk4 = 0;
    e = &sub->unk98[index];
    r->unk2 = e->unk140;
    r->unk8 = 0;
    r->unkC = 0;
    r->unk3 = e->unk140;
    if ((s8)sub->countLevelFlags(index) == 1) {
        r->unk8 = 1;
    }
    if ((s8)sub->countLevelFlags(index) == 2) {
        r->unkC = 1;
    }
}
#else
INCLUDE_ASM("src/seg2/level_table", beginRoundSummary__10LevelTable);
#endif

#ifdef NON_MATCHING
// Updates the settings' level record after a round.
void LevelTable::endRoundSummary() {  // differs: the record's flag tests are laid out differently
    GameSubContext* sub = gGameSubContext;
    u32 cur = sub->levelIndex;
    u8 index = cur;
    RoundSummary* r = &gGameSettings->unk90;
    Route* o;
    s8 v;

    r->unk0 = levels[index]->kind;
    r->unk1 = cur;
    o = gRoute;
    o->updateStats();
    r->unk10 = o->subPct;
    if (r->unk8 == 0) {
        v = sub->countLevelFlags(index);
        if (v == 1) {
            r->unk8 = v;
        }
    } else {
        r->unk8 = 0;
    }
    if (r->unkC != 0) {
        r->unkC = 0;
    } else if ((s8)sub->countLevelFlags(cur) == 2) {
        r->unkC = 1;
    }
    if (r->unk2 < unk64) {
        r->unk4 = 1;
        r->unk2 = unk64;
    }
}
#else
INCLUDE_ASM("src/seg2/level_table", endRoundSummary__10LevelTable);
#endif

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

// The stub lacks the vtable's 8-byte alignment.
__asm__(".pushsection .rodata\n    .align 3\n.popsection\n");
INCLUDE_RODATA("src/seg2/level_table", _vt.10LevelTable);

#ifdef NON_MATCHING
// Whether level `level`'s count (its slots', else its own) reaches its target.
s32 LevelTable::isTargetReached(u8 level) {  // differs: the two table addresses are summed in the other order
    LevelRecord* e = (LevelRecord*)((u32)gGameSubContext->unk98 + level * sizeof(LevelRecord));
    LevelInfo* l = gLevelTable->levels[level];
    LevelSlotFlags* s = &e->slots;
    u8 n;

    if (s->unk0 == 0) {
        n = l->startSubscribers;
    } else {
        n = s->countFlag30();
    }
    return n >= (u8)l->houseCount;
}
#else
INCLUDE_ASM("src/seg2/level_table", isTargetReached__10LevelTableUc);
#endif

#ifdef NON_MATCHING
// Whether the current level of game mode 5 counts (gRouteMap's unk60 set, not the first level).
s32 LevelTable::isScoredLevel() {  // differs: gGameSubContext is loaded into s0 directly
    GameSubContext* sub = gGameSubContext;
    GameSettings* s = gGameSettings;
    LevelInfo* level;
    s32 kind;

    if (sub->getState() != 5) {
        return 0;
    }
    if (gRouteMap->unk60 == 0) {
        return 0;
    }
    level = levels[sub->levelIndex];
    if (sub->levelIndex == 0) {
        return 0;
    }
    kind = level->kind;
    if (kind == 7 || kind == 3) {
        return 0;
    }
    if (kind == 1) {
        return 0;
    }
    if (kind != 0) {
        return 1;
    }
    if (s->difficulty != 0) {
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("src/seg2/level_table", isScoredLevel__10LevelTable);
#endif

s32 LevelTable::getHudType(u8 level) {
    return gLevelHudTypes[level];
}

void LevelTable::storeGoalMet() {
    GameSettings* s = gGameSettings;
    u8 index = gGameSubContext->levelIndex;

    s->unk20[index] = isGoalMet();
}

// How many of the unk8C ids in unk90 GameSubContext::testLevelFlag accepts.
s32 LevelTable::countAcceptedIds() {
    u32 i = 0;
    GameSubContext* sub = gGameSubContext;
    s32 n = 0;
    while (i < unk8C) {
        if (sub->testLevelFlag(i)) {
            n++;
        }
        i++;
    }
    return n;
}

// The index of v in unk90, or -1.
u32 LevelTable::findId(s32 v) {
    for (u32 i = 0; i < unk8C; i++) {
        if (unk90[i] == v) {
            return i;
        }
    }
    return (u32)-1;
}

void LevelTable::addId(s32 v) {
    unk90[unk8C] = v;
    unk8C++;
}

// The sum of every level's best score.
s32 LevelTable::sumBestScores() {
    s32 sum = 0;
    u32 i = 0;
    LevelRecord* e = gGameSubContext->unk98;

    while (1) {
        if (i >= 0x1C) {
            break;
        }
        i++;
        sum += e->entries[0].unk0;
        e++;
    }
    return sum;
}

s32 LevelTable::getTotalBestScore() {
    s32 sum = 0;
    u32 i = 0;
    LevelRecord* e = gGameSubContext->unk98;

    while (1) {
        if (i >= 0x1C) {
            break;
        }
        i++;
        sum += e->entries[0].unk0;
        e++;
    }
    return sum;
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

#ifdef NON_MATCHING
// The current level's best score.
s32 LevelTable::getBestScore() {  // differs: base and offset are added in the other order
    GameSubContext* sub = gGameSubContext;
    return ((LevelRecord*)((u32)sub->unk98 + sub->levelIndex * sizeof(LevelRecord)))->entries[0].unk0;
}
#else
INCLUDE_ASM("src/seg2/level_table", getBestScore__10LevelTable);
#endif

s32 LevelTable::getExtraScore() {
    return 0;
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

s32 LevelTable::updateGrade() {
    return unk64 = calcGrade();
}

s32 LevelTable::calcRemaining() {
    return calc58(this);
}

// Level `level`'s gLevelFarClip value (45 while the cheat magoo is on), else 1023.
f32 LevelTable::getFarClip(u8 level) {
    if (level < 0x1C) {
        if (gCheatCodes->magoo != 0) {
            return 45.0f;
        }
        return gLevelFarClip[level];
    }
    return 1023.0f;
}

// Whether level `level` is unlocked by one of gCheatCodes's flags (all, 19 or 12 levels).
s32 LevelTable::isUnlockedByCheat(u8 level) {
    CheatCodes* c = gCheatCodes;

    if (c->unk234 != 0) {
        return level < 0x1C;
    }
    if (c->unk230 != 0) {
        return level < 0x13;
    }
    if (c->unk22C != 0) {
        return level < 0xC;
    }
    return 0;
}

// Whether level `level` can be played at this difficulty: 0..11 always, 12..18 not on easy.
s32 LevelTable::isAllowedAtDifficulty(u8 level) {
    if (level < 0xC) {
        return 1;
    }
    if (level < 0x13 && gGameSettings->difficulty == 0) {
        return 0;
    }
    return 1;
}

void* LevelTable::createObject(ObjectRecord* arg, s32 a2) {
    return unk48->makeObject(arg, a2);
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

LevelTable::~LevelTable() {
    gLevelTable = NULL;
}

LevelTable::LevelTable() {
    unk48 = 0;
    levels = NULL;
    count = 0;
    capacity = 0;
    unk58 = 0;
    unk5C = 0;
    unk64 = 0;
    unk8C = 0;
    unk48 = 0;
    gLevelTable = this;
    for (u32 i = 0; i < 3; i++) {
        unk90[i] = 0;
    }
}

u32 LevelTable::getCount() {
    return count;
}

void LevelTable::func_800CDBD4(s32 n) {
    unk68 += n;
    unk88 += n;
}

void LevelTable::func_800CDBF0(s32 n) {
    unk68 += n;
    unk84 += n;
}

void LevelTable::func_800CDC0C(s32 n) {
    unk68 += n;
    unk80 += n;
}

void LevelTable::func_800CDC28(s32 n) {
    unk68 += n;
    unk7C += n;
}

void LevelTable::func_800CDC44(s32 n) {
    unk68 += n;
    unk78 += n;
}

void LevelTable::func_800CDC60(s32 n) {
    unk68 += n;
    unk74 += n;
}

void LevelTable::func_800CDC7C(s32 n) {
    unk68 += n;
    unk70 += n;
}

void LevelTable::func_800CDC98(s32 n) {
    unk68 += n;
    unk6C += n;
}

s32 LevelTable::getTotalScore() {
    return unk68 + getExtraScore();
}

s32 LevelTable::func_800CDCE0() {
    return unk88;
}

s32 LevelTable::func_800CDCEC() {
    return unk84;
}

s32 LevelTable::func_800CDCF8() {
    return unk80;
}

s32 LevelTable::func_800CDD04() {
    return unk7C;
}

s32 LevelTable::func_800CDD10() {
    return unk78;
}

s32 LevelTable::func_800CDD1C() {
    return unk74;
}

s32 LevelTable::func_800CDD28() {
    return unk70;
}

s32 LevelTable::func_800CDD34() {
    return unk6C;
}

s32 LevelTable::getScore() {
    return unk68;
}

s32 LevelTable::getGrade() {
    return unk64;
}

s32 LevelTable::func_800CDD58() {
    return unk5C;
}

LevelInfo* LevelTable::getLevel(s32 i) {
    return levels[i];
}

void* LevelTable::getWorld() {
    return unk48;
}

GameObjectManager* LevelTable::getObjectManager() {
    return unk48;
}

LevelTable* LevelTable_GetInstance(void) {
    return gLevelTable;
}

s32 LevelTable::getLastGrade() {
    return unk64;
}

// One of the unk3C entries of unk40, at random (the gRandTable table).
u8 LevelInfo::pickRandomEntry() {
    gRandIndex = (gRandIndex + 1) & 0x3FF;
    return picks[(u8)gRandTable[gRandIndex] % pickCount];
}

s32 LevelInfo::func_800CDE04() {
    return timeLimit;
}

void LevelInfo::setStartSubscribers(s32 v) {
    startSubscribers = v;
}

s32 LevelInfo::getStartSubscribers() {
    return startSubscribers;
}

u32 LevelInfo::getUnlockScore() {
    return unlockScore;
}

// Sets unk0 to a copy of s.
void LevelInfo::func_800CDE30(const char* s) {
    if (title != NULL) {
        delete[] title;
    }
    title = new char[strlen(s) + 1];
    strcpy(title, s);
}

LevelInfo::~LevelInfo() {
    if (title != NULL) {
        delete[] title;
    }
    if (picks != NULL) {
        delete[] picks;
    }
}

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
    unk54 = 0;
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
