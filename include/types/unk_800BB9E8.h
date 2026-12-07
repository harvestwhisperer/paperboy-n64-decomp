#ifndef UNK_800BB9E8_H
#define UNK_800BB9E8_H

#include "common.h"
#include "types/unk_800BB200.h"
#include "types/unk_800EFF10.h"

// tu_D9020's behaviour (kind 0x34): sets off along its object's direction at `speed` (key
// 0x32) and moves it with a ground probe at 0x14 (the update is still asm).
class Unk_800BB9E8 : public Unk_800BB200 {
  public:
    /* 0x0C */ void* unkC;   // vfunc2's argument
    /* 0x10 */ f32 speed;    // key 0x32, or func_8011127C's
    /* 0x14 */ Unk_800EFEBC probe;

    virtual void vfunc2(Unk_800BB200_Arg arg) asm("func_80111274"); // first: the key function
    virtual void vfunc3() asm("func_801111C8");
    virtual void vfunc4(s32 dt) asm("func_80110C40");
    ~Unk_800BB9E8();
    Unk_800BB9E8() asm("__12Unk_800BB9E8");
    void func_8011127C(f32 speed) asm("func_8011127C");
};
SIZE_ASSERT(Unk_800BB9E8, 0x80);

#endif
