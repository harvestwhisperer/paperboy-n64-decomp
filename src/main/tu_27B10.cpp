#include "common.h"
#include "types/gol_paletted_texture.h"
#include "src/main/tu_27B10.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_7FE0.h"

s32 D_80070B50 = -1;

void GolPalettedTexture::func_80026F10(s32 val) {
    D_80070B50 = val;
}

GolPaletteBase* GolPalettedTexture::vfunc8() {
    return (GolPaletteBase*)&palette;
}

void GolPalettedTexture::vfunc15() {
    palette.func_80026D68();
    if (unk18 != NULL) {
        delete[] unk18;
        unk18 = NULL;
    }
    unk22 = 0;
}

void GolPalettedTexture::vfunc14(GolRenderDevice* ctx, GolSurfaceFormat* pf, s32 w, s32 h) {
    if (unk22 & 1) {
        vfunc15();
    }

    unk26 = w;
    unk28 = h;
    unk22 |= 1;

    hdr = *pf;

    if (pf->paletteMask != 0) {
        palette.func_80026DA0(pf);
    }

    unk20 = ((u32)(w * pf->bitDepth) + 7) >> 3;

    func_8004B3BC(D_80070B50);
    unk18 = new u8[unk20 * h];
    func_8004B390();

    if (unk18 == NULL) {
        func_800079A8("", 0, 0, 0);
    }
}

GolPalettedTexture::~GolPalettedTexture() {
    vfunc15();
}

s32 GolPalettedTexture::func_800270D8() {
    return D_80070B50;
}

GolTexturePalette* GolPalettedTexture::func_800270E8() {
    return &palette;
}

void GolPalettedTexture::vfunc16(GolRenderDevice* ctx, GolImgFile* scene) {
    GolTexture::vfunc16(ctx, scene);
}
