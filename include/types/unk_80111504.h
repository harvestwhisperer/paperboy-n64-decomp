#ifndef UNK_80111504_H
#define UNK_80111504_H

#include "common.h"
#include "types/unk_800EFF10.h"
#include "types/unk_800EF238.h"

// The effect system (tu_D9810): one instance, D_80129040 while it lives; two members, tu_B78F0's
// object and tu_B4920's table (the destructor destroys both with 2, then frees itself).
class Unk_80111504 {
  public:
    /* 0x000 */ Unk_800EFF10 unk0;
    /* 0x004 */ Unk_800EF238 table;

    Unk_80111504() asm("func_80111504");
    ~Unk_80111504();

    void func_80111430(s32 n) asm("func_80111430");
    void func_8011144C() asm("func_8011144C");
    void func_80111478() asm("func_80111478");
};
SIZE_ASSERT(Unk_80111504, 0x37C);

#endif
