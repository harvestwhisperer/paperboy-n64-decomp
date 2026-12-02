#ifndef UNK_800B9300_H
#define UNK_800B9300_H

#include "common.h"
#include "types/unk_800B8BC8.h"

// tu_C2F00's object (constructor func_80101E00, destructor func_80101DDC): Unk_800B8BC8 with
// three more virtuals; the base of the UI's elements (tu_AFA30's Unk_800B7570). tu_C2F00 owns
// it; this is only what the UI hub uses, with every slot of the vtable.
class Unk_800B9300 : public Unk_800B8BC8 {
  public:
    /* 0xD4 */ u8 unkD4;
    /* 0xD5 */ u8 unkD5;
    /* 0xD6 */ u8 unkD6;
    /* 0xD7 */ u8 unkD7;
    /* 0xD8 */ u8 padD8[0x14C - 0xD8];

    Unk_800B9300() asm("func_80101E00");
    virtual void vfunc20(Unk_800CB950 msg) asm("func_80101938");
    virtual ~Unk_800B9300();
    virtual void vfunc24() asm("func_800FB21C");
    virtual void vfunc25() asm("func_80101BC0");
    virtual void vfunc26(u32 dt) asm("func_800FB360");
    virtual s32 vfunc27() asm("func_8010080C");
    virtual void vfunc28() asm("func_800FAEB0");
    virtual void vfunc29() asm("func_801017AC");
    virtual void vfunc33() asm("func_80101838");
    virtual void vfunc34() asm("func_80101818");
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
    virtual void vfunc59() asm("func_80100E50");
};
SIZE_ASSERT(Unk_800B9300, 0x14C);

#endif
