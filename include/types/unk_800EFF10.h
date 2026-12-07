#ifndef UNK_800EFF10_H
#define UNK_800EFF10_H

#include "common.h"
#include "types/vector.h"

class Unk_800EFEBC;

// tu_B78F0's class with one instance (D_801286B0 while it lives); the base of tu_D9810's
// effect system. Only what tu_D9810 needs is declared here.
class Unk_800EFF10 {
  public:
    /* 0x0 */ void* unk0; // read by func_800EFCE4

    Unk_800EFF10() asm("func_800EFF10");
    ~Unk_800EFF10();

    s32 func_800EF510(Unk_800EFEBC* probe) asm("func_800EF510"); // finds the ground below
    // Casts a ray from `from` to `to`; the hit point, TRUE on a hit.
    s32 func_800EFC40(Vec3f* from, Vec3f* to, s32 arg, Vec3f* point) asm("func_800EFC40");
    void func_800EFCCC(void* arg) asm("func_800EFCCC"); // sets unk0
    // Casts a ray from `from` to `to`: the hit point and normal, TRUE on a hit.
    s32 func_800EFAE0(Vec3f* from, Vec3f* to, void* info, Vec3f* point, Vec3f* normal, s32 arg) asm("func_800EFAE0");
    void func_800EFCD4() asm("func_800EFCD4");
    void func_800EFCDC() asm("func_800EFCDC");
};

#endif
