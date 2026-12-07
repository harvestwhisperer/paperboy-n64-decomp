#ifndef N64_TEXTURE_H
#define N64_TEXTURE_H

#include "common.h"
#include "types/gol_texture.h"
#include "types/n64_palette.h"

struct N64Texture : public GolTexture {
    /* 0x40 */ N64Palette palette;

    ~N64Texture();

    GolPaletteBase* getPalette();
    void create(GolRenderDevice* ctx, GolSurfaceFormat* pf, s32 w, s32 h);
    void destroy();

    static void setHeapId(s32 val);
    static s32 getHeapId();
    void func_8003A518(u16 val) asm("func_8003A518");
    void setTextureFlags(u16 val);
};

#endif // N64_TEXTURE_H
