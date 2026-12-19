#include "common.h"
#include "types/game.h"
#include "types/headline_db.h"
#include "src/main/headline_lists.h"
#include "src/main/headline_page.h"
#include "src/main/name_utils.h"
#include "src/seg2/directory_stack.h"
#include "src/seg2/ui_commands.h"
#include "src/seg2/headline_db.h"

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
        char buf[0x10];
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
    gRandIndex = (gRandIndex + 1) & 0x3FF;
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

// Makes the current level's unused kind-0x102 headline with this value the next one, unless
// one is already set.
void HeadlineDb::queueSpecial(s32 value) {
    if (queuedEvent == 0) {
        HeadlineList* list = findList(gGameSubContext->levelName);
        u32 i;
        for (i = 0; i < list->count; i++) {
            HeadlineEntry* e = list->getEntry(i);
            s32 match = FALSE;
            if (e->kind == 0x102 && e->value == value) {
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
// it, in turn (0x101..0x107); a kind-0x107 pick is a general headline (*general = 1).
s32 HeadlineDb::pickNext(char* name, s32* general) {
    HeadlineList* list = findList(name);
    s32 r;

    switch (list->kind) {
        case 0x101:
            r = list->pick(0x101);
            if (r != 0) {
                return r;
            }
            keepKind(list);
        case 0x102:
            r = list->pick(0x102);
            if (r != 0) {
                return r;
            }
            keepKind(list);
        case 0x103:
            r = list->pick(0x103);
            if (r != 0) {
                return r;
            }
            keepKind(list);
        case 0x104:
            r = list->pick(0x104);
            if (r != 0) {
                return r;
            }
            keepKind(list);
        case 0x105:
            r = list->pick(0x105);
            if (r != 0) {
                return r;
            }
            keepKind(list);
        case 0x106:
            r = list->pick(0x106);
            if (r != 0) {
                return r;
            }
            keepKind(list);
        case 0x107:
            r = list->pick(0x107);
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
        if (list->kind == 0x107 || gGeneralHeadlinesOnly != 0) {
            general = TRUE;
            if (page >= 81 || gGeneralHeadlinesOnly != 0) {
                list->kind = 0x101;
                sub->lastHeadlinePage = 0;
                sub->headlineRun = 0;
                sub->setNextState(4);
            }
        } else if (page >= pageCount) {
            page = 0;
            list->kind = 0x107;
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
