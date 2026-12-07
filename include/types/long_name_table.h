#ifndef LONG_NAME_TABLE_H
#define LONG_NAME_TABLE_H

// The inline members are emitted (global) in long_name_table only.
#pragma interface

#include "common.h"

// One slot of LongNameTable: a name of up to 12 characters (not terminated when full) and its
// value (NULL: free).
struct LongNameTable_Entry {
    /* 0x00 */ char name[12];
    /* 0x0C */ void* value;
};
SIZE_ASSERT(LongNameTable_Entry, 0x10);

// long_name_table: seg2's name table, GolNameTable (main gol_name_table) with 12-character names and a
// capacity rounded up to a prime: open addressing, asserts on a duplicate name or a full table.
// Base of the tables in track_obj_manager, ui_manager, object_table and game_object_manager.
class LongNameTable {
  public:
    /* 0x00 */ LongNameTable_Entry* entries;
    /* 0x04 */ u32 capacity;
    /* 0x08 */ // vtable

    virtual ~LongNameTable();
    virtual void init(u32 size);
    virtual void clear();

    LongNameTable();

    void findByValue(void* value, char* out);
    void* findByName(const char* name);
    void addName(const char* name, void* value);
    s32 hasEntries();
    u32 hash(const char* name);
};
SIZE_ASSERT(LongNameTable, 0xC);

#endif
