#include "common.h"
#include "types/render/draw_state.h"

void GolDrawState::close() {
    GolDisplaySurface* obj = this->unk10;
    this->unkC &= ~1;
    if (obj != NULL && (obj->unk22 & 1)) {
        obj->release();
    }
}

void GolDrawState::swapBuffers() {
    this->unk10->swapBuffers(0);
}

void GolDrawState::disableDitherFilter() {
}

void GolDrawState::enableDitherFilter() {
}

s32 GolDrawState::setMode(s32 a, s32 b, s32 c, s32 d) {
    if (a == 0) {
        a = 0x140;
    }
    if (b == 0) {
        b = 0xF0;
    }
    if (c == 0) {
        c = 0x10;
    }
    this->unk0 = a;
    this->unk4 = b;
    this->unk8 = c;
    this->unkC = d;
    s32 ret = this->applyVideoMode();
    if (ret) {
        return ret;
    }
    GolDisplaySurface* obj = this->unk10;
    obj->allocate(this, this->unk0, this->unk4, this->unk8);
    this->unkC = (this->unkC | 1) & ~2;
    return 0;
}

void GolDrawState::suspend() {
    GolDisplaySurface* obj = this->unk10;
    this->unkC |= 2;
    if (obj != NULL && (obj->unk22 & 1)) {
        obj->release();
    }
}

s32 GolDrawState::resetMode(s32 a, s32 b, s32 c, s32 d) {
    if (this->unkC & 1) {
        this->close();
    }
    this->unkC |= 2;
    s32 ret = GolDrawState::setMode(a, b, c, d);
    if (ret) {
        return ret;
    }
    return 0;
}

GolDrawState::~GolDrawState() {
}

GolDrawState::GolDrawState() {
    this->unk0 = 0;
    this->unk4 = 0;
    this->unk8 = 0;
    this->unkC = 0;
    this->unk10 = NULL;
}

s32 GolDrawState::func_80016AB8() {
    return this->unkC & 0x80000;
}

s32 GolDrawState::func_80016AC8() {
    return this->unkC & 0x40000;
}

s32 GolDrawState::func_80016AD8() {
    return this->unkC & 0x10000;
}

s32 GolDrawState::func_80016AE8() {
    return this->unkC & 0x400;
}

s32 GolDrawState::func_80016AF4() {
    return this->unkC & 0x2000;
}

s32 GolDrawState::func_80016B00() {
    return this->unkC & 0x200;
}

s32 GolDrawState::isDivotOn() {
    return this->unkC & 0x100;
}

s32 GolDrawState::isDitherFilter() {
    return this->unkC & 0x40;
}

s32 GolDrawState::isGammaDither() {
    return this->unkC & 0x40;
}

s32 GolDrawState::isGammaOn() {
    return this->unkC & 0x20;
}

s32 GolDrawState::isPal() {
    return this->unkC & 0x10;
}

s32 GolDrawState::isAntiAliased() {
    return this->unkC & 0x8;
}

s32 GolDrawState::isInterlaced() {
    return this->unkC & 0x4;
}

s32 GolDrawState::isSuspended() {
    return this->unkC & 0x2;
}

s32 GolDrawState::isOpen() {
    return this->unkC & 0x1;
}

s32 GolDrawState::getDepth() {
    return this->unk8;
}

s32 GolDrawState::getHeight() {
    return this->unk4;
}

s32 GolDrawState::getWidth() {
    return this->unk0;
}

GolDisplaySurface* GolDrawState::getSurface() {
    return this->unk10;
}
