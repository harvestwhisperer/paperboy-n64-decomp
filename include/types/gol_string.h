#ifndef GOL_STRING_H
#define GOL_STRING_H

#include "common.h"

class GolString {
  public:
    /* 0x0 */ u16* data;
    /* 0x4 */ u16 capacity;
    /* 0x6 */ u16 start;
    /* 0x8 */ u16 length;

    s32 countLines();
    void copyLineToName8(u8* dst);
    void copyLineToAscii(u8* dst);
    void func_800101F0() asm("func_800101F0");
    s32 copyFrom(u16* src);
    s32 copyFromString(GolString* src);
    s32 equals(u16* src);
    s32 equalsString(GolString* src);
    s32 append(u16* src);
    s32 appendString(GolString* src);
    void nextLine();
    void firstLine();
    void selectAll();
    s32 attach(GolString* src);
    s32 attachBuffer(u16* d, u16 cap);
    u16* charAt(s32 index);
    ~GolString();
    GolString();

    u16 size(void) {
        u16 result = length - start;
        return result;
    }
};

#endif
