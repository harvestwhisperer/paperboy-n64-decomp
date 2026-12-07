#ifndef UNK_80129BC8_H
#define UNK_80129BC8_H

// The vtable stays asm (INCLUDE_RODATA in tu_FA220) while the destructor waits for its name:
// this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/unk_801296E8.h"

struct GolFileParser;
class Unk_801299F0;
class Unk_80129ED0;
struct Unk_80134D5C;

// A particle-effect scene element (tu_FA220): starting it starts the named effect of one of the
// scene's `.emb` sets (tu_FD0A0) at a position and orientation: given in the file (flags 1, 2),
// taken from the attached object, or following a joint of the jointed model (flag 8).
class Unk_80129BC8 : public Unk_801296E8 {
  public:
    /* 0x14 */ Unk_80129ED0* emb;   // token 0x3D
    /* 0x18 */ Unk_80134D5C* slot;  // the running effect
    /* 0x1C */ char name[8];        // the effect's name (token 0x3D)
    /* 0x24 */ Vec3f pos;           // token 0x39
    /* 0x30 */ Vec3f forward;       // token 0x3E
    /* 0x3C */ Vec3f up;            // token 0x3E
    /* 0x48 */ u32 flags;           // 1: pos given; 2: axes given; 4: token 0x3A; 8: on a joint
    /* 0x4C */ s32 joint;           // token 0x3B

    Unk_80129BC8() asm("func_801324D0");
    virtual ~Unk_80129BC8();  // func_8013250C: the compiler's implicit body (only the base destructor)
    virtual void vfunc2() asm("func_801323E0");
    virtual void vfunc3(Vec3f* pos, Vec3f* a, Vec3f* b) asm("func_80132294");
    virtual void vfunc4(GolWorldEntity* entity) asm("func_80132250");
    virtual void vfunc6(GolModelEntity* jointed) asm("func_8013220C");
    virtual void vfunc7() asm("func_80132190");

    void func_80131EF0(GolFileParser* parser, Unk_801299F0* scene) asm("func_80131EF0");
    void func_801320E4(s32 dt) asm("func_801320E4");
    void func_801321CC() asm("func_801321CC");
    void func_8013244C() asm("func_8013244C");
    void func_80132498() asm("func_80132498");
};
SIZE_ASSERT(Unk_80129BC8, 0x50);

#endif
