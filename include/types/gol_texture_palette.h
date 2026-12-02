#ifndef GOL_TEXTURE_PALETTE_H
#define GOL_TEXTURE_PALETTE_H

#include "common.h"
#include "types/gol_surface_format.h"
#include "types/gol_surface.h"

struct PossumInfo {
    u8 pad[0x16];
    u16 bitDepth;
};

struct GolTexturePalette : GolPaletteBase {
    /* 0x04 */ ColorRGBA* data;
    /* 0x08 */ u32 count;

    GolTexturePalette();
    virtual ~GolTexturePalette();

    void vfunc1(u8* dst, s32 start, u32 num) asm("func_80026D00");
    void vfunc2(ColorRGBA* src, s32 start, u32 num) asm("func_80026C94");
    void vfunc3(u8* dst, s32 index) asm("func_80026C4C");
    void vfunc4(GolPaletteBase* src) asm("func_80026BEC");
    s32 vfunc5(u8* color) asm("func_80026B7C");
    s32 vfunc6() asm("func_80026B74");
    u32 vfunc7() asm("func_80026B68");
    u32 vfunc8() asm("func_80026B5C");

    void func_80026D68() asm("func_80026D68");
    void func_80026DA0(GolSurfaceFormat* pf) asm("func_80026DA0");
    ColorRGBA* func_80026EEC() asm("func_80026EEC");
    s32 func_80026EF8() asm("func_80026EF8");

    static void func_80026B50(s32 heap) asm("func_80026B50");
};

#endif
