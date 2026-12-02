#ifndef UNK_8011CB30_H
#define UNK_8011CB30_H

#pragma interface

#include "common.h"
#include "types/unk_8011C9A4.h"

// tu_E4DB0: the effects' six resource lists, the one instance D_80129590 (made by
// Unk_801198C8::func_80119818__12Unk_801198C8). Records of type 0x50000 load into list 1, 0x30000 into list 2,
// 0x60000 into list 5 (Unk_8011C070).
class Unk_8011CB30 {
  public:
    /* 0x00 */ Unk_8011C9A4 lists[6];

    Unk_8011CB30() asm("func_8011CB30");
    ~Unk_8011CB30();

    void func_8011C9D0(void* arg) asm("func_8011C9D0");
    void func_8011CA24() asm("func_8011CA24");
    void func_8011CA2C() asm("func_8011CA2C");
    void func_8011CA70() asm("func_8011CA70");
};
SIZE_ASSERT(Unk_8011CB30, 0x78);

#endif
