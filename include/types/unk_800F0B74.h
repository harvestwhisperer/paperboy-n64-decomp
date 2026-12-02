#ifndef UNK_800F0B74_H
#define UNK_800F0B74_H

#include "common.h"

class Unk_800B8BC8;

// tu_B8300's 0x20-byte iterator over an object list (worker R1 owns it), defined here only as
// far as tu_CFE20 uses it: `func_800F0A64` starts on a list, `func_800F0994` returns the next
// object or NULL.
class Unk_800F0B74 {
  public:
    /* 0x00 */ u8 pad0[0x20];

    Unk_800F0B74() asm("func_800F0B74");
    ~Unk_800F0B74();

    Unk_800B8BC8* func_800F0994() asm("func_800F0994");
    void func_800F0A64(void* list) asm("func_800F0A64");
};
SIZE_ASSERT(Unk_800F0B74, 0x20);

#endif
