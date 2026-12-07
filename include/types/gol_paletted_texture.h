#ifndef GOL_PALETTED_TEXTURE_H
#define GOL_PALETTED_TEXTURE_H

#include "common.h"
#include "types/gol_texture.h"
#include "types/gol_texture_palette.h"

class GolPalettedTexture : public GolTexture {
  public:
    /* 0x40 */ GolTexturePalette palette;

    virtual ~GolPalettedTexture();
    GolPaletteBase* getPalette();
    void create(GolRenderDevice* ctx, GolSurfaceFormat* pf, s32 w, s32 h);
    void destroy();
    void loadImage(GolRenderDevice* ctx, GolImgFile* scene);

    GolTexturePalette* getTexturePalette();

    static void setHeapId(s32 val);
    static s32 getHeapId();
};

#endif // GOL_PALETTED_TEXTURE_H
