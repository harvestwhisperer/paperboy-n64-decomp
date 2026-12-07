#ifndef UNK_8010D22C_H
#define UNK_8010D22C_H

#include "common.h"

class Unk_800BB200;
class Unk_800B9300;

// tu_D5370's behaviour factory, one instance (D_80129020 while it lives): makes the behaviour
// of a kind (0x28..0x44) for an object and deletes it.
class Unk_8010D22C {
  public:
    Unk_800BB200* func_8010CF90(s32 kind, Unk_800B9300* obj) asm("func_8010CF90");
    void func_8010D1F4() asm("func_8010D1F4");
    ~Unk_8010D22C();
    Unk_8010D22C() asm("__12Unk_8010D22C");
    void func_8010D23C(Unk_800BB200* behaviour) asm("func_8010D23C");
    void func_8010D274() asm("func_8010D274");
};

#endif
