#ifndef UNK_800BB930_H
#define UNK_800BB930_H

#include "common.h"
#include "types/vector.h"
#include "types/unk_800BB200.h"
#include "types/unk_800EFF10.h"

// tu_D7A70's behaviour (kind 0x30): circles its object about a centre (`center`: the object's
// first sphere, else its home position) at `speed` (key 0x32), `radius` out, turning at `rate`
// (key 0x33 in sixteenths of pi, else 2 pi), `height` (key 0x28) above the ground its probe
// finds.
class Unk_800BB930 : public Unk_800BB200 {
  public:
    /* 0x0C */ u8 padC[0x10 - 0xC];
    /* 0x10 */ f32 radius;
    /* 0x14 */ u8 pad14[0x1C - 0x14];
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ f32 rate;
    /* 0x24 */ f32 speed;
    /* 0x28 */ u8 pad28[0x2C - 0x28];
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ u8 pad30[0x70 - 0x30];
    /* 0x70 */ Vec3f up;
    /* 0x7C */ Vec3f side;
    /* 0x88 */ Vec3f center;
    /* 0x94 */ Unk_800EFEBC probe;
    /* 0x100 */ f32 height;

    virtual void vfunc3() asm("func_8010F690");
    virtual void vfunc4(s32 dt) asm("func_8010F880");
    ~Unk_800BB930();
    Unk_800BB930() asm("__12Unk_800BB930");
};
SIZE_ASSERT(Unk_800BB930, 0x104);

#endif
