#ifndef GOL_PALETTED_TEXTURE_H
#define GOL_PALETTED_TEXTURE_H

#include "common.h"
#include "types/gol_texture.h"
#include "types/gol_texture_palette.h"

class GolPalettedTexture : public GolTexture {
  public:
    /* 0x40 */ GolTexturePalette palette;

    virtual ~GolPalettedTexture();
    GolPaletteBase* vfunc8() asm("func_80026F1C");
    void vfunc14(GolRenderDevice* ctx, GolSurfaceFormat* pf, s32 w, s32 h) asm("func_80026F68");
    void vfunc15() asm("func_80026F24");
    void vfunc16(GolRenderDevice* ctx, BunyipScene* scene) asm("func_800270F0");

    GolTexturePalette* func_800270E8() asm("func_800270E8");

    static void func_80026F10(s32 val) asm("func_80026F10");
    static s32 func_800270D8() asm("func_800270D8");
};

#endif // GOL_PALETTED_TEXTURE_H
