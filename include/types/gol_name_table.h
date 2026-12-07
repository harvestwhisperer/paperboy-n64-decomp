#ifndef GOL_NAME_TABLE_H
#define GOL_NAME_TABLE_H

#include "common.h"

struct GolNameTable_Entry {
    /* 0x00 */ char name[8];
    /* 0x08 */ void* value;
};

struct GolNameTable {
    /* 0x00 */ GolNameTable_Entry* entries;
    /* 0x04 */ u32 capacity;
    /* 0x08 */ /* vptr */

    virtual ~GolNameTable();
    virtual inline void init(u32 size);
    virtual void clear();

    GolNameTable();

    void addName(const char* name, void* value);
    static void setHeapId(s32 val);
    void findByValue(void* value, char* out);
    void* findByName(const char* name);
    s32 hasEntries();
    u32 hash(const char* name);
};

#endif // GOL_NAME_TABLE_H
