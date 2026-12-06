#ifndef UNK_800B9300_H
#define UNK_800B9300_H

#include "common.h"
#include "types/unk_800B8BC8.h"

class Unk_800BC8F8;

// What Unk_800B9300's unk110 points to (func_80100DB8): three words.
struct Unk_800B9300_Link {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ s32 unk4;
    /* 0x8 */ s32 unk8;
};

// tu_C2F00's class (vtable D_800B9300, constructor func_80101E00, destructor func_80101DDC), the
// base of the player (Unk_80128FD8). Members 0xD4..0x14C; `props` (0xD8) maps a property id to
// its slot in `values` (0x108). This definition holds the virtual slots (from the ROM's vtables)
// and the members and methods the player's code uses; tu_C2F00's owner holds the rest.
class Unk_800B9300 : public Unk_800B8BC8 {
  public:
    /* 0x0D4 */ u8 unkD4;
    /* 0x0D5 */ u8 unkD5;
    /* 0x0D6 */ u8 unkD6;
    /* 0x0D7 */ u8 unkD7;
    /* 0x0D8 */ void* props;
    /* 0x0DC */ s32** unkDC;
    /* 0x0E0 */ s32 unkE0;
    /* 0x0E4 */ u8 padE4[0xFC - 0xE4];
    /* 0x0FC */ u8 unkFC;
    /* 0x0FD */ u8 unkFD;
    /* 0x0FE */ u8 padFE[0x104 - 0xFE];
    /* 0x104 */ u32 unk104;
    /* 0x108 */ s32* values;
    /* 0x10C */ u8 pad10C[0x110 - 0x10C];
    /* 0x110 */ Unk_800B9300_Link* unk110;
    /* 0x114 */ u8 pad114[0x118 - 0x114];
    /* 0x118 */ s32 unk118;
    /* 0x11C */ u8 pad11C[0x13C - 0x11C];
    /* 0x13C */ s32 unk13C;
    /* 0x140 */ u8 pad140[0x14C - 0x140];

    Unk_800B9300() asm("func_80101E00");
    virtual ~Unk_800B9300();
    virtual void vfunc20(Unk_800CB950 msg) asm("func_80101938");
    virtual void vfunc24() asm("func_800FB21C");
    virtual void vfunc25() asm("func_80101BC0");
    virtual void vfunc26(s32 dt) asm("func_800FB360");
    virtual s32 vfunc27() asm("func_8010080C");
    virtual void vfunc28() asm("func_800FAEB0");
    virtual s32 vfunc29() asm("func_801017AC");
    virtual void vfunc33(Vec3f* pos, f32* angle) asm("func_80101838");
    virtual void vfunc34(Vec3f* pos, f32 angle) asm("func_80101818");
    virtual void vfunc35(Vec3f* offset, Vec3f* v, const char* name) asm("func_800FFF64");
    virtual void vfunc36() asm("func_80100348");
    virtual void vfunc37() asm("func_80100410");
    virtual void vfunc38() asm("func_80100D7C");
    virtual void vfunc41(s32 arg, f32 value) asm("func_80100CE4");
    virtual void vfunc42() asm("func_80100C40");
    virtual void vfunc55(s32 msg) asm("func_801009EC");
    virtual void vfunc56(f32 speed) asm("func_80100920");
    virtual void vfunc57() asm("func_80101C78");
    virtual void vfunc58(s32 kind, u8 value) asm("func_800FFCF4");
    virtual void vfunc59(u8 event) asm("func_80100E50");

    void func_800FB8D0(s32 msg) asm("func_800FB8D0");
    void func_800FEFFC(s32 a1) asm("func_800FEFFC");
    Unk_800B9300* func_800FF434(s32 a1) asm("func_800FF434");
    void func_80100AF8(Unk_800B9300* other) asm("func_80100AF8");
    Unk_800B9300_Link* func_80100DB8() asm("func_80100DB8");
    void func_80100EB8() asm("func_80100EB8");
    Unk_800BC8F8* func_80100F78(s8 id) asm("func_80100F78");
    s8 func_80100FF0(s32 id) asm("func_80100FF0");
    void func_80101030(s32 id, s32 value) asm("func_80101030");
    s32 func_80101078(s32 id) asm("func_80101078");
    void func_801016B0(s32 a1) asm("func_801016B0");
    s32 func_8010185C(s32 id, u8 a2) asm("func_8010185C");
};

#endif
