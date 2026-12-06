#ifndef UNK_800B49A4_H
#define UNK_800B49A4_H

// Owned by tu_97030 (L, phase 7 pass 4). R2 defines what tu_C2F00 and its subclasses use, so
// the merge shows both definitions.

#include "common.h"

class Unk_800B4860;

// A timer of a round object (0x1C bytes; Unk_800B9300::timers).
struct Unk_800CFC7C {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ void* owner;

    Unk_800CFC7C() asm("func_800CFC7C");
    ~Unk_800CFC7C();
    void func_800CFC24(void* src) asm("func_800CFC24");
};
SIZE_ASSERT(Unk_800CFC7C, 0x1C);

// The round's clock (D_801274D0, tu_97030): frame count, pause state and the timers.
class Unk_800B49A4 {
  public:
    /* 0x00 */ u8 pad0[0x34];
    /* 0x34 */ s32 unk34;
    /* 0x38 */ u8 pad38[4];
    /* 0x3C */ u32 frame;

    void func_800CF2D0(Unk_800CFC7C* timer, s32 frames) asm("func_800CF2D0");
    s32 func_800CFB3C() asm("func_800CFB3C");
    void func_800CFA4C(s32 sound, Unk_800B4860* level) asm("func_800CFA4C");
};

#endif
