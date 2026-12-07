#ifndef UNK_800F1F80_H
#define UNK_800F1F80_H

#include "common.h"

struct Unk_800C79C0;

class Unk_800F1B78;

// tu_BA020: a growing list of tu_B8300's 0x90-byte objects (Unk_800F1B78), each knowing its
// slot. One instance, D_801286D0, made by the game session (Unk_800B1938::unk40); the objects
// come from the heap D_801286D4 (seg3's free heap first).
class Unk_800F1F80 {
  public:
    /* 0x0 */ u32 count;
    /* 0x4 */ u32 capacity;
    /* 0x8 */ Unk_800F1B78** items;

    Unk_800F1F80() asm("__12Unk_800F1F80");
    ~Unk_800F1F80();

    Unk_800F1B78* func_800F1C40(Unk_800C79C0* desc) asm("func_800F1C40");
    u8 func_800F1D78(Unk_800F1B78* obj) asm("func_800F1D78");
    void func_800F1E1C(Unk_800F1B78* obj) asm("func_800F1E1C");
    void func_800F1EA0() asm("func_800F1EA0");
    void func_800F1F4C() asm("func_800F1F4C");
};
SIZE_ASSERT(Unk_800F1F80, 0xC);

#endif
