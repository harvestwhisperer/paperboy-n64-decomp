#ifndef UNK_800BB8A0_H
#define UNK_800BB8A0_H

#include "common.h"
#include "types/vector.h"
#include "types/unk_800BB200.h"

class Unk_80113180;

// tu_D71A0's behaviour (kind 0x2E): moves its object along a path (`path`, the object's
// paths[pathIndex]) at `speed` (key 0x32), `dist` along it, forward or back; at an end a closed
// path wraps and an open one turns round (key 0x3D on each); the object faces 5 units ahead
// and gets the keys 0x3F + flag of the points it passes.
class Unk_800BB8A0 : public Unk_800BB200 {
  public:
    /* 0x0C */ Unk_80113180* path;
    /* 0x10 */ f32 speed;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 forward;
    /* 0x1C */ s32 unk1C; // key 0x3C (0 or not), else obj->unk70->unk8C
    /* 0x20 */ f32 dist;
    /* 0x24 */ Vec3f lastPos;
    /* 0x30 */ u32 lastSeg;
    /* 0x34 */ u32 seg;

    virtual void vfunc3() asm("func_8010F5B8"); // first: the key function
    virtual void vfunc4(s32 dt) asm("func_8010EDC0");
    void func_8010F49C(u32 index) asm("func_8010F49C");
    virtual void vfunc5() asm("func_8010F4FC");
    ~Unk_800BB8A0();
    Unk_800BB8A0() asm("__12Unk_800BB8A0");
    virtual void vfunc6() asm("func_8010F5A0");
    void func_8010F680(Unk_80113180* path) asm("func_8010F680");
};
SIZE_ASSERT(Unk_800BB8A0, 0x38);

#endif
