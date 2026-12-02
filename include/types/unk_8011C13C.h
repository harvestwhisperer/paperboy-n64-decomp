#ifndef UNK_8011C13C_H
#define UNK_8011C13C_H

#include "common.h"
#include "types/unk_8011AFC4.h"

// tu_E4500: a record of type 0x60000 (effect Unk_800BC880); nothing to load.
struct Unk_8011C13C : Unk_8011AFC4 {
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;

    Unk_8011C13C() asm("func_8011C13C");
    ~Unk_8011C13C();
};
SIZE_ASSERT(Unk_8011C13C, 0x30);

#endif
