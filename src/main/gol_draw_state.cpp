#include "common.h"
#include "types/render/draw_state.h"

GolDisplaySurface* GolDrawState::getSurface() {
    return this->surface;
}

s32 GolDrawState::getWidth() {
    return this->width;
}

s32 GolDrawState::getHeight() {
    return this->height;
}

s32 GolDrawState::getDepth() {
    return this->depth;
}

s32 GolDrawState::isOpen() {
    return this->flags & DRAWSTATE_OPEN;
}

s32 GolDrawState::isSuspended() {
    return this->flags & DRAWSTATE_SUSPENDED;
}

s32 GolDrawState::isInterlaced() {
    return this->flags & DRAWSTATE_INTERLACED;
}

s32 GolDrawState::isAntiAliased() {
    return this->flags & DRAWSTATE_ANTI_ALIAS;
}

s32 GolDrawState::isPal() {
    return this->flags & DRAWSTATE_PAL;
}

s32 GolDrawState::isGammaOn() {
    return this->flags & DRAWSTATE_GAMMA;
}

s32 GolDrawState::isGammaDither() {
    return this->flags & DRAWSTATE_GAMMA_DITHER;
}

s32 GolDrawState::isDitherFilter() {
    return this->flags & DRAWSTATE_GAMMA_DITHER;
}

s32 GolDrawState::isDivotOn() {
    return this->flags & DRAWSTATE_DIVOT;
}

s32 GolDrawState::func_80016B00() {
    return this->flags & DRAWSTATE_200;
}

s32 GolDrawState::func_80016AF4() {
    return this->flags & DRAWSTATE_2000;
}

s32 GolDrawState::func_80016AE8() {
    return this->flags & DRAWSTATE_400;
}

s32 GolDrawState::func_80016AD8() {
    return this->flags & DRAWSTATE_10000;
}

s32 GolDrawState::func_80016AC8() {
    return this->flags & DRAWSTATE_40000;
}

s32 GolDrawState::func_80016AB8() {
    return this->flags & DRAWSTATE_80000;
}

GolDrawState::GolDrawState() {
    this->width = 0;
    this->height = 0;
    this->depth = 0;
    this->flags = 0;
    this->surface = NULL;
}

GolDrawState::~GolDrawState() {
}

s32 GolDrawState::resetMode(s32 a, s32 b, s32 c, s32 d) {
    if (this->flags & DRAWSTATE_OPEN) {
        this->close();
    }
    this->flags |= DRAWSTATE_SUSPENDED;
    s32 ret = GolDrawState::setMode(a, b, c, d);
    if (ret) {
        return ret;
    }
    return 0;
}

void GolDrawState::suspend() {
    GolDisplaySurface* obj = this->surface;
    this->flags |= DRAWSTATE_SUSPENDED;
    if (obj != NULL && (obj->surfaceFlags & SURFACE_ALLOCATED)) {
        obj->release();
    }
}

s32 GolDrawState::setMode(s32 a, s32 b, s32 c, s32 d) {
    if (a == 0) {
        a = 320;
    }
    if (b == 0) {
        b = 240;
    }
    if (c == 0) {
        c = 16;
    }
    this->width = a;
    this->height = b;
    this->depth = c;
    this->flags = d;
    s32 ret = this->applyVideoMode();
    if (ret) {
        return ret;
    }
    GolDisplaySurface* obj = this->surface;
    obj->allocate(this, this->width, this->height, this->depth);
    this->flags = (this->flags | DRAWSTATE_OPEN) & ~DRAWSTATE_SUSPENDED;
    return 0;
}

void GolDrawState::enableDitherFilter() {
}

void GolDrawState::disableDitherFilter() {
}

void GolDrawState::swapBuffers() {
    this->surface->swapBuffers(0);
}

void GolDrawState::close() {
    GolDisplaySurface* obj = this->surface;
    this->flags &= ~DRAWSTATE_OPEN;
    if (obj != NULL && (obj->surfaceFlags & SURFACE_ALLOCATED)) {
        obj->release();
    }
}
