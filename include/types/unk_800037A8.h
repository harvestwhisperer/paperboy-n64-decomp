#ifndef UNK_800037A8_H
#define UNK_800037A8_H

#include "common.h"
#include "types/gol_texture.h"
#include "types/unk_80002CF8.h"

struct Unk_800037A8 : public GolTexture {
    /* 0x40 */ Unk_80002CF8 palette;

    ~Unk_800037A8();

    GolPaletteBase* vfunc8() asm("func_8003A34C");
    void vfunc14(GolRenderDevice* ctx, GolSurfaceFormat* pf, s32 w, s32 h) asm("func_8003A398");
    void vfunc15() asm("func_8003A354");

    static void func_8003A340(s32 val) asm("func_8003A340");
    static s32 func_8003A508() asm("func_8003A508");
    void func_8003A518(u16 val) asm("func_8003A518");
    void func_8003A520(u16 val) asm("func_8003A520");
};

#endif // UNK_800037A8_H
