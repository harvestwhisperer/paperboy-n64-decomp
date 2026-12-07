#ifndef UNK_800BC418_H
#define UNK_800BC418_H

#include "common.h"
#include "types/unk_800BC580.h"

struct Unk_800EB3C8;

// An object database (`<name>.ODB`) as D_801286E0's func_800F3CE8 returns it.
struct Unk_800F3CE8 {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ Unk_800EB3C8* data;
};

// A world object of up to two animated track objects (one per part name of its variant; a
// part named like an earlier one is skipped), each with an optional object database.
class Unk_800BC418 : public Unk_800BC580 {
  public:
    /* 0x18 */ Unk_800EB3C8* data;    // data of the shown part's database (animation ids)
    /* 0x1C */ Unk_800EB3C8* datas[2];
    /* 0x24 */ Unk_800F3CE8* odbs[2];

    Unk_800BC418() asm("__12Unk_800BC418");
    void vfunc2() asm("func_8011620C");
    s32 vfunc3(s32 steps) asm("func_801161AC"); // 1 when the animation has ended, 2 when ...
    s32 vfunc4() asm("func_80116168");
    ~Unk_800BC418();
    s32 vfunc6(Unk_800C79C0* desc, u8 variant, s32 binary) asm("func_80115ED0");
    s32 vfunc10() asm("func_80116344");
    void vfunc11(s32 index) asm("func_801160F8");
    virtual s32 vfunc12() asm("func_8011633C");

    Unk_800EB3C8* func_8011634C() asm("func_8011634C");
};
SIZE_ASSERT(Unk_800BC418, 0x2C);

#endif
