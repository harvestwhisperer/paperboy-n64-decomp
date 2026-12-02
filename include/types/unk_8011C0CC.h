#ifndef UNK_8011C0CC_H
#define UNK_8011C0CC_H

#include "common.h"
#include "types/unk_8011B00C.h"

// tu_E4490: a record of type 0x50000 (effect Unk_800BC810): `unk20` names a resource that
// loads into list 1 of D_80129590 (Unk_8011C070::func_8011B618).
struct Unk_8011C0CC : Unk_8011AFC4 {
    /* 0x20 */ char unk20[8];
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ Unk_8011B00C_Sub unk30;

    Unk_8011C0CC() asm("func_8011C0CC");
    ~Unk_8011C0CC();
};
SIZE_ASSERT(Unk_8011C0CC, 0x3C);

#endif
