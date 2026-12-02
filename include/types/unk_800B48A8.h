#ifndef UNK_800B48A8_H
#define UNK_800B48A8_H

#include "common.h"

// seg2's name table (tu_96380, worker S2's): `capacity` 16-byte entries of a 12-character name
// and a value, the vtable after them. Only what tu_90C10 uses is declared here.
struct Unk_800B48A8_Entry {
    /* 0x00 */ char name[12];
    /* 0x0C */ s32 value;
};

class Unk_800B48A8 {
  public:
    /* 0x00 */ Unk_800B48A8_Entry* entries;
    /* 0x04 */ u32 capacity;
    /* 0x08 */ // vtable

    Unk_800B48A8() asm("func_800CE388");
    virtual ~Unk_800B48A8();                            // func_800CE338
    virtual void vfunc2(u32 capacity) asm("func_800CE2A4"); // allocates the entries
    virtual void vfunc3() asm("func_800CE26C");             // frees them

    s32 func_800CE004(const char* name) asm("func_800CE004");          // value of name, or 0
    void func_800CE10C(const char* name, s32 value) asm("func_800CE10C"); // adds name
};

#endif
