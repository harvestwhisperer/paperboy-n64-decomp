#ifndef UNK_800B4A38_H
#define UNK_800B4A38_H

#include "common.h"
#include "types/unk_800B47B0.h"

// tu_98090: a level section (Unk_800B47B0) the six game states build (constructor) and load
// (func_800CFEC4) from a script in a named directory, then from the hazard's own `<TYPE>.LDB`;
// its one instance is D_80127530. unk48 is D_80128010 (tu_A2C70) when loaded.
class Unk_800B4A38 : public Unk_800B47B0 {
  public:
    /* 0x48 */ void* unk48;
    /* 0x4C */ char name[0x20];
    /* 0x6C */ char unk6C[9];

    void func_800CFCB0() asm("func_800CFCB0");
    virtual void* vfunc1(Unk_800CEAC0* arg, s32 a2) asm("func_800CFE7C");
    void func_800CFE9C() asm("func_800CFE9C");
    void func_800CFEC4(const char* dir, const char* path) asm("func_800CFEC4");
    ~Unk_800B4A38();
    Unk_800B4A38() asm("func_800CFFC0");
    void func_800D0000(char* out) asm("func_800D0000");
    void func_800D0024(const char* name) asm("func_800D0024");
    virtual void* vfunc2() asm("func_800D0040");
    static Unk_800B4A38* func_800D004C() asm("func_800D004C");
};

#endif
