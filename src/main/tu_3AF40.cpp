#include "common.h"
#include "types/unk_800037A8.h"
#include "src/main/tu_3AF40.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_7FE0.h"

s32 D_800740A0 = -1;

void Unk_800037A8::func_8003A340(s32 val) {
    D_800740A0 = val;
}

GolPaletteBase* Unk_800037A8::vfunc8() {
    return &palette;
}

void Unk_800037A8::vfunc15() {
    palette.func_80030B50();
    if (unk18 != NULL) {
        delete[] unk18;
        unk18 = NULL;
    }
    unk22 = 0;
}

void Unk_800037A8::vfunc14(GolRenderDevice* ctx, GolSurfaceFormat* pf, s32 w, s32 h) {
    if (unk22 & 1) {
        vfunc15();
    }

    unk26 = w;
    unk28 = h;
    unk22 |= 1;

    hdr = *pf;

    if (pf->paletteMask != 0) {
        palette.func_80030B88(pf);
    }

    unk20 = ((u32)(w * pf->bitDepth) + 7) >> 3;

    func_8004B3BC(D_800740A0);
    unk18 = new u8[unk20 * h];
    func_8004B390();

    if (unk18 == NULL) {
        __assert("", 0, 0, 0);
    }
}

Unk_800037A8::~Unk_800037A8() {
    vfunc15();
}

s32 Unk_800037A8::func_8003A508() {
    return D_800740A0;
}

void Unk_800037A8::func_8003A518(u16 val) {
    unk34 = val;
}

void Unk_800037A8::func_8003A520(u16 val) {
    flags = val;
}
