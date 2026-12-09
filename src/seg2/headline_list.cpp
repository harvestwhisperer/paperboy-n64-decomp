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

#ifdef NON_MATCHING
// differs: the ROM returns 1/0 through branches where ours folds the compares into sltu/sltiu
// (cases 2, 10, 11)
// Whether entry `index`'s condition holds. Kind 0x102 needs a pending special headline; the
// others test their key: 0 always, 1 the round's rating at 100, 2 a medal (unk2 3) for the
// level of the operand, 3/4 difficulty 1/2, 5/6 the boy/the girl, 7/8 the round summary's
// unk8/unkC, 9 under 50% of the subscribers served, 10 difficulty 1 or 2, 11 the operand's
// level flagged in GameSettings::unk20.
s32 HeadlineList::testCondition(u8 index) {
    GameSettings* settings = gGameSettings;
    RoundSummary* summary = &settings->unk90;
    switch (entries[index].kind) {
    case HDB_Intro:
    case HDB_Conditional:
    case HDB_Ordered:
    case HDB_Random:
    case HDB_Random2:
        switch (entries[index].key) {
        case 1:
            return summary->unk10 == 100;
        case 2: {
            s32 medal = FALSE;
            if (summary->unk4 != 0) {
                medal = summary->unk2 == 3;
            }
            if (medal) {
                if (summary->unk1 == (u8)entries[index].value2) {
                    return 1;
                }
                return 0;
            }
            break;
        }
        case 11: {
            u8 level = summary->unk1;
            if (level != (u8)entries[index].value2) {
                return 0;
            }
            if (settings->unk20[level] != 0) {
                return 1;
            }
            return 0;
        }
        case 10: {
            s32 hard = FALSE;
            if (settings->difficulty == 1) {
                hard = TRUE;
            } else if (settings->difficulty == 2) {
                hard = TRUE;
            }
            return hard;
        }
        case 3:
            return settings->difficulty == 1;
        case 4:
            return settings->difficulty == 2;
        case 5:
            return settings->unk18 == 0;
        case 6:
            return settings->unk18 == 1;
        case 7:
            return summary->unk8 != 0;
        case 8:
            return summary->unkC != 0;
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
        return gHeadlineDb->unk84 != 0;
    case HDB_General:
        break;
    }
    return 0;
}
#else
INCLUDE_ASM("src/seg2/headline_list", testCondition__12HeadlineListUc);
#endif

// The next entry of the shared random table (name_utils).
static inline u16 random() {
    gRandIndex = (gRandIndex + 1) & 0x3FF;
    return gRandTable[gRandIndex];
}

static inline HeadlineEntry* entryAt(HeadlineList* list, u8 i) {
    return &list->entries[i];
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
// is the headlines' unk84; kind 0x107 is a random general headline (0..80).
#ifdef NON_MATCHING
s32 HeadlineList::pick(s32 kind) {  // differs: the 1 of the used-flag stores is not kept in a saved register
    HeadlineDb* h = gHeadlineDb;
    u8 i;
    s32 chance;

    switch (kind) {
        case HDB_Conditional:
            for (i = 0; i < count; i++) {
                if (isAvailable(this, i, kind)) {
                    entries[i].used = 1;
                    return entries[i].value;
                }
            }
            break;
        case HDB_Event:
            chance = kind == 0x105 || kind == 0x106;
            for (i = 0; i < count; i++) {
                if (isAvailable(this, i, kind) && entries[i].value == h->unk84) {
                    if (chance) {
                        if ((random() & 3) == 0) {
                            entries[i].used = 1;
                            return entries[i].value;
                        }
                        return 0;
                    }
                    entries[i].used = 1;
                    return entries[i].value;
                }
            }
            break;
        case HDB_Intro:
        case HDB_Ordered:
        case HDB_Random:
        case HDB_Random2:
            chance = kind == 0x105 || kind == 0x106;
            for (i = 0; i < count; i++) {
                if (isAvailable(this, i, kind)) {
                    if (chance) {
                        if ((random() & 3) == 0) {
                            entries[i].used = 1;
                            return entries[i].value;
                        }
                        return 0;
                    }
                    entries[i].used = 1;
                    return entries[i].value;
                }
            }
            break;
        case HDB_General:
            for (i = 0; i < count; i++) {
                if (entryAt(this, i)->kind == kind) {
                    return h->randomGeneral();
                }
            }
            break;
    }
    return 0;
}
#else
INCLUDE_ASM("src/seg2/headline_list", pick__12HeadlineListl);
#endif

#if defined(VERSION_US)
INCLUDE_RODATA("src/seg2/headline_list", D_800B612C);

#endif
HeadlineEntry::~HeadlineEntry() {
}

HeadlineEntry::HeadlineEntry() {
    kind = 0x100;
    value = 0;
    used = 0;
    key = 0;
    value2 = -1;
}

HeadlineEntry* HeadlineList::getEntry(u8 index) {
    return &entries[index];
}

void HeadlineList::freeEntries() {
    delete[] entries;
    entries = NULL;
}

void HeadlineList::func_800D9FAC() {
}

void HeadlineList::allocEntries(u8 count) {
    entries = new HeadlineEntry[count];
    this->count = count;
}

HeadlineList::~HeadlineList() {
}

HeadlineList::HeadlineList() {
    entries = NULL;
    count = 0;
    kind = 0x101;
}
