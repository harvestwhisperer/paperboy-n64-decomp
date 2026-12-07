#ifndef UNK_800F097C_H
#define UNK_800F097C_H

#include "common.h"

// tu_B8300: a named block of bytes, one of the arrays a game object and its record carry
// (Unk_800B8BC8::blobs, Unk_800F1B78::blobs). func_800F089C copies another one.
class Unk_800F097C {
  public:
    /* 0x00 */ char name[8];
    /* 0x08 */ u32 size;
    /* 0x0C */ u8* data;
    /* 0x10 */ u8 unk10;

    void func_800F0850(u32 size) asm("func_800F0850");
    void func_800F0880(const char* name) asm("func_800F0880");
    void func_800F089C(Unk_800F097C* src) asm("func_800F089C");
    void func_800F0914(Unk_800F097C* src) asm("func_800F0914");
    void func_800F0920() asm("func_800F0920");
    ~Unk_800F097C();
    Unk_800F097C() asm("__12Unk_800F097C");
};
SIZE_ASSERT(Unk_800F097C, 0x14);

#endif
