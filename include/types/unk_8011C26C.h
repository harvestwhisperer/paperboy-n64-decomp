#ifndef UNK_8011C26C_H
#define UNK_8011C26C_H

#include "common.h"
#include "types/unk_8011B00C.h"

// tu_E4630: a record of type 0x20000 (effect Unk_800BC960); nothing to load.
struct Unk_8011C26C : Unk_8011AFC4 {
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ char unk2C[8];
    /* 0x34 */ s32 unk34;
    /* 0x38 */ Unk_8011B00C_Sub unk38;

    Unk_8011C26C() asm("func_8011C26C");
    ~Unk_8011C26C();
};
SIZE_ASSERT(Unk_8011C26C, 0x44);

// tu_E4630: a record of type 0x10000 (effect Unk_800BC9F0); nothing to load.
struct Unk_8011C2DC : Unk_8011AFC4 {
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ char unk30[8];
    /* 0x38 */ Unk_8011B00C_Sub unk38;

    Unk_8011C2DC() asm("func_8011C2DC");
    ~Unk_8011C2DC();
};
SIZE_ASSERT(Unk_8011C2DC, 0x44);

#endif
