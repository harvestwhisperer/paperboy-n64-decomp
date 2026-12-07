#ifndef UNK_8012D934_H
#define UNK_8012D934_H

#include "common.h"

class Unk_801296E8;
class Unk_8012C960;

// Stand-in by pass 6's worker A (tu_F5C80) for tu_F5430's effect (constructor func_8012D934),
// which worker B owns: a switch on a scene element. tu_F5C80 links the effects of one name
// through `next`; the dispatchers call the target's virtuals when `on` is set, else its vfunc7.
class Unk_8012D934 {
  public:
    /* 0x00 */ s32 on;
    /* 0x04 */ Unk_801296E8* target;
    /* 0x08 */ Unk_8012D934* next;

    Unk_8012D934() asm("func_8012D934");
    void func_8012D630(Unk_8012C960* event) asm("func_8012D630");
    void func_8012D700(Unk_8012C960* event) asm("func_8012D700");
    void func_8012D750(Unk_8012C960* event) asm("func_8012D750");
    void func_8012D7A0(Unk_8012C960* event) asm("func_8012D7A0");
    void func_8012D848(Unk_8012C960* event) asm("func_8012D848");
    void func_8012D8D8() asm("func_8012D8D8");
    void func_8012D928(s32 on, Unk_801296E8* target) asm("func_8012D928");
};
SIZE_ASSERT(Unk_8012D934, 0xC);

#endif
