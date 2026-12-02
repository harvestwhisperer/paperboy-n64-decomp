#include "common.h"
#include "types/gol_surface.h"

void GolDisplaySurface::vfunc15() {
    this->unk30 = NULL;
    this->unk34 = 0;
}

void GolDisplaySurface::vfunc14(GolDrawState* owner, s32 w, s32 h, u32 bpp) {
    this->unk30 = owner;
    this->unk26 = w;
    this->unk28 = h;
    this->hdr.bitDepth = bpp;
}

GolDisplaySurface::~GolDisplaySurface() {
    this->vfunc15();
}

GolDisplaySurface::GolDisplaySurface() {
    this->unk30 = NULL;
    this->unk34 = 0;
}

s32 GolDisplaySurface::func_80016C58() {
    return this->unk34 & 2;
}

s32 GolDisplaySurface::func_80016C64() {
    return this->unk34 & 1;
}

GolDrawState* GolDisplaySurface::func_80016C70() {
    return this->unk30;
}
