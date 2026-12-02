#ifndef UNK_8011B00C_H
#define UNK_8011B00C_H

#include "common.h"
#include "types/unk_8011AFC4.h"

// Three words several Master.EDB record types hold, cleared last to first.
struct Unk_8011B00C_Sub {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;

    void clear() {
        unk8 = 0;
        unk4 = 0;
        unk0 = 0;
    }
};

// The Master.EDB records (tu_E33D0..tu_E4710) derive from Unk_8011AFC4: unk4 is set when an
// effect is made from the record, unk8/unkC/unk10 hold what its type loads (Unk_8011C070),
// the 8-character name is at 0x14 (Unk_8011AFC4::unk14) and the type word at 0x1C.

// tu_E33D0: a record of type 0x40000 (effect Unk_800BC740).
struct Unk_8011B00C : Unk_8011AFC4 {
    /* 0x20 */ char unk20[8];
    /* 0x28 */ Unk_8011B00C_Sub unk28;
    /* 0x34 */ Unk_8011B00C_Sub unk34;
    /* 0x40 */ s32 unk40;

    Unk_8011B00C() asm("func_8011B00C");
    ~Unk_8011B00C();
};
SIZE_ASSERT(Unk_8011B00C, 0x44);

#endif
