#include "common.h"
#include "types/gol_surface.h"
#include "src/main/gol_surface.h"

#ifdef NON_MATCHING
void GolSurface::fill(u32 fill) {  // differs: row counter and row end swap registers
    u8* addr;
    s32 pitch;
    s32 didLock;
    if (this->unk22 & 2) {
        addr = this->unk18;
        pitch = this->unk20;
        didLock = 0;
    } else {
        this->lock(&addr, &pitch, 2);
        didLock = 1;
    }
    u32 width = this->unk26;
    u32 height = this->unk28;
    switch (this->hdr.bitDepth) {
        case 4:
            fill &= 0xF;
            width = this->unk26 / 2;
            fill = fill | fill << 4;
            // fallthrough
        case 8: {
            u32 y = 0;
            if (height != 0) {
                u32 v = fill;
                do {
                    u8* p = addr;
                    u8* end = p + width;
                    if (p < end) {
                        do {
                            *p = v;
                            p++;
                        } while (p < end);
                    }
                    addr += pitch;
                    y++;
                } while (y < height);
            }
            break;
        }
        case 16: {
            u32 y = 0;
            if (height != 0) {
                u32 v = fill;
                width *= 2;
                do {
                    u8* p = addr;
                    u8* end = p + width;
                    if (p < end) {
                        do {
                            *(u16*)p = v;
                            p += 2;
                        } while (p < end);
                    }
                    addr += pitch;
                    y++;
                } while (y < height);
            }
            break;
        }
        case 24: {
            u32 mid = fill >> 8;
            u32 hi = fill >> 16;
            u32 y = 0;
            if (height != 0) {
                u32 lo = fill;
                width = width + width * 2;
                do {
                    u8* p = addr;
                    u8* end = p + width;
                    if (p < end) {
                        do {
                            *p++ = hi;
                            *p++ = mid;
                            *p++ = lo;
                        } while (p < end);
                    }
                    addr += pitch;
                    y++;
                } while (y < height);
            }
            break;
        }
        case 32: {
            u32 y = 0;
            if (height != 0) {
                u32 rowBytes = width * 4;
                do {
                    u8* p = addr;
                    u8* end = p + rowBytes;
                    if (p < end) {
                        do {
                            *(u32*)p = fill;
                            p += 4;
                        } while (p < end);
                    }
                    addr += pitch;
                    y++;
                } while (y < height);
            }
            break;
        }
    }
    if (didLock) {
        this->unlock();
    }
}
#else
INCLUDE_ASM("src/main/gol_surface", fill__10GolSurfaceUl);
#endif

#ifdef NON_MATCHING
void GolSurface::blitRaw(s32 dstX, s32 dstY, u8* srcAddr, s32 srcPitch, GolRect* clip) {  // differs: register allocation, address order in the 4-bit loop
    if (clip->unk0 >= clip->unk8) {
        return;
    }
    u32 srcW = clip->unk8 - clip->unk0;
    if (clip->unk4 >= clip->unkC) {
        return;
    }
    u32 srcH = clip->unkC - clip->unk4;
    if ((u32)dstX >= this->unk26) {
        return;
    }
    if ((u32)dstY >= this->unk28) {
        return;
    }
    if (dstX + srcW > this->unk26) {
        srcW = this->unk26 - dstX;
    }
    if (dstY + srcH > this->unk28) {
        srcH = this->unk28 - dstY;
    }
    u8* dstAddr;
    s32 dstPitch;
    s32 didLock;
    if (this->unk22 & 2) {
        dstAddr = this->unk18;
        dstPitch = this->unk20;
        didLock = 0;
    } else {
        this->lock(&dstAddr, &dstPitch, 2);
        didLock = 1;
    }
    if (this->hdr.bitDepth == 4) {
        srcAddr += srcPitch * clip->unk4;
        dstAddr += dstPitch * dstY;
        u32 dstMaskInit;
        u32 dstShiftInit;
        if (dstX & 1) {
            dstMaskInit = 0xF0;
            dstShiftInit = 0;
        } else {
            dstMaskInit = 0x0F;
            dstShiftInit = 4;
        }
        u32 srcMaskInit;
        u32 srcShiftInit;
        if (clip->unk0 & 1) {
            srcMaskInit = 0x0F;
            srcShiftInit = 0;
        } else {
            srcMaskInit = 0xF0;
            srcShiftInit = 4;
        }
        u32 y = 0;
        if (srcH != 0) {
            do {
                u32 dstMask = dstMaskInit;
                u32 dstShift = dstShiftInit;
                u32 srcMask = srcMaskInit;
                u32 srcShift = srcShiftInit;
                u32 x = 0;
                if (srcW != 0) {
                    do {
                        u8* dByte = dstAddr + ((dstX + x) >> 1);
                        u8* sByte = srcAddr + ((clip->unk0 + x) >> 1);
                        x++;
                        u32 dVal = *dByte & dstMask;
                        dstMask = ~dstMask;
                        u32 sVal = *sByte & srcMask;
                        srcMask = ~srcMask;
                        u32 nibble = (sVal >> srcShift) << dstShift;
                        dstShift ^= 4;
                        srcShift ^= 4;
                        *dByte = dVal | nibble;
                    } while (x < srcW);
                }
                dstAddr += dstPitch;
                srcAddr += srcPitch;
                y++;
            } while (y < srcH);
        }
    } else {
        u32 bpp = this->hdr.bitDepth >> 3;
        srcAddr += bpp * clip->unk0;
        srcAddr += srcPitch * clip->unk4;
        dstAddr += bpp * dstX;
        u32 rowBytes = srcW * bpp;
        dstAddr += dstPitch * dstY;
        u32 y = 0;
        if (srcH != 0) {
            do {
                u8* d = dstAddr;
                u8* dEnd = d + rowBytes;
                u8* s = srcAddr;
                while (d < dEnd) {
                    *d = *s;
                    d++;
                    s++;
                }
                dstAddr += dstPitch;
                srcAddr += srcPitch;
                y++;
            } while (y < srcH);
        }
    }
    if (didLock) {
        this->unlock();
    }
}
#else
INCLUDE_ASM("src/main/gol_surface", blitRaw__10GolSurfacellPUclP7GolRect);
#endif

void GolSurface::blit(s32 a1, s32 a2, GolSurface* src, GolRect* clip) {
    if (this->hdr.bitDepth != src->hdr.bitDepth) {
        return;
    }
    if ((s32)src->unk26 < clip->unk8) {
        clip->unk8 = src->unk26;
    }
    if ((s32)src->unk28 < clip->unkC) {
        clip->unkC = src->unk28;
    }
    if (this->hdr.paletteMask) {
        this->getPalette()->copyFrom(src->getPalette());
    }
    u8* addr;
    s32 pitch;
    s32 didLock = 0;
    if (src->unk22 & 2) {
        addr = src->unk18;
        pitch = src->unk20;
    } else {
        src->lock(&addr, &pitch, 1);
        didLock = 1;
    }
    this->blitRaw(a1, a2, addr, pitch, clip);
    if (didLock) {
        src->unlock();
    }
}

void GolSurface::copyFrontToBack(void*, s16, s16, s32) {
}

void GolSurface::vfunc12() {
}

GolPaletteBase* GolSurface::getPalette() {
    return NULL;
}

void GolSurface::vfunc7() {
}

void GolSurface::swapBuffers(s32) {
}

void GolSurface::unlockBack() {
    u16 v = this->unk24;
    if (v & 2) {
        this->unk24 = v & 0xFFE5;
    }
}

void GolSurface::lockBack(u8** outAddr, s32* outPitch, s32 mode) {
    *outPitch = this->unk20;
    *outAddr = (u8*)this->unk1C;
    u16 v = this->unk24;
    this->unk24 = v | 2;
    if (mode & 1) {
        this->unk24 = v | 0xA;
    }
    if (mode & 2) {
        this->unk24 = this->unk24 | 0x10;
    }
}

void GolSurface::unlock() {
    u16 v = this->unk22;
    if (v & 2) {
        this->unk22 = v & 0xFFE5;
    }
}

void GolSurface::lock(u8** outAddr, s32* outPitch, s32 mode) {
    *outPitch = this->unk20;
    *outAddr = this->unk18;
    u16 v = this->unk22;
    this->unk22 = v | 2;
    if (mode & 1) {
        this->unk22 = v | 0xA;
    }
    if (mode & 2) {
        this->unk22 = this->unk22 | 0x10;
    }
}

GolSurface::~GolSurface() {
}

GolSurface::GolSurface() {
    this->unk18 = NULL;
    this->unk1C = 0;
    this->unk20 = 0;
    this->unk22 = 0;
    this->unk24 = 0;
    this->unk26 = 0;
    this->unk28 = 0;
}

s32 GolSurface_PackColor(GolSurface* self, const u8* rgba) {
    return self->hdr.packColor(rgba);
}

u16 GolSurface_GetPaletteMask(GolSurface* self) {
    return self->hdr.paletteMask;
}

s32 GolSurface_GetIntensityMask(GolSurface* self) {
    return self->hdr.unk10;
}

s32 GolSurface_GetAlphaMask(GolSurface* self) {
    return self->hdr.maskAlpha;
}

s32 GolSurface_GetBlueMask(GolSurface* self) {
    return self->hdr.maskBlue;
}

s32 GolSurface_GetGreenMask(GolSurface* self) {
    return self->hdr.maskGreen;
}

s32 GolSurface_GetRedMask(GolSurface* self) {
    return self->hdr.maskRed;
}

s32 GolSurface_GetPaletteShift(GolSurface* self) {
    return self->hdr.ctzPaletteMask();
}

s32 GolSurface_GetIntensityShift(GolSurface* self) {
    return self->hdr.ctzUnk10();
}

s32 GolSurface_GetAlphaShift(GolSurface* self) {
    return self->hdr.ctzMaskAlpha();
}

s32 GolSurface_GetBlueShift(GolSurface* self) {
    return self->hdr.ctzMaskBlue();
}

s32 GolSurface_GetGreenShift(GolSurface* self) {
    return self->hdr.ctzMaskGreen();
}

s32 GolSurface_GetRedShift(GolSurface* self) {
    return self->hdr.ctzMaskRed();
}

s32 GolSurface_GetPaletteBits(GolSurface* self) {
    return self->hdr.bitWidthPaletteMask();
}

s32 GolSurface_GetIntensityBits(GolSurface* self) {
    return self->hdr.bitWidthUnk10();
}

s32 GolSurface_GetAlphaBits(GolSurface* self) {
    return self->hdr.bitWidthMaskAlpha();
}

s32 GolSurface_GetBlueBits(GolSurface* self) {
    return self->hdr.bitWidthMaskBlue();
}

s32 GolSurface_GetGreenBits(GolSurface* self) {
    return self->hdr.bitWidthMaskGreen();
}

s32 GolSurface_GetRedBits(GolSurface* self) {
    return self->hdr.bitWidthMaskRed();
}

s32 GolSurface_HasIntensity(GolSurface* self) {
    return self->hdr.unk10 != 0;
}

s32 GolSurface_HasAlpha(GolSurface* self) {
    return self->hdr.maskAlpha != 0;
}

s32 GolSurface_IsPaletted(GolSurface* self) {
    return self->hdr.paletteMask != 0;
}

s32 func_8001679C(GolSurface* self) {
    return self->unk22 & 4;
}

s32 GolSurface_IsBackLocked(GolSurface* self) {
    return self->unk24 & 2;
}

s32 GolSurface_IsLocked(GolSurface* self) {
    return self->unk22 & 2;
}

s32 GolSurface_IsAllocated(GolSurface* self) {
    return self->unk22 & 1;
}

void GolSurface_CopyFormat(GolSurface* self, GolSurface* dst) {
    dst->hdr = self->hdr;
}

u16 GolSurface_GetBitDepth(GolSurface* self) {
    return self->hdr.bitDepth;
}

u16 GolSurface_GetHeight(GolSurface* self) {
    return self->unk28;
}

u16 GolSurface_GetNumRows(GolSurface* self) {
    return self->unk28;
}

u16 GolSurface_GetWidth(GolSurface* self) {
    return self->unk26;
}

u16 GolSurface_GetNumColumns(GolSurface* self) {
    return self->unk26;
}
