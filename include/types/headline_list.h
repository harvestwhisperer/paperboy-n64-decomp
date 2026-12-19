#ifndef HEADLINE_LIST_H
#define HEADLINE_LIST_H

#include "common.h"

/* One entry of an HeadlineList list (constructor __13HeadlineEntry), read by Headline_LoadLists from
 * headline.hdb: a kind token (0x101..0x107), a value (the headline's number), the condition
 * key testCondition tests (0..11) and its operand. */
class HeadlineEntry {
  public:
    /* 0x00 */ s32 kind;
    /* 0x04 */ s32 value;
    /* 0x08 */ s32 used; // set once the entry has been picked
    /* 0x0C */ s32 key;
    /* 0x10 */ s8 value2;

    ~HeadlineEntry();
    HeadlineEntry();
    void setUsed(s32 on) { used = on; }
};
SIZE_ASSERT(HeadlineEntry, 0x14);

/* A named list of HeadlineEntry entries (constructor __12HeadlineList), kept in HeadlineDb's
 * table: the headlines of one level. */
class HeadlineList {
  public:
    /* 0x00 */ HeadlineEntry* entries;
    /* 0x04 */ u8 count;
    /* 0x08 */ s32 kind; // the kind of entry picked next (0x101..0x107)
    /* 0x0C */ char name[8];

    s32 testCondition(u8 index);
    s32 pick(s32 kind);
    HeadlineEntry* getEntry(u8 index);
    void freeEntries();
    void func_800D9FAC() asm("func_800D9FAC");
    void allocEntries(u8 count);
    ~HeadlineList();
    HeadlineList();
};
SIZE_ASSERT(HeadlineList, 0x14);

#endif
