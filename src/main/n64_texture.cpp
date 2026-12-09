#include "common.h"
#include "types/n64_texture.h"
#include "src/main/n64_texture.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

s32 gN64TextureHeapId = -1;

void N64Texture::setHeapId(s32 val) {
    gN64TextureHeapId = val;
}

GolPaletteBase* N64Texture::getPalette() {
    return &palette;
}

void N64Texture::destroy() {
    palette.free();
    if (unk18 != NULL) {
        delete[] unk18;
        unk18 = NULL;
    }
    unk22 = 0;
}

void N64Texture::create(GolRenderDevice* ctx, GolSurfaceFormat* pf, s32 w, s32 h) {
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

    Heap_PushId(gN64TextureHeapId);
    unk18 = new u8[unk20 * h];
    Heap_PopId();

    if (unk18 == NULL) {
        __assert("", 0, 0, 0);
    }
}

N64Texture::~N64Texture() {
    destroy();
}

s32 N64Texture::getHeapId() {
    return gN64TextureHeapId;
}

void N64Texture::func_8003A518(u16 val) {
    param = val;
}

void N64Texture::setTextureFlags(u16 val) {
    flags = val;
}
