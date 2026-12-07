#include "common.h"
#include "types/gol_paletted_texture.h"
#include "src/main/gol_paletted_texture.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

s32 gPalettedTextureHeapId = -1;

void GolPalettedTexture::setHeapId(s32 val) {
    gPalettedTextureHeapId = val;
}

GolPaletteBase* GolPalettedTexture::getPalette() {
    return (GolPaletteBase*)&palette;
}

void GolPalettedTexture::destroy() {
    palette.free();
    if (unk18 != NULL) {
        delete[] unk18;
        unk18 = NULL;
    }
    unk22 = 0;
}

void GolPalettedTexture::create(GolRenderDevice* ctx, GolSurfaceFormat* pf, s32 w, s32 h) {
    if (unk22 & 1) {
        destroy();
    }

    unk26 = w;
    unk28 = h;
    unk22 |= 1;

    hdr = *pf;

    if (pf->paletteMask != 0) {
        palette.allocate(pf);
    }

    unk20 = ((u32)(w * pf->bitDepth) + 7) >> 3;

    Heap_PushId(gPalettedTextureHeapId);
    unk18 = new u8[unk20 * h];
    Heap_PopId();

    if (unk18 == NULL) {
        __assert("", 0, 0, 0);
    }
}

GolPalettedTexture::~GolPalettedTexture() {
    destroy();
}

s32 GolPalettedTexture::getHeapId() {
    return gPalettedTextureHeapId;
}

GolTexturePalette* GolPalettedTexture::getTexturePalette() {
    return &palette;
}

void GolPalettedTexture::loadImage(GolRenderDevice* ctx, GolImgFile* scene) {
    GolTexture::loadImage(ctx, scene);
}
