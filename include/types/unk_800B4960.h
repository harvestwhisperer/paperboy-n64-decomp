#ifndef UNK_800B4960_H
#define UNK_800B4960_H

#include "common.h"
#include "types/unk_800B47B0.h"

// tu_96EA0: a level section (Unk_800B47B0) built by tu_8A720's state from a script; its one
// instance is D_801274C0. unk48 is D_801286E0 (tu_CA860) when loaded.
class Unk_800B4960 : public Unk_800B47B0 {
  public:
    /* 0x48 */ Unk_800B8730* unk48;
    /* 0x4C */ u8 pad4C[0x20];
    /* 0x6C */ char unk6C[9];

    virtual void* vfunc1(Unk_800F1B78* arg, s32 a2) asm("func_800CEAC0");
    void func_800CEB28() asm("func_800CEB28");
    void func_800CEB44(const char* path, const char* name) asm("func_800CEB44"); // name: unused
    ~Unk_800B4960();
    Unk_800B4960() asm("func_800CEBB4");
    void func_800CEBF4(char* out) asm("func_800CEBF4");
    void func_800CEC18(const char* name) asm("func_800CEC18");
    virtual void* vfunc2() asm("func_800CEC34");
    static Unk_800B4960* func_800CEC40() asm("func_800CEC40");
};

#endif
