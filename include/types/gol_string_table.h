#ifndef GOL_STRING_TABLE_H
#define GOL_STRING_TABLE_H

#include "common.h"

class GolString;

class GolStringTable {
  public:
    /* 0x00 */ u8 loaded;
    /* 0x04 */ u16* data;
    /* 0x08 */ u16* indices;
    /* 0x0C */ u16 count;

    virtual ~GolStringTable();
    virtual s32 cleanup() asm("func_80045D8C");
    virtual s32 load(const char* filename) asm("func_800459A0");
    virtual void freeBuffers() asm("func_80045D3C");

    GolStringTable();

    u16 find(u16* key) asm("func_80045C18");
    u16* getEntry(u16 index);
    s32 copyTo(GolString* dst, u16 index);
    s32 init();
    static void setHeapId(s32 value) asm("func_80045ED0");
    u16 getCount() asm("func_80045EDC");
    u16 findIndirect(u16** key) asm("func_80045EE8");
    u8 isLoaded() asm("func_80045F0C");
};

#endif
