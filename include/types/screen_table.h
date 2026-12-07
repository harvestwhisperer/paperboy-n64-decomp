#ifndef SCREEN_TABLE_H
#define SCREEN_TABLE_H

#include "common.h"

// One entry of screen_table's screen table (gScreenTableEntries): a screen id and its four-letter name;
// the table ends with id 0x39.
struct ScreenTable_Entry {
    /* 0x0 */ s32 id;
    /* 0x4 */ const char* name;
};
SIZE_ASSERT(ScreenTable_Entry, 0x8);

// screen_table's screen-name table: the front-end state makes the one instance (gScreenTable points
// at it while it lives); it counts the table and maps screen ids to names.
class ScreenTable {
  public:
    /* 0x0 */ s32 count;

    ScreenTable();
    ~ScreenTable();

    void release();
    void init();
    void countScreens();
    const char* getScreenName(s32 id);
};
SIZE_ASSERT(ScreenTable, 0x4);

#endif
