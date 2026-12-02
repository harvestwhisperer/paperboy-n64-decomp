#ifndef UNK_801158A8_H
#define UNK_801158A8_H

#include "common.h"

class Unk_800B8BC8;

// tu_DBE20's 0x334-byte object every game state makes (constructor func_801158A8). Not
// assigned this pass; only its size is here.
class Unk_801158A8 {
  public:
    /* 0x000 */ u8 pad0[0x8];
    /* 0x008 */ f32 unk8;  // the text's scale
    /* 0x00C */ s32 unkC;
    /* 0x010 */ s32 unk10;
    /* 0x014 */ s32 unk14; // the text's colour
    /* 0x018 */ u8 pad18[0x334 - 0x18];

    Unk_801158A8() asm("func_801158A8");
    void func_801142A0(const char* text, Unk_800B8BC8* obj, f32 x, f32 y, f32 z) asm("func_801142A0");
    void func_80114BB0(const char* text, Unk_800B8BC8* obj, f32 x, f32 y, f32 lineStep, s32 count) asm("func_80114BB0");
    f32 func_801152C4(const char* text) asm("func_801152C4");
    void func_8011549C(const char* text, Unk_800B8BC8* obj, f32 x, f32 y, f32 a, f32 b) asm("func_8011549C");
    void func_801156B4(const char* text, Unk_800B8BC8* obj, f32 x, f32 y, f32 z) asm("func_801156B4");
};
SIZE_ASSERT(Unk_801158A8, 0x334);

#endif
