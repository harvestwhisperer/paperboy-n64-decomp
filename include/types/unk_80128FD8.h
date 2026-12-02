#ifndef UNK_80128FD8_H
#define UNK_80128FD8_H

#include "common.h"
#include "types/unk_800B9300.h"

// The player (paperboy-n64 `ObjDB8`): the object at D_80128FD8 (tu_CA860; vtable D_800BA688,
// constructor func_8010347C, destructor func_80107404; 0x554 bytes, built by func_800F3B5C).
class Unk_80128FD8 : public Unk_800B9300 {
  public:
    /* 0x14C */ u8 pad14C[0x1D8 - 0x14C];
    /* 0x1D8 */ u32 unk1D8;
    /* 0x1DC */ u8 pad1DC[0x554 - 0x1DC];

    Unk_80128FD8() asm("func_8010347C");
    virtual ~Unk_80128FD8();
    virtual void vfunc44(s32) asm("func_80105C24");
    virtual void vfunc54(Unk_800B8BC8* other) asm("func_8010564C");
};

#endif
