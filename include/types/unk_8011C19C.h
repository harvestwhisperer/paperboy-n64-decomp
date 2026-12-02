#ifndef UNK_8011C19C_H
#define UNK_8011C19C_H

#include "common.h"
#include "types/unk_8011B00C.h"

// tu_E4560: a record of type 0x30000 (effect Unk_800BC8F8): `unk6C` names a resource that
// loads into list 2 of D_80129590 (Unk_8011C070::func_8011B3E8).
struct Unk_8011C19C : Unk_8011AFC4 {
    /* 0x20 */ char unk20[8];
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 unk30;
    /* 0x34 */ s32 unk34;
    /* 0x38 */ s32 unk38;
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ s32 unk40;
    /* 0x44 */ s32 unk44;
    /* 0x48 */ Unk_8011B00C_Sub unk48;
    /* 0x54 */ Unk_8011B00C_Sub unk54;
    /* 0x60 */ Unk_8011B00C_Sub unk60;
    /* 0x6C */ char unk6C[8];
    /* 0x74 */ Unk_8011B00C_Sub unk74;
    /* 0x80 */ s32 unk80;
    /* 0x84 */ s32 unk84;
    /* 0x88 */ s32 unk88;

    Unk_8011C19C() asm("func_8011C19C");
    ~Unk_8011C19C();
};
SIZE_ASSERT(Unk_8011C19C, 0x8C);

#endif
