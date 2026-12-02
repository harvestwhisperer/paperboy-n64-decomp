#ifndef UNK_8011C34C_H
#define UNK_8011C34C_H

#include "common.h"
#include "types/unk_8011B00C.h"

struct Unk_800CAA20;

struct Unk_8011C34C_Item {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ s32 unk4;
};

// tu_E4710: a record of type 0x70000 (effect Unk_800BCA78): `unk20` names a resource of which
// `count` handles load into list 5 of D_80129590 (Unk_8011C070::func_8011B4B8).
struct Unk_8011C34C : Unk_8011AFC4 {
    /* 0x20 */ char unk20[8];
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 unk30;
    /* 0x34 */ f32 unk34;
    /* 0x38 */ Unk_8011C34C_Item unk38[6];
    /* 0x68 */ f32 unk68;
    /* 0x6C */ s32 unk6C;
    /* 0x70 */ Unk_8011B00C_Sub unk70;
    /* 0x7C */ u32 count;
    /* 0x80 */ Unk_800CAA20** handles;

    Unk_8011C34C() asm("func_8011C34C");
    ~Unk_8011C34C();
};
SIZE_ASSERT(Unk_8011C34C, 0x84);

#endif
