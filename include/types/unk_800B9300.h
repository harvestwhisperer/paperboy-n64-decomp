#ifndef UNK_800B9300_H
#define UNK_800B9300_H

#include "common.h"
#include "types/unk_800B8BC8.h"

// tu_C2F00's round object (constructor func_80101E00, destructor func_80101DDC, 0x14C bytes):
// the base of the player (tu_CA860) and of tu_984C0's vehicles. Owned by tu_C2F00's worker;
// defined here (worker P, pass 4) only as far as the vehicles need: its overrides and slots
// 57..59.
class Unk_800B9300 : public Unk_800B8BC8 {
  public:
    /* 0x0D8 */ u8 padD8[0x14C - 0xD8];

    Unk_800B9300() asm("func_80101E00");
    void vfunc20(Unk_800CB950 msg) asm("func_80101938");
    virtual ~Unk_800B9300();
    void vfunc24() asm("func_800FB21C");
    void vfunc25() asm("func_80101BC0");
    void vfunc26() asm("func_800FB360");
    s32 vfunc27() asm("func_8010080C");
    void vfunc28() asm("func_800FAEB0");
    void vfunc29() asm("func_801017AC");
    void vfunc33() asm("func_80101838");
    void vfunc34() asm("func_80101818");
    void vfunc35() asm("func_800FFF64");
    void vfunc36() asm("func_80100348");
    void vfunc37() asm("func_80100410");
    void vfunc38() asm("func_80100D7C");
    void vfunc41() asm("func_80100CE4");
    void vfunc42() asm("func_80100C40");
    void vfunc55() asm("func_801009EC");
    void vfunc56() asm("func_80100920");
    virtual void vfunc57() asm("func_80101C78");
    virtual void vfunc58() asm("func_800FFCF4");
    virtual void vfunc59() asm("func_80100E50");

    Unk_800B9300* func_800FF28C(s32 kind, Vec3f pos) asm("func_800FF28C");
};
SIZE_ASSERT(Unk_800B9300, 0x14C);

#endif
