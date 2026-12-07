#ifndef UNK_80129C98_H
#define UNK_80129C98_H

// The vtable stays asm (INCLUDE_RODATA in tu_FAC90) while the constructor and destructor wait
// for their names: this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/unk_80129C10.h"

class Unk_80004090;

// A positioned sound scene element (tu_FAC90): the sound element's effect played as a sound
// source (Unk_80004090) at a fixed position, at the attached object or at a joint of the
// attached jointed model, following it while it plays.
class Unk_80129C98 : public Unk_80129C10 {
  public:
    /* 0x30 */ Unk_80004090* sound;
    /* 0x34 */ f32 minDist;  // token 0x37
    /* 0x38 */ f32 maxDist;  // token 0x38
    /* 0x3C */ Vec3f pos;    // token 0x39
    /* 0x48 */ s32 flags;    // 1: at `pos` (0x39), 2: at the object (0x3A), 4: at joint `joint` (0x3B), 8: playing
    /* 0x4C */ s32 joint;

    Unk_80129C98() asm("func_80133120");
    virtual ~Unk_80129C98();  // func_8013315C: the compiler's implicit body (only the base destructor)
    virtual void vfunc2() asm("func_80132F58");
    virtual void vfunc3(Vec3f* pos, Vec3f* a, Vec3f* b) asm("func_80132AF0");
    virtual void vfunc4(GolWorldEntity* entity) asm("func_80132E0C");
    virtual void vfunc6(GolModelEntity* jointed) asm("func_80132DC0");
    virtual void vfunc7() asm("func_80132D68");

    void func_80132960(GolFileParser* parser, Unk_801299F0* player) asm("func_80132960");
    void func_80132C30() asm("func_80132C30");
    void func_80132E50(Vec3f* pos) asm("func_80132E50");
    void func_80133068() asm("func_80133068");
    void func_801330C4() asm("func_801330C4");
};
SIZE_ASSERT(Unk_80129C98, 0x50);

#endif
