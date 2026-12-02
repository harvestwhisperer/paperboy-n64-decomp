#ifndef UNK_80002CF8_H
#define UNK_80002CF8_H

#include "common.h"
#include "types/gol_surface.h"

struct Unk_80002CF8 : GolPaletteBase {
    /* 0x04 */ u16* data;
    /* 0x08 */ u32 count;

    void vfunc1(u8* dst, s32 start, u32 num) asm("func_800307F0");
    void vfunc2(ColorRGBA* colors, s32 start, u32 num) asm("func_80030AD4");
    void vfunc3(u8* dst, s32 index) asm("func_80030A2C");
    void vfunc4(GolPaletteBase* src) asm("func_80030960");
    virtual s32 vfunc5(u8* color) asm("func_800308E4");
    virtual s32 vfunc6() asm("func_800308D0");
    virtual u32 vfunc7() asm("func_800308C4");
    virtual u32 vfunc8() asm("func_800308B8");

    Unk_80002CF8();
    virtual ~Unk_80002CF8();

    void func_80030B50() asm("func_80030B50");
    void func_80030B88(GolSurfaceFormat* pf) asm("func_80030B88");
    u16* func_80030CC0() asm("func_80030CC0");
    s32 func_80030CCC() asm("func_80030CCC");

    static void func_800308D8(s32 val) asm("func_800308D8");
    static s32 func_80030CB0() asm("func_80030CB0");
};

#endif // UNK_80002CF8_H
