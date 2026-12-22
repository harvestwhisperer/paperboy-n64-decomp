#include "common.h"
#include "types/gol_paletted_texture.h"
#include "src/main/gol_paletted_texture.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

s32 gPalettedTextureHeapId = -1;

void GolPalettedTexture::loadImage(GolRenderDevice* ctx, GolImgFile* scene) {
    GolTexture::loadImage(ctx, scene);
}

GolTexturePalette* GolPalettedTexture::getTexturePalette() {
    return &palette;
}

s32 GolPalettedTexture::getHeapId() {
    return gPalettedTextureHeapId;
}

GolPalettedTexture::~GolPalettedTexture() {
    destroy();
}

void GolPalettedTexture::create(GolRenderDevice* ctx, GolSurfaceFormat* pf, s32 w, s32 h) {
    if (surfaceFlags & SURFACE_ALLOCATED) {
        destroy();
    }

    width = w;
    height = h;
    surfaceFlags |= SURFACE_ALLOCATED;

    hdr = *pf;

    if (pf->paletteMask != 0) {
        palette.allocate(pf);
    }

    pitch = ((u32)(w * pf->bitDepth) + 7) >> 3;

    Heap_PushId(gPalettedTextureHeapId);
    pixels = new u8[pitch * h];
    Heap_PopId();

    if (pixels == NULL) {
        __assert("", 0, 0, 0);
    }
}

void GolPalettedTexture::destroy() {
    palette.free();
    if (pixels != NULL) {
        delete[] pixels;
        pixels = NULL;
    }
    surfaceFlags = 0;
}

GolPaletteBase* GolPalettedTexture::getPalette() {
    return (GolPaletteBase*)&palette;
}

void GolPalettedTexture::setHeapId(s32 val) {
    gPalettedTextureHeapId = val;
}
