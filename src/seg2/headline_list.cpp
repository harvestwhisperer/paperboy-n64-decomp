#include "common.h"
#include "types/headline_list.h"
#include "types/headline_db.h"
#include "src/main/name_utils.h"
#include "src/seg2/ui_commands.h"
#include "src/seg2/headline_list.h"
#include "src/seg2/game_settings.h"
#include "src/seg2/player.h"
#include "types/route.h"
#include "ids/tokens/hdb.h"

// Built -O3 (Makefile O3_SRCS): the small functions come out at the end of the TU in reverse order of definition.

HeadlineList::HeadlineList() {
    entries = NULL;
    count = 0;
    kind = HDB_Intro;
}

HeadlineList::~HeadlineList() {
}

void HeadlineList::allocEntries(u8 count) {
    entries = new HeadlineEntry[count];
    this->count = count;
}

void HeadlineList::func_800D9FAC() {
}

void HeadlineList::freeEntries() {
    delete[] entries;
    entries = NULL;
}

HeadlineEntry* HeadlineList::getEntry(u8 index) {
    return &entries[index];
}

HeadlineEntry::HeadlineEntry() {
    kind = 0x100;
    value = 0;
    used = 0;
    key = 0;
    value2 = -1;
}

HeadlineEntry::~HeadlineEntry() {
}

static inline s32 difficultyOf(GameSettings* s) {
    return s->difficulty;
}

// Whether entry `index`'s condition holds. Kind 0x102 needs a pending special headline; the
// others test their key: 0 always, 1 all subscribers served, 2 a new gold medal (bestGrade 3) on the
// level of the operand, 3/4 difficulty 1/2, 5/6 the boy/the girl, 7/8 the level's first/second
// coin found in the round, 9 under 50% of the subscribers served, 10 difficulty 1 or 2, 11 the operand's
// level flagged in GameSettings::goalMet.
s32 HeadlineList::testCondition(u8 index) {
    GameSettings* settings = gGameSettings;
    RoundSummary* summary = &settings->roundSummary;
    switch (entries[index].kind) {
    case HDB_Intro:
    case HDB_Conditional:
    case HDB_Ordered:
    case HDB_Random:
    case HDB_Random2:
        switch (entries[index].key) {
        case 1:
            return summary->deliveryPct == 100;
        case 2: {
            s32 medal = FALSE;
            if (summary->newBest != 0) {
                medal = summary->bestGrade == 3;
            }
            if (medal) {
                if (summary->level == (u8)entries[index].value2) {
                    return 1;
                }
            }
            return 0;
        }
        case 11: {
            u8 level = summary->level;
            if (level == (u8)entries[index].value2) {
                if (settings->goalMet[level] != 0) {
                    return 1;
                }
            }
            return 0;
        }
        case 10:
            return difficultyOf(settings) == 1 || difficultyOf(settings) == 2;
        case 3:
            return settings->difficulty == 1;
        case 4:
            return settings->difficulty == 2;
        case 5:
            return settings->girl == 0;
        case 6:
            return settings->girl == 1;
        case 7:
            return summary->firstCoin != 0;
        case 8:
            return summary->secondCoin != 0;
        case 9: {
            Route* route = gRoute;
            route->updateStats();
            return (u32)route->subPct < 50;
        }
        case 0:
            return 1;
        }
        break;
    case HDB_Event:
        return gHeadlineDb->queuedEvent != 0;
    case HDB_General:
        break;
    }
    return 0;
}

// The next entry of the shared random table (name_utils).
static inline u16 random() {
    gRandIndex = (gRandIndex + 1) & (RAND_TABLE_SIZE - 1);
    return gRandTable[gRandIndex];
}

// Whether entry i is of the given kind.
static inline s32 isKind(HeadlineList* list, u8 i, s32 kind) {
    return list->entries[i].kind == kind;
}

// Whether entry i is of the given kind, unused, and its condition holds.
static inline s32 isAvailable(HeadlineList* list, u8 i, s32 kind) {
    s32 ok = FALSE;
    if (list->entries[i].kind == kind && list->entries[i].used == 0) {
        ok = list->testCondition(i) != 0;
    }
    return ok;
}

// Picks the first available entry of the kind, marks it used and returns its value (0: none).
// Kinds 0x105 and 0x106 are taken only one time in four; kind 0x102 only the entry whose value
// is the headlines' pending one; kind 0x107 is a random general headline (0..80).
s32 HeadlineList::pick(s32 kind) {
    HeadlineDb* h = gHeadlineDb;
    u8 i;

    switch (kind) {
        case HDB_Conditional:
            for (i = 0; i < count; i++) {
                if (isAvailable(this, i, kind)) {
                    entries[i].setUsed(1);
                    return entries[i].value;
                }
            }
            break;
        case HDB_Event:
            for (i = 0; i < count; i++) {
                if (isAvailable(this, i, kind) && entries[i].value == h->queuedEvent) {
                    if (kind == HDB_Random || kind == HDB_Random2) {
                        if ((random() & 3) == 0) {
                            entries[i].setUsed(1);
                            return entries[i].value;
                        }
                        return 0;
                    }
                    entries[i].setUsed(1);
                    return entries[i].value;
                }
            }
            break;
        case HDB_Intro:
        case HDB_Ordered:
        case HDB_Random:
        case HDB_Random2:
            for (i = 0; i < count; i++) {
                if (isAvailable(this, i, kind)) {
                    if (kind == HDB_Random || kind == HDB_Random2) {
                        if ((random() & 3) == 0) {
                            entries[i].setUsed(1);
                            return entries[i].value;
                        }
                        return 0;
                    }
                    entries[i].setUsed(1);
                    return entries[i].value;
                }
            }
            break;
        case HDB_General:
            for (i = 0; i < count; i++) {
                if (isKind(this, i, kind)) {
                    return h->randomGeneral();
                }
            }
            break;
    }
    return 0;
}
