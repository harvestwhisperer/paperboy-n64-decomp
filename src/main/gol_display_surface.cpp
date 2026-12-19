#include "common.h"
#include "types/gol_surface.h"

GolDrawState* GolDisplaySurface::getDrawState() {
    return this->drawState;
}

s32 GolDisplaySurface::func_80016C64() {
    return this->unk34 & 1;
}

s32 GolDisplaySurface::func_80016C58() {
    return this->unk34 & 2;
}

GolDisplaySurface::GolDisplaySurface() {
    this->drawState = NULL;
    this->unk34 = 0;
}

GolDisplaySurface::~GolDisplaySurface() {
    this->release();
}

void GolDisplaySurface::allocate(GolDrawState* owner, s32 w, s32 h, u32 bpp) {
    this->drawState = owner;
    this->width = w;
    this->height = h;
    this->hdr.bitDepth = bpp;
}

void GolDisplaySurface::release() {
    this->drawState = NULL;
    this->unk34 = 0;
}
