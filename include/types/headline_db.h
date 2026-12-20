#ifndef HEADLINE_DB_H
#define HEADLINE_DB_H

#include "common.h"
#include "ids/levels.h"
#include "types/headline_list.h"

#define HEADLINE_LIST_COUNT LEVEL_COUNT

// headline_db: the headlines (its one instance is gHeadlineDb, GameSubContext::headlineDb): the named
// lists of headline.hdb, one per level, and the files that hold the headline pages
// ("GENERAL.HLB", "HEADLINE.HLB").
class HeadlineDb {
  public:
    /* 0x000 */ s32 loaded; // headline.hdb has been read
    /* 0x004 */ u8 pad4[0xC];
    /* 0x010 */ HeadlineList* lists[HEADLINE_LIST_COUNT];
    /* 0x080 */ u8 count;
    /* 0x084 */ s32 queuedEvent; // an HDB_Event headline to show next (0: none)
    /* 0x088 */ char title[60];
    /* 0x0C4 */ char pageName[60]; // a level name
    /* 0x100 */ u32 pageCount;

    s32 pickNext(char* name, s32* general);
    void loadPage();
    void resetUsed();
    void queueSpecial(s32 value);
    void func_800DA580() asm("func_800DA580");
    void setPageName(const char* name);
    void setTitle(const char* name);
    s32 randomGeneral();
    HeadlineList* findList(char* name);
    void freeLists();
    void load();
    HeadlineList* addList(const char* name, u8 count);
    ~HeadlineDb();
    HeadlineDb();
};
SIZE_ASSERT(HeadlineDb, 0x104);

#endif
