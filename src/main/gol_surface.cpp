#include "common.h"
#include "types/gol_surface.h"
#include "src/main/gol_surface.h"

// Built -O3 (Makefile O3_SRCS): the functions small enough to inline come out at the end of the TU in
// reverse order of definition; only fill and blitRaw are emitted in place.

u16 GolSurface::getNumColumns() {
    return this->width;
}

u16 GolSurface::getWidth() {
    return this->width;
}

u16 GolSurface::getNumRows() {
    return this->height;
}

u16 GolSurface::getHeight() {
    return this->height;
}

u16 GolSurface::getBitDepth() {
    return this->hdr.bitDepth;
}

void GolSurface::copyFormat(GolSurface* dst) {
    dst->hdr = this->hdr;
}

s32 GolSurface::isAllocated() {
    return this->surfaceFlags & SURFACE_ALLOCATED;
}

s32 GolSurface::isLocked() {
    return this->surfaceFlags & SURFACE_LOCKED;
}

s32 GolSurface::isBackLocked() {
    return this->backFlags & SURFACE_LOCKED;
}

s32 GolSurface::func_8001679C() {
    return this->surfaceFlags & SURFACE_4;
}

s32 GolSurface::isPaletted() {
    return this->hdr.paletteMask != 0;
}

s32 GolSurface::hasAlpha() {
    return this->hdr.maskAlpha != 0;
}

s32 GolSurface::hasIntensity() {
    return this->hdr.maskIntensity != 0;
}

s32 GolSurface::getRedBits() {
    return this->hdr.bitWidthMaskRed();
}

s32 GolSurface::getGreenBits() {
    return this->hdr.bitWidthMaskGreen();
}

s32 GolSurface::getBlueBits() {
    return this->hdr.bitWidthMaskBlue();
}

s32 GolSurface::getAlphaBits() {
    return this->hdr.bitWidthMaskAlpha();
}

s32 GolSurface::getIntensityBits() {
    return this->hdr.bitWidthMaskIntensity();
}

s32 GolSurface::getPaletteBits() {
    return this->hdr.bitWidthPaletteMask();
}

s32 GolSurface::getRedShift() {
    return this->hdr.ctzMaskRed();
}

s32 GolSurface::getGreenShift() {
    return this->hdr.ctzMaskGreen();
}

s32 GolSurface::getBlueShift() {
    return this->hdr.ctzMaskBlue();
}

s32 GolSurface::getAlphaShift() {
    return this->hdr.ctzMaskAlpha();
}

s32 GolSurface::getIntensityShift() {
    return this->hdr.ctzMaskIntensity();
}

s32 GolSurface::getPaletteShift() {
    return this->hdr.ctzPaletteMask();
}

s32 GolSurface::getRedMask() {
    return this->hdr.maskRed;
}

s32 GolSurface::getGreenMask() {
    return this->hdr.maskGreen;
}

s32 GolSurface::getBlueMask() {
    return this->hdr.maskBlue;
}

s32 GolSurface::getAlphaMask() {
    return this->hdr.maskAlpha;
}

s32 GolSurface::getIntensityMask() {
    return this->hdr.maskIntensity;
}

u16 GolSurface::getPaletteMask() {
    return this->hdr.paletteMask;
}

s32 GolSurface::packColor(const u8* rgba) {
    return this->hdr.packColor(rgba);
}

GolSurface::GolSurface() {
    this->pixels = NULL;
    this->backPixels = NULL;
    this->pitch = 0;
    this->surfaceFlags = 0;
    this->backFlags = 0;
    this->width = 0;
    this->height = 0;
}

GolSurface::~GolSurface() {
}

void GolSurface::lock(u8** outAddr, s32* outPitch, s32 mode) {
    *outPitch = this->pitch;
    *outAddr = this->pixels;
    u16 v = this->surfaceFlags;
    this->surfaceFlags = v | SURFACE_LOCKED;
    if (mode & LOCK_READ) {
        this->surfaceFlags = v | SURFACE_LOCKED | SURFACE_LOCKED_READ;
    }
    if (mode & LOCK_WRITE) {
        this->surfaceFlags = this->surfaceFlags | SURFACE_LOCKED_WRITE;
    }
}

void GolSurface::unlock() {
    u16 v = this->surfaceFlags;
    if (v & SURFACE_LOCKED) {
        this->surfaceFlags = v & (u16)~(SURFACE_LOCKED | SURFACE_LOCKED_READ | SURFACE_LOCKED_WRITE);
    }
}

void GolSurface::lockBack(u8** outAddr, s32* outPitch, s32 mode) {
    *outPitch = this->pitch;
    *outAddr = this->backPixels;
    u16 v = this->backFlags;
    this->backFlags = v | SURFACE_LOCKED;
    if (mode & LOCK_READ) {
        this->backFlags = v | SURFACE_LOCKED | SURFACE_LOCKED_READ;
    }
    if (mode & LOCK_WRITE) {
        this->backFlags = this->backFlags | SURFACE_LOCKED_WRITE;
    }
}

void GolSurface::unlockBack() {
    u16 v = this->backFlags;
    if (v & SURFACE_LOCKED) {
        this->backFlags = v & (u16)~(SURFACE_LOCKED | SURFACE_LOCKED_READ | SURFACE_LOCKED_WRITE);
    }
}

void GolSurface::swapBuffers(s32) {
}

void GolSurface::vfunc7() {
}

GolPaletteBase* GolSurface::getPalette() {
    return NULL;
}

void GolSurface::vfunc12() {
}

void GolSurface::copyFrontToBack(void*, s16, s16, s32) {
}

void GolSurface::blit(s32 a1, s32 a2, GolSurface* src, GolRect* clip) {
    if (this->hdr.bitDepth != src->hdr.bitDepth) {
        return;
    }
    if ((s32)src->width < clip->right) {
        clip->right = src->width;
    }
    if ((s32)src->height < clip->bottom) {
        clip->bottom = src->height;
    }
    if (this->hdr.paletteMask) {
        this->getPalette()->copyFrom(src->getPalette());
    }
    u8* addr;
    s32 pitch;
    s32 didLock = 0;
    if (src->surfaceFlags & SURFACE_LOCKED) {
        addr = src->pixels;
        pitch = src->pitch;
    } else {
        src->lock(&addr, &pitch, LOCK_READ);
        didLock = 1;
    }
    this->blitRaw(a1, a2, addr, pitch, clip);
    if (didLock) {
        src->unlock();
    }
}

void GolSurface::fill(u32 fill) {
    u8* addr;
    s32 pitch;
    s32 didLock;
    u32 y;
    if (this->surfaceFlags & SURFACE_LOCKED) {
        addr = this->pixels;
        pitch = this->pitch;
        didLock = 0;
    } else {
        this->lock(&addr, &pitch, LOCK_WRITE);
        didLock = 1;
    }
    u32 width = this->width;
    u32 height = this->height;
    switch (this->hdr.bitDepth) {
        case 4:
            fill &= 0xF;
            width = this->width / 2;
            fill = fill | fill << 4;
            // fallthrough
        case 8: {
            u8 v = fill;
            y = 0;
            if (height != 0) {
            row8:
                u8* p = addr;
                u8* end = p + width;
                if (p < end) {
                pixel8:
                    *p = v;
                    p += 1;
                    if (p < end) goto pixel8;
                }
                addr += pitch;
                y++;
                if (y < height) goto row8;
            }
            break;
        }
        case 16: {
            u16 v = fill;
            y = 0;
            if (height != 0) {
                u32 rowBytes = width * 2;
            row16:
                u8* p = addr;
                u8* end = p + rowBytes;
                if (p < end) {
                pixel16:
                    *(u16*)p = v;
                    p += 2;
                    if (p < end) goto pixel16;
                }
                addr += pitch;
                y++;
                if (y < height) goto row16;
            }
            break;
        }
        case 24: {
            u8 mid = fill >> 8;
            u8 hi = fill >> 16;
            u8 v = fill;
            y = 0;
            if (height != 0) {
                u32 rowBytes = width * 3;
            row24:
                u8* p = addr;
                u8* end = p + rowBytes;
                if (p < end) {
                pixel24:
                    *p++ = hi;
                    *p++ = mid;
                    *p++ = v;
                    if (p < end) goto pixel24;
                }
                addr += pitch;
                y++;
                if (y < height) goto row24;
            }
            break;
        }
        case 32: {
            y = 0;
            if (height != 0) {
                u32 rowBytes = width * 4;
            row32:
                u8* p = addr;
                u8* end = p + rowBytes;
                if (p < end) {
                pixel32:
                    *(u32*)p = fill;
                    p += 4;
                    if (p < end) goto pixel32;
                }
                addr += pitch;
                y++;
                if (y < height) goto row32;
            }
            break;
        }
    }
    if (didLock) {
        this->unlock();
    }
}

void GolSurface::blitRaw(s32 dstX, s32 dstY, u8* srcAddr, s32 srcPitch, GolRect* clip) {
    if (clip->left >= clip->right) {
        return;
    }
    u32 srcW = clip->right - clip->left;
    if (clip->top >= clip->bottom) {
        return;
    }
    u32 srcH = clip->bottom - clip->top;
    if ((u32)dstX >= this->width) {
        return;
    }
    if ((u32)dstY >= this->height) {
        return;
    }
    if (dstX + srcW > this->width) {
        srcW = this->width - dstX;
    }
    if (dstY + srcH > this->height) {
        srcH = this->height - dstY;
    }
    u8* dstAddr;
    s32 dstPitch;
    s32 didLock;
    u8* d;
    u8* s;
    u32 y;
    if (this->surfaceFlags & SURFACE_LOCKED) {
        dstAddr = this->pixels;
        dstPitch = this->pitch;
        didLock = 0;
    } else {
        this->lock(&dstAddr, &dstPitch, LOCK_WRITE);
        didLock = 1;
    }
    if (this->hdr.bitDepth == 4) {
        srcAddr += srcPitch * clip->top;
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
        if (clip->left & 1) {
            srcMaskInit = 0x0F;
            srcShiftInit = 0;
        } else {
            srcMaskInit = 0xF0;
            srcShiftInit = 4;
        }
        y = 0;
        if (srcH != 0) {
            do {
                u32 dstMask = dstMaskInit;
                u32 dstShift = dstShiftInit;
                u32 srcMask = srcMaskInit;
                u32 srcShift = srcShiftInit;
                u32 x = 0;
                if (srcW != 0) {
                    do {
                        d = dstAddr + ((dstX + x) >> 1);
                        s = srcAddr + ((clip->left + x) >> 1);
                        x++;
                        u32 dVal = *d & dstMask;
                        dstMask = ~dstMask;
                        u32 sVal = *s & srcMask;
                        srcMask = ~srcMask;
                        u32 nibble = (sVal >> srcShift) << dstShift;
                        dstShift ^= 4;
                        srcShift ^= 4;
                        *d = dVal | nibble;
                    } while (x < srcW);
                }
                dstAddr += dstPitch;
                srcAddr += srcPitch;
                y++;
            } while (y < srcH);
        }
    } else {
        u32 dstRow;
        u32 bpp = this->hdr.bitDepth >> 3;
        srcAddr += bpp * clip->left;
        srcAddr += srcPitch * clip->top;
        dstAddr += bpp * dstX;
        u32 rowBytes = srcW * bpp;
        dstRow = dstPitch * dstY;
        dstAddr += dstRow;
        y = 0;
        if (srcH != 0) {
            do {
                d = dstAddr;
                u8* dEnd = d + rowBytes;
                s = srcAddr;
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
