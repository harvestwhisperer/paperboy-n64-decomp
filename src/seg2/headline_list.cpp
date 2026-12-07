#include "common.h"
#include "types/headline_list.h"
#include "types/headline_db.h"
#include "src/main/name_utils.h"
#include "src/seg2/ui_commands.h"
#include "src/seg2/headline_list.h"

INCLUDE_ASM("src/seg2/headline_list", testCondition__12HeadlineListUc);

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
        case 0x103:
            for (i = 0; i < count; i++) {
                if (isAvailable(this, i, kind)) {
                    entries[i].used = 1;
                    return entries[i].value;
                }
            }
            break;
        case 0x102:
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
        case 0x101:
        case 0x104:
        case 0x105:
        case 0x106:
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
        case 0x107:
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
