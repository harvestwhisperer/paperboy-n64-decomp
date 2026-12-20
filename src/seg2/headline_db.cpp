#include "common.h"
#include "types/game.h"
#include "types/headline_db.h"
#include "src/main/headline_lists.h"
#include "src/main/headline_page.h"
#include "src/main/name_utils.h"
#include "src/seg2/directory_stack.h"
#include "src/seg2/ui_commands.h"
#include "src/seg2/headline_db.h"
#include "ids/tokens/hdb.h"

s32 gGeneralHeadlinesOnly = FALSE;

// An unused "NULL" of a header's inline function.
static inline const char* nullName() {
    return "NULL";
}

// Enters the UI directory.
static inline void enterUI(DirectoryStack* dir) {
    dir->push("UI");
}

HeadlineDb::HeadlineDb() {
    u8 i;

    loaded = FALSE;
    gHeadlineDb = this;
    count = 0;
    queuedEvent = 0;
    for (i = 0; i < HEADLINE_LIST_COUNT; i++) {
        lists[i] = NULL;
    }
    pageCount = 189;
    title[0] = '\0';
}

HeadlineDb::~HeadlineDb() {
    gHeadlineDb = NULL;
}

// Adds a list of count entries with this name.
HeadlineList* HeadlineDb::addList(const char* name, u8 count) {
    HeadlineList* list;
    lists[this->count] = new HeadlineList;
    list = lists[this->count];
    Name8_ToBaseName(list->name, name);
    list->allocEntries(count);
    this->count++;
    return list;
}

// Reads headline.hdb from the UI directory.
void HeadlineDb::load() {
    DirectoryStack* dir = gDirectoryStack;
    loaded = TRUE;
    enterUI(dir);
    Headline_LoadLists("headline.hdb");
    dir->pop();
}

void HeadlineDb::freeLists() {
    u8 i;

    loaded = FALSE;
    for (i = 0; i < HEADLINE_LIST_COUNT; i++) {
        lists[i]->freeEntries();
        delete lists[i];
        lists[i] = NULL;
    }
}

// The list whose name is the given one, upper-cased (NULL: none).
HeadlineList* HeadlineDb::findList(char* name) {
    u32 i;
    for (i = 0; i < HEADLINE_LIST_COUNT; i++) {
        char buf[16];
        char* upper = strupr(name);
        Name8_ToString(buf, lists[i]->name);
        if (strcmp(buf, upper) == 0) {
            return lists[i];
        }
    }
    return NULL;
}

// A random general headline, 0..80.
s32 HeadlineDb::randomGeneral() {
    gRandIndex = (gRandIndex + 1) & (RAND_TABLE_SIZE - 1);
    return (u16)(gRandTable[gRandIndex] % 81);
}

void HeadlineDb::setTitle(const char* name) {
    strcpy(title, name);
}

void HeadlineDb::setPageName(const char* name) {
    strcpy(pageName, name);
}

void HeadlineDb::func_800DA580() {
}

// Makes the current level's unused HDB_Event headline with this value the next one, unless
// one is already set.
void HeadlineDb::queueSpecial(s32 value) {
    if (queuedEvent == 0) {
        HeadlineList* list = findList(gGameSubContext->levelName);
        u32 i;
        for (i = 0; i < list->count; i++) {
            HeadlineEntry* e = list->getEntry(i);
            s32 match = FALSE;
            if (e->kind == HDB_Event && e->value == value) {
                match = e->used == 0;
            }
            if (match && queuedEvent == 0) {
                queuedEvent = value;
            }
        }
    }
}

// Clears the used flag of every entry of every list.
void HeadlineDb::resetUsed() {
    u8 i;

    for (i = 0; i < HEADLINE_LIST_COUNT; i++) {
        HeadlineList* list = lists[i];
        for (u8 j = 0; j < list->count; j++) {
            HeadlineEntry* e = list->getEntry(j);
            e->used = 0;
        }
    }
}

// A load of the kind that nothing uses stands after each failed pick; what it served is not known.
static inline void keepKind(HeadlineList* list) {
    s32 kind = list->kind;
    list->kind = kind;
}

// The next headline of the named level's list: entries of the list's kind and the kinds after
// it, in turn (HDB_Intro..HDB_General); an HDB_General pick is a general headline (*general = 1).
s32 HeadlineDb::pickNext(char* name, s32* general) {
    HeadlineList* list = findList(name);
    s32 r;

    switch (list->kind) {
        case HDB_Intro:
            r = list->pick(HDB_Intro);
            if (r != 0) {
                return r;
            }
            keepKind(list);
        case HDB_Event:
            r = list->pick(HDB_Event);
            if (r != 0) {
                return r;
            }
            keepKind(list);
        case HDB_Conditional:
            r = list->pick(HDB_Conditional);
            if (r != 0) {
                return r;
            }
            keepKind(list);
        case HDB_Ordered:
            r = list->pick(HDB_Ordered);
            if (r != 0) {
                return r;
            }
            keepKind(list);
        case HDB_Random:
            r = list->pick(HDB_Random);
            if (r != 0) {
                return r;
            }
            keepKind(list);
        case HDB_Random2:
            r = list->pick(HDB_Random2);
            if (r != 0) {
                return r;
            }
            keepKind(list);
        case HDB_General:
            r = list->pick(HDB_General);
            *general = 1;
            return r;
    }
    return 0;
}

// Picks the headline page of the current level (GameSubContext::levelName) and loads it from
// "GENERAL.HLB" or "HEADLINE.HLB" in the UI directory.
void HeadlineDb::loadPage() {
    GameSubContext* sub = gGameSubContext;
    s32 general = FALSE;
    HeadlineList* list = findList(sub->levelName);
    u32 page;

    if (sub->headlineRun != 0) {
        page = sub->lastHeadlinePage;
        page++;
        if (list->kind == HDB_General || gGeneralHeadlinesOnly != 0) {
            general = TRUE;
            if (page >= 81 || gGeneralHeadlinesOnly != 0) {
                list->kind = HDB_Intro;
                sub->lastHeadlinePage = 0;
                sub->headlineRun = 0;
                sub->setNextState(4);
            }
        } else if (page >= pageCount) {
            page = 0;
            list->kind = HDB_General;
            general = TRUE;
        }
    } else if (sub->repeatHeadline != 0) {
        page = sub->lastHeadlinePage;
    } else {
        page = gHeadlineDb->pickNext(sub->levelName, &general);
    }
    sub->lastHeadlinePage = page;
    sub->setHeadlinePage(page);
    enterUI(gDirectoryStack);
    if (general) {
        Headline_LoadPage("GENERAL.HLB");
    } else {
        Headline_LoadPage("HEADLINE.HLB");
    }
    gDirectoryStack->pop();
}
// Linker junk after "HEADLINE.HLB".
#if defined(VERSION_PAL)
RODATA_JUNK("0x4C, 0x42, 0x00, 0x48, 0x45, 0x41, 0x44, 0x4C, 0x49, 0x4E, 0x45");
#else
RODATA_JUNK("0x53, 0x5F, 0x41, 0x54, 0x54, 0x41, 0x43, 0x4B, 0x00, 0x00, 0x00");
#endif
