#ifndef UNK_80129DA0_H
#define UNK_80129DA0_H

// The vtable stays asm (INCLUDE_RODATA in tu_FBD10) while the destructor waits for its name: this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/unk_801296E8.h"

struct GolFileParser;
class Unk_801299F0;

// What Unk_80129DA0 hands its object (GolWorldEntity::vfunc10).
struct Unk_80129DA0_Arg {
    /* 0x00 */ s32 unk0[3];
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10[3];
    /* 0x1C */ s32 unk1C;
};

// A scene element (tu_FBD10) that ramps three values from `start` by `rate` per second and
// hands them, with three constants, to its object (unk4) while running.
class Unk_80129DA0 : public Unk_801296E8 {
  public:
    /* 0x14 */ s32 running;
    /* 0x18 */ s32 unk18[3];  // token 0x2C
    /* 0x24 */ s32 start[3];  // token 0x2D
    /* 0x30 */ Vec3f value;
    /* 0x3C */ Vec3f rate;    // token 0x2E

    Unk_80129DA0() asm("func_80133D84");
    virtual ~Unk_80129DA0();  // func_80133DC0: the compiler's implicit body (only the base destructor)
    virtual void vfunc2() asm("func_80133B78");
    virtual void vfunc5(GolWorldEntity* entity) asm("func_80133B34");
    virtual void vfunc7() asm("func_80133AF4");

    void func_801339E0() asm("func_801339E0");
    void func_80133A54(f32 dt) asm("func_80133A54");
    void func_80133BD0() asm("func_80133BD0");
    void func_80133C20(GolFileParser* parser, Unk_801299F0* player) asm("func_80133C20");
    void func_80133D48() asm("func_80133D48");
};
SIZE_ASSERT(Unk_80129DA0, 0x48);

#endif
