#ifndef UNK_800B9300_H
#define UNK_800B9300_H

#include "common.h"
#include "types/unk_800B8BC8.h"

class Unk_800BC8F8;

// tu_C2F00's 0x14C-byte class (worker R2 owns it), defined here only as far as the effect
// classes of tu_CFE20 .. tu_D04A0 (its subclasses) need it: its overrides and three new
// virtuals (their vtables copy every slot), constructor, destructor and the fields they use.
class Unk_800B9300 : public Unk_800B8BC8 {
  public:
    /* 0x0D4 */ s8 unkD4; // copied from the leader (tu_D0A00)
    /* 0x0D5 */ s8 unkD5;
    /* 0x0D6 */ s8 unkD6;
    /* 0x0D7 */ s8 unkD7;
    /* 0x0D8 */ u8 padD8[0xE8 - 0xD8];
    /* 0x0E8 */ void* list; // the object list it collides with (tu_CFE20)
    /* 0x0EC */ u8 padEC[0x10C - 0xEC];
    /* 0x10C */ s8 unk10C;
    /* 0x10D */ s8 pathIndex; // tu_D71A0
    /* 0x10E */ u8 pad10E[0x11C - 0x10E];
    /* 0x11C */ Unk_800B9300* target;
    /* 0x120 */ u8 pad120[0x130 - 0x120];
    /* 0x130 */ Vec3f vel;
    /* 0x13C */ f32 speed;
    /* 0x140 */ u8 pad140[0x144 - 0x140];
    /* 0x144 */ f32 unk144;
    /* 0x148 */ u8 pad148[0x14C - 0x148];

    Unk_800B9300() asm("func_80101E00");
    virtual void vfunc20(Unk_800CB950 msg) asm("func_80101938");
    virtual ~Unk_800B9300();
    virtual void vfunc24() asm("func_800FB21C");
    virtual void vfunc25() asm("func_80101BC0");
    virtual void vfunc26(u32 dt) asm("func_800FB360");
    virtual void vfunc27() asm("func_8010080C");
    virtual void vfunc28() asm("func_800FAEB0");
    virtual void vfunc29() asm("func_801017AC");
    virtual void vfunc33(Vec3f* vel, f32* speed) asm("func_80101838");
    virtual void vfunc34(Vec3f* vel, f32 speed) asm("func_80101818");
    virtual void vfunc35() asm("func_800FFF64");
    virtual void vfunc36() asm("func_80100348");
    virtual void vfunc37() asm("func_80100410");
    virtual void vfunc38() asm("func_80100D7C");
    virtual void vfunc41() asm("func_80100CE4");
    virtual void vfunc42() asm("func_80100C40");
    virtual void vfunc55() asm("func_801009EC");
    virtual void vfunc56() asm("func_80100920");
    virtual void vfunc57() asm("func_80101C78");
    virtual void vfunc58() asm("func_800FFCF4");
    virtual void vfunc59(u8 event) asm("func_80100E50");

    void func_800FB8D0(s32 key) asm("func_800FB8D0");
    void func_800FEFFC(s32 arg) asm("func_800FEFFC");
    Unk_800BC8F8* func_80100F78(s32 index) asm("func_80100F78"); // its effect `index`, by name
    s32 func_80100FF0(s32 key) asm("func_80100FF0");
    s32 func_80101078(s32 key) asm("func_80101078");
    Unk_800B9300* func_80100AEC() asm("func_80100AEC");     // target
    void func_80100BB4(Vec3f* out) asm("func_80100BB4");    // the target's position
};
SIZE_ASSERT(Unk_800B9300, 0x14C);

#endif
