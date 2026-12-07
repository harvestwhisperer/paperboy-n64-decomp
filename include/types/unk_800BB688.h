#ifndef UNK_800BB688_H
#define UNK_800BB688_H

#include "common.h"
#include "types/unk_800BB200.h"
#include "types/unk_800EFF10.h"

struct GolWorldEntity;

// tu_D6330's behaviour (kind 0x36): moves its object straight away from `from` at `speed`,
// facing away from it; a ground probe follows the object.
class Unk_800BB688 : public Unk_800BB200 {
  public:
    /* 0x0C */ GolWorldEntity* from;
    /* 0x10 */ f32 speed;
    /* 0x14 */ Unk_800EFEBC probe;

    virtual void vfunc4(s32 dt) asm("func_8010DF50");
    ~Unk_800BB688();
    Unk_800BB688() asm("__12Unk_800BB688");
    virtual void vfunc3() asm("func_8010E17C");
    virtual void vfunc2(Unk_800BB200_Arg from) asm("func_8010E198");
    void func_8010E1A0(f32 speed) asm("func_8010E1A0");
};
SIZE_ASSERT(Unk_800BB688, 0x80);

#endif
