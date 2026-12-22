#include "common.h"
#include "types/n64_texture.h"
#include "src/main/n64_texture.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

s32 gN64TextureHeapId = -1;

void N64Texture::setTextureFlags(u16 val) {
    flags = val;
}

void N64Texture::setTextureParam(u16 val) {
    param = val;
}

s32 N64Texture::getHeapId() {
    return gN64TextureHeapId;
}

N64Texture::~N64Texture() {
    destroy();
}

void N64Texture::create(GolRenderDevice* ctx, GolSurfaceFormat* pf, s32 w, s32 h) {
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

    Heap_PushId(gN64TextureHeapId);
    pixels = new u8[pitch * h];
    Heap_PopId();

    if (pixels == NULL) {
        __assert("", 0, 0, 0);
    }
}

void N64Texture::destroy() {
    palette.free();
    if (pixels != NULL) {
        delete[] pixels;
        pixels = NULL;
    }
    surfaceFlags = 0;
}

GolPaletteBase* N64Texture::getPalette() {
    return &palette;
}

void N64Texture::setHeapId(s32 val) {
    gN64TextureHeapId = val;
}
