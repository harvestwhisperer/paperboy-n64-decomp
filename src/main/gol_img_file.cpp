#include "common.h"
#include "types/gol_img_file.h"
#include "types/gol_surface.h"
#include "src/main/gol_img_file.h"
#include "src/main/pak_note_name.h"

// Built -O3 (Makefile O3_SRCS): the functions small enough to inline come out at the end of the TU in
// reverse order of definition.

// The colour black palette entries are mapped to.
ColorRGBA gImgBlackColor = { 8, 8, 8, 255 };

s32 GolImgFile::isOpen() {
    return this->file.state & STREAM_OPEN;
}

s32 GolImgFile::getWidth() {
    return this->width;
}

s32 GolImgFile::getStride() {
    return this->stride;
}

s32 GolImgFile::getHeight() {
    return this->height;
}

void GolImgFile::getFormat(GolSurfaceFormat* out) {
    *out = this->pixelFormat;
}

u16 GolImgFile::getBitDepth() {
    return this->pixelFormat.bitDepth;
}

s32 GolImgFile::isPaletted() {
    return this->pixelFormat.paletteMask != 0;
}

s32 GolImgFile::hasAlpha() {
    return this->pixelFormat.maskAlpha != 0;
}

s32 GolImgFile::hasIntensity() {
    return this->pixelFormat.maskIntensity != 0;
}

s32 GolImgFile::getRedBits() {
    return this->pixelFormat.bitWidthMaskRed();
}

s32 GolImgFile::getGreenBits() {
    return this->pixelFormat.bitWidthMaskGreen();
}

s32 GolImgFile::getBlueBits() {
    return this->pixelFormat.bitWidthMaskBlue();
}

s32 GolImgFile::getAlphaBits() {
    return this->pixelFormat.bitWidthMaskAlpha();
}

s32 GolImgFile::getIntensityBits() {
    return this->pixelFormat.bitWidthMaskIntensity();
}

s32 GolImgFile::getPaletteBits() {
    return this->pixelFormat.bitWidthPaletteMask();
}

u32 GolImgFile::getRedMask() {
    return this->pixelFormat.maskRed;
}

u32 GolImgFile::getGreenMask() {
    return this->pixelFormat.maskGreen;
}

u32 GolImgFile::getBlueMask() {
    return this->pixelFormat.maskBlue;
}

u32 GolImgFile::getAlphaMask() {
    return this->pixelFormat.maskAlpha;
}

u32 GolImgFile::getIntensityMask() {
    return this->pixelFormat.maskIntensity;
}

u16 GolImgFile::getPaletteMask() {
    return this->pixelFormat.paletteMask;
}

u8* GolImgFile::getPalette() {
    return (u8*)this->palette;
}

void GolImgFile::setPalette(u8* src) {
    memcpy(this->palette, src, 0x400);
}

void GolImgFile::setColorKey(u8* src) {
    memcpy(&this->keyReplaceColor, src, 4);
}

s32 GolImgFile::getImageSize() {
    return this->stride * this->height;
}

void GolImgFile::func_8001E968() {
    this->unk5A4 = 1;
}

void GolImgFile::func_8001E960() {
    this->unk5A4 = 0;
}

void GolImgFile::enableBlackRemap() {
    this->remapBlack = 1;
}

void GolImgFile::disableBlackRemap() {
    this->remapBlack = 0;
}

GolImgFile::GolImgFile() {
    this->width = 0;
    this->height = 0;
    this->stride = 0;
    hasColorKey = 0;
    this->paletteCount = 0;
    keyColor.r = 0;
    keyColor.g = 0;
    keyColor.b = 0;
    keyColor.a = 0;
    opaqueAlpha = 0;
    unk64 = 0;
    keyReplaceColor.r = 0;
    keyReplaceColor.g = 0;
    keyReplaceColor.b = 0;
    keyReplaceColor.a = 0;
    keyReplacePixel = 0;
    unk5A4 = 0;
    remapBlack = 0;
    headColorCount = 0;
    tailColorCount = 0;
    dstColorCount = 0;
    dstColors = NULL;
}

GolImgFile::~GolImgFile() {
    close();
}

void GolImgFile::open(const char* filename) {
    char buf[256];
    s32 err = file.open(filename, OPEN_READ, 0x2000);
    if (err != 0) {
        strcpy(buf, GolStream::errorMessage(err));
        strcat(buf, "\nFile: ");
        strcat(buf, filename);
        __assert("", NULL, 0, NULL);
    }
    GolSurfaceFormat* pf = &pixelFormat;
    pf->maskRed = 0;
    pf->maskGreen = 0;
    pf->maskBlue = 0;
    pf->maskAlpha = 0;
    pf->maskIntensity = 0;
    pf->paletteMask = 0;
    unk5A4 = 0;
    remapBlack = 0;
    readHeader();
}

void GolImgFile::close() {
    file.close();
    if (dstColors != NULL) {
        delete[] dstColors;
        dstColors = NULL;
    }
}

void GolImgFile::mapPalette(GolPaletteBase* dstPalette, u8* transColor) {
    s32 transparent = -1;
    u32 count = 1 << this->pixelFormat.bitDepth;
    u32 i;
    if (transColor != NULL) {
        for (i = 0; i < count; i++) {
            if (transColor[0] == this->palette[i].r && transColor[1] == this->palette[i].g && transColor[2] == this->palette[i].b) {
                transparent = i;
                if (this->hasColorKey != 0) {
                    this->palette[i].r = this->keyReplaceColor.r;
                    this->palette[i].g = this->keyReplaceColor.g;
                    this->palette[i].b = this->keyReplaceColor.b;
                    this->palette[i].a = 0;
                }
                break;
            }
        }
    }
    u32 available = dstPalette->getFreeCount();
    this->dstColorCount = dstPalette->getCount();
    if (this->dstColorCount < count) {
        count = this->dstColorCount;
    }
    if (this->dstColorCount == available && transColor == NULL) {
        for (i = 0; i < count; i++) {
            this->indexMap[i] = i;
        }
        dstPalette->setEntries(this->palette, 0, count);
    } else {
        if (this->dstColors == NULL) {
            this->dstColors = new ColorRGBA[this->dstColorCount];
            if (this->dstColors == NULL) {
                __assert("", NULL, 0, NULL);
            }
        }
        u32 first = dstPalette->getFirstFree();
        this->headColorCount = first;
        if (first != 0) {
            dstPalette->getEntries((u8*)this->dstColors, 0, first);
        }
        this->tailColorCount = this->dstColorCount - available - first;
        if (this->tailColorCount != 0 && available < this->dstColorCount) {
            dstPalette->getEntries((u8*)(this->dstColors + (first + available)), first + available, this->tailColorCount);
        }
        if (transparent >= 0) {
            this->indexMap[transparent] = findOrAddColor(&this->palette[transparent]);
            for (i = 0; i < count; i++) {
                if (i != transparent) {
                    this->indexMap[i] = findOrAddColor(&this->palette[i]);
                }
            }
        } else if (this->remapBlack != 0) {
            for (i = 0; i < count; i++) {
                if (this->palette[i].r == 0 && this->palette[i].g == 0 && this->palette[i].b == 0) {
                    gImgBlackColor.a = this->palette[i].a;
                    this->indexMap[i] = findOrAddColor(&gImgBlackColor);
                } else {
                    this->indexMap[i] = findOrAddColor(&this->palette[i]);
                }
            }
        } else {
            for (i = 0; i < count; i++) {
                this->indexMap[i] = findOrAddColor(&this->palette[i]);
            }
        }
        dstPalette->setEntries(this->dstColors + first, first, this->headColorCount - first);
        delete[] this->dstColors;
        this->dstColors = NULL;
    }
}

s32 GolImgFile::findOrAddColor(ColorRGBA* color) {
    u32 i = 0;
    for (; i < this->headColorCount; i++) {
        if (color->r == this->dstColors[i].r && color->g == this->dstColors[i].g && color->b == this->dstColors[i].b) {
            return i;
        }
    }
    for (i = this->dstColorCount - this->tailColorCount; i < this->dstColorCount; i++) {
        if (color->r == this->dstColors[i].r && color->g == this->dstColors[i].g && color->b == this->dstColors[i].b) {
            return i;
        }
    }
    s32 idx;
    if ((this->headColorCount + this->tailColorCount) >= this->dstColorCount) {
        s32 minDist = 0x7FFFFFFF;
        s32 dist;
        i = 0;
        idx = 0;
        for (; i < this->dstColorCount; i++) {
            dist = (this->dstColors[i].r - color->r) * (this->dstColors[i].r - color->r) + (this->dstColors[i].g - color->g) * (this->dstColors[i].g - color->g) + (this->dstColors[i].b - color->b) * (this->dstColors[i].b - color->b);
            if (dist < minDist) {
                idx = i;
                minDist = dist;
            }
        }
        return idx;
    }
    idx = this->headColorCount;
    this->dstColors[idx].r = color->r;
    this->dstColors[idx].g = color->g;
    this->dstColors[idx].b = color->b;
    this->dstColors[idx].a = color->a;
    this->headColorCount = this->headColorCount + 1;
    return idx;
}

void GolImgFile::setupConversion(GolSurfaceFormat* dstPf, u8* transColor) {
    this->hasColorKey = 0;
    if (dstPf->paletteMask != 0) {
        if (transColor != NULL) {
            this->hasColorKey = 1;
        }
    } else {
        switch (this->pixelFormat.bitDepth) {
            case 4:
                this->byteSteps = 0x80;
                break;
            case 8:
                this->byteSteps = 0x88;
                break;
            case 16:
                this->byteSteps = 0x99;
                break;
            case 24:
                this->byteSteps = 0xBB;
                break;
            case 32:
                this->byteSteps = 0xFF;
                break;
            default:
                __assert("", NULL, 0, NULL);
                break;
        }
        GolSurfaceFormat* srcPf = &this->pixelFormat;
        u32 srcRedWidth = 8;
        u32 srcGreenWidth, srcBlueWidth, srcAlphaWidth;
        if (srcPf->paletteMask != 0) {
            srcGreenWidth = 8;
            srcBlueWidth = 8;
            srcAlphaWidth = 0;
            this->srcRedShift = 0;
            this->srcGreenShift = 0;
            this->srcBlueShift = 0;
            this->srcAlphaShift = 0;
        } else {
            this->srcRedShift = srcPf->ctzMaskRed();
            srcRedWidth = srcPf->bitWidthMaskRed();
            this->srcGreenShift = srcPf->ctzMaskGreen();
            srcGreenWidth = srcPf->bitWidthMaskGreen();
            this->srcBlueShift = srcPf->ctzMaskBlue();
            srcBlueWidth = srcPf->bitWidthMaskBlue();
            this->srcAlphaShift = srcPf->ctzMaskAlpha();
            srcAlphaWidth = srcPf->bitWidthMaskAlpha();
        }
        u32 dstRedWidth = dstPf->bitWidthMaskRed();
        if (dstRedWidth < srcRedWidth) {
            this->srcRedShift += srcRedWidth - dstRedWidth;
        }
        this->dstRedShift = dstPf->ctzMaskRed();
        if (srcRedWidth < dstRedWidth) {
            this->dstRedShift += dstRedWidth - srcRedWidth;
        }
        u32 dstBlueWidth;
        u32 dstGreenWidth = dstPf->bitWidthMaskGreen();
        if (dstGreenWidth < srcGreenWidth) {
            this->srcGreenShift += srcGreenWidth - dstGreenWidth;
        }
        this->dstGreenShift = dstPf->ctzMaskGreen();
        if (srcGreenWidth < dstGreenWidth) {
            this->dstGreenShift += dstGreenWidth - srcGreenWidth;
        }
        dstBlueWidth = dstPf->bitWidthMaskBlue();
        if (dstBlueWidth < srcBlueWidth) {
            this->srcBlueShift += srcBlueWidth - dstBlueWidth;
        }
        this->dstBlueShift = dstPf->ctzMaskBlue();
        if (srcBlueWidth < dstBlueWidth) {
            this->dstBlueShift += dstBlueWidth - srcBlueWidth;
        }
        if (transColor != NULL) {
            s32 redShift = 8 - dstRedWidth;
            s32 greenShift = 8 - dstGreenWidth;
            this->hasColorKey = 1;
            this->keyColor.r = (s32)transColor[0] >> redShift;
            this->keyColor.g = (s32)transColor[1] >> greenShift;
            s32 v1 = ((s32)this->keyReplaceColor.r >> redShift) << this->dstRedShift;
            s32 blue = transColor[2];
            s32 blueShift = 8 - dstBlueWidth;
            this->srcAlphaShift = 0;
            this->dstAlphaShift = 0;
            this->keyReplacePixel = v1;
            v1 = v1 | (((s32)this->keyReplaceColor.g >> greenShift) << this->dstGreenShift);
            this->keyColor.b = (s32)blue >> blueShift;
            this->keyReplacePixel = v1;
            this->keyReplacePixel = v1 | (((s32)this->keyReplaceColor.b >> blueShift) << this->dstBlueShift);
            this->opaqueAlpha = dstPf->maskAlpha;
            return;
        }
        u32 dstAlphaWidth = dstPf->bitWidthMaskAlpha();
        if (dstAlphaWidth < srcAlphaWidth) {
            this->srcAlphaShift += srcAlphaWidth - dstAlphaWidth;
        }
        this->dstAlphaShift = dstPf->ctzMaskAlpha();
        if (srcAlphaWidth < dstAlphaWidth) {
            this->dstAlphaShift += dstAlphaWidth - srcAlphaWidth;
        }
    }
}

void GolImgFile::convertRow(u8* src, u8* dst, GolSurfaceFormat* dstPf) {
    GolSurfaceFormat* srcPf = &this->pixelFormat;
    if (srcPf->paletteMask != 0 && dstPf->paletteMask != 0) {
        if (srcPf->bitDepth == 4) {
            if (dstPf->bitDepth == srcPf->bitDepth) {
                if (this->unk5A4 != 0) {
                    remapRowIdx4Alt(src, dst);
                } else {
                    remapRowIdx4(src, dst);
                }
            } else if (dstPf->bitDepth == 8) {
                expandRowIdx4To8(src, dst);
            }
        } else {
            s32 match = 0;
            if (srcPf->bitDepth == 8) {
                match = dstPf->bitDepth == 8;
            }
            if (match) {
                remapRowIdx8(src, dst);
            }
        }
    } else if (srcPf->paletteMask != 0) {
        if (srcPf->bitDepth == 4) {
            switch ((u32)dstPf->bitDepth) {
                case 8:
                    convertRowIdx4To8(src, dst);
                    break;
                case 16:
                    convertRowIdx4To16(src, (u16*)dst);
                    break;
                case 24:
                    convertRowIdx4To24(src, dst);
                    break;
                case 32:
                    convertRowIdx4To32(src, (u32*)dst);
                    break;
            }
        } else {
            switch ((u32)dstPf->bitDepth) {
                case 8:
                    convertRowIdx8To8(src, dst);
                    break;
                case 16:
                    convertRowIdx8To16(src, (u16*)dst);
                    break;
                case 24:
                    convertRowIdx8To24(src, dst);
                    break;
                case 32:
                    convertRowIdx8To32(src, (u32*)dst);
                    break;
            }
        }
    } else {
        if (srcPf->maskIntensity != 0 || dstPf->paletteMask != 0) {
            __assert("", NULL, 0, NULL);
        } else {
            switch ((u32)dstPf->bitDepth) {
                case 8:
                    convertRowRgbTo8(src, dst);
                    break;
                case 16:
                    convertRowRgbTo16(src, (u16*)dst);
                    break;
                case 24:
                    convertRowRgbTo24(src, dst);
                    break;
                case 32:
                    convertRowRgbTo32(src, (u32*)dst);
                    break;
            }
        }
    }
}

void GolImgFile::convertRowRgbTo8(u8* src, u8* dst) {
    u32 pixel, red, green, blue;
    u8* end = dst + this->width;
    if (this->hasColorKey != 0) {
        while (dst < end) {
            u32 b3;
            pixel = *src;
            src += this->byteSteps & 1;
            pixel |= *src << 8;
            src += (this->byteSteps >> 1) & 1;
            pixel |= *src << 16;
            src += (this->byteSteps >> 2) & 1;
            b3 = *src;
            src += (this->byteSteps >> 3) & 1;
            pixel |= b3 << 24;
            GolSurfaceFormat* pf = &this->pixelFormat;
            red = pixel & pf->maskRed;
            green = pixel & pf->maskGreen;
            blue = pixel & pf->maskBlue;
            red >>= this->srcRedShift;
            green >>= this->srcGreenShift;
            blue >>= this->srcBlueShift;
            if (red == this->keyColor.r && green == this->keyColor.g && blue == this->keyColor.b) {
                *dst++ = this->keyReplacePixel;
            } else {
                pixel = red << this->dstRedShift;
                pixel |= green << this->dstGreenShift;
                pixel |= blue << this->dstBlueShift;
                pixel |= this->opaqueAlpha;
                *dst++ = pixel;
            }
        }
    } else {
        while (dst < end) {
            u32 b3;
            pixel = *src;
            src += this->byteSteps & 1;
            pixel |= *src << 8;
            src += (this->byteSteps >> 1) & 1;
            pixel |= *src << 16;
            src += (this->byteSteps >> 2) & 1;
            b3 = *src;
            src += (this->byteSteps >> 3) & 1;
            pixel |= b3 << 24;
            GolSurfaceFormat* pf = &this->pixelFormat;
            red = pixel & pf->maskRed;
            green = pixel & pf->maskGreen;
            blue = pixel & pf->maskBlue;
            u32 alpha = pixel & pf->maskAlpha;
            red >>= this->srcRedShift;
            green >>= this->srcGreenShift;
            blue >>= this->srcBlueShift;
            alpha >>= this->srcAlphaShift;
            pixel = red << this->dstRedShift;
            pixel |= green << this->dstGreenShift;
            pixel |= blue << this->dstBlueShift;
            pixel |= alpha << this->dstAlphaShift;
            *dst++ = pixel;
        }
    }
}

void GolImgFile::convertRowRgbTo16(u8* src, u16* dst) {
    u32 pixel, red, green, blue;
    u16* end = dst + this->width;
    if (this->hasColorKey != 0) {
        while (dst < end) {
            u32 b3;
            pixel = *src;
            src += this->byteSteps & 1;
            pixel |= *src << 8;
            src += (this->byteSteps >> 1) & 1;
            pixel |= *src << 16;
            src += (this->byteSteps >> 2) & 1;
            b3 = *src;
            src += (this->byteSteps >> 3) & 1;
            pixel |= b3 << 24;
            GolSurfaceFormat* pf = &this->pixelFormat;
            red = pixel & pf->maskRed;
            green = pixel & pf->maskGreen;
            blue = pixel & pf->maskBlue;
            red >>= this->srcRedShift;
            green >>= this->srcGreenShift;
            blue >>= this->srcBlueShift;
            if (red == this->keyColor.r && green == this->keyColor.g && blue == this->keyColor.b) {
                *dst = this->keyReplacePixel;
                dst++;
            } else {
                pixel = red << this->dstRedShift;
                pixel |= green << this->dstGreenShift;
                pixel |= blue << this->dstBlueShift;
                pixel |= this->opaqueAlpha;
                *dst = pixel;
                dst++;
            }
        }
    } else {
        while (dst < end) {
            u32 b3;
            pixel = *src;
            src += this->byteSteps & 1;
            pixel |= *src << 8;
            src += (this->byteSteps >> 1) & 1;
            pixel |= *src << 16;
            src += (this->byteSteps >> 2) & 1;
            b3 = *src;
            src += (this->byteSteps >> 3) & 1;
            pixel |= b3 << 24;
            GolSurfaceFormat* pf = &this->pixelFormat;
            red = pixel & pf->maskRed;
            green = pixel & pf->maskGreen;
            blue = pixel & pf->maskBlue;
            u32 alpha = pixel & pf->maskAlpha;
            red >>= this->srcRedShift;
            green >>= this->srcGreenShift;
            blue >>= this->srcBlueShift;
            alpha >>= this->srcAlphaShift;
            pixel = red << this->dstRedShift;
            pixel |= green << this->dstGreenShift;
            pixel |= blue << this->dstBlueShift;
            pixel |= alpha << this->dstAlphaShift;
            *dst = pixel;
            dst++;
        }
    }
}

void GolImgFile::convertRowRgbTo24(u8* src, u8* dst) {
    u32 pixel, red, green, blue;
    u32 i;
    if (this->hasColorKey != 0) {
        for (i = 0; i < this->width; i++) {
            u32 b3;
            pixel = *src;
            src += this->byteSteps & 1;
            pixel |= *src << 8;
            src += (this->byteSteps >> 1) & 1;
            pixel |= *src << 16;
            src += (this->byteSteps >> 2) & 1;
            b3 = *src;
            src += (this->byteSteps >> 3) & 1;
            pixel |= b3 << 24;
            GolSurfaceFormat* pf = &this->pixelFormat;
            red = pixel & pf->maskRed;
            green = pixel & pf->maskGreen;
            blue = pixel & pf->maskBlue;
            red >>= this->srcRedShift;
            green >>= this->srcGreenShift;
            blue >>= this->srcBlueShift;
            if (red == this->keyColor.r && green == this->keyColor.g && blue == this->keyColor.b) {
                *dst++ = this->keyReplacePixel >> 16;
                *dst++ = this->keyReplacePixel >> 8;
                *dst++ = this->keyReplacePixel;
            } else {
                pixel = red << this->dstRedShift;
                pixel |= green << this->dstGreenShift;
                pixel |= blue << this->dstBlueShift;
                pixel |= this->opaqueAlpha;
                *dst++ = pixel >> 16;
                *dst++ = pixel >> 8;
                *dst++ = pixel;
            }
        }
    } else {
        for (i = 0; i < this->width; i++) {
            u32 b3;
            pixel = *src;
            src += this->byteSteps & 1;
            pixel |= *src << 8;
            src += (this->byteSteps >> 1) & 1;
            pixel |= *src << 16;
            src += (this->byteSteps >> 2) & 1;
            b3 = *src;
            src += (this->byteSteps >> 3) & 1;
            pixel |= b3 << 24;
            GolSurfaceFormat* pf = &this->pixelFormat;
            red = pixel & pf->maskRed;
            green = pixel & pf->maskGreen;
            blue = pixel & pf->maskBlue;
            u32 alpha = pixel & pf->maskAlpha;
            red >>= this->srcRedShift;
            green >>= this->srcGreenShift;
            blue >>= this->srcBlueShift;
            alpha >>= this->srcAlphaShift;
            pixel = red << this->dstRedShift;
            pixel |= green << this->dstGreenShift;
            pixel |= blue << this->dstBlueShift;
            pixel |= alpha << this->dstAlphaShift;
            *dst++ = pixel >> 16;
            *dst++ = pixel >> 8;
            *dst++ = pixel;
        }
    }
}

void GolImgFile::convertRowRgbTo32(u8* src, u32* dst) {
    u32 pixel, red, green, blue;
    u32* end = dst + this->width;
    if (this->hasColorKey != 0) {
        while (dst < end) {
            u32 b3;
            pixel = *src;
            src += this->byteSteps & 1;
            pixel |= *src << 8;
            src += (this->byteSteps >> 1) & 1;
            pixel |= *src << 16;
            src += (this->byteSteps >> 2) & 1;
            b3 = *src;
            src += (this->byteSteps >> 3) & 1;
            pixel |= b3 << 24;
            GolSurfaceFormat* pf = &this->pixelFormat;
            red = pixel & pf->maskRed;
            green = pixel & pf->maskGreen;
            blue = pixel & pf->maskBlue;
            red >>= this->srcRedShift;
            green >>= this->srcGreenShift;
            blue >>= this->srcBlueShift;
            if (red == this->keyColor.r && green == this->keyColor.g && blue == this->keyColor.b) {
                *dst = this->keyReplacePixel;
                dst++;
            } else {
                pixel = red << this->dstRedShift;
                pixel |= green << this->dstGreenShift;
                pixel |= blue << this->dstBlueShift;
                pixel |= this->opaqueAlpha;
                *dst = pixel;
                dst++;
            }
        }
    } else {
        while (dst < end) {
            u32 b3;
            pixel = *src;
            src += this->byteSteps & 1;
            pixel |= *src << 8;
            src += (this->byteSteps >> 1) & 1;
            pixel |= *src << 16;
            src += (this->byteSteps >> 2) & 1;
            b3 = *src;
            src += (this->byteSteps >> 3) & 1;
            pixel |= b3 << 24;
            GolSurfaceFormat* pf = &this->pixelFormat;
            red = pixel & pf->maskRed;
            green = pixel & pf->maskGreen;
            blue = pixel & pf->maskBlue;
            u32 alpha = pixel & pf->maskAlpha;
            red >>= this->srcRedShift;
            green >>= this->srcGreenShift;
            blue >>= this->srcBlueShift;
            alpha >>= this->srcAlphaShift;
            pixel = red << this->dstRedShift;
            pixel |= green << this->dstGreenShift;
            pixel |= blue << this->dstBlueShift;
            pixel |= alpha << this->dstAlphaShift;
            *dst = pixel;
            dst++;
        }
    }
}

void GolImgFile::convertRowIdx4To8(u8* src, u8* dst) {
    ColorRGBA* e;
    s32 red, green, blue;
    u32 color;
    u8* end = dst + this->width;
    if (this->hasColorKey != 0) {
        while (dst + 1 < end) {
            e = &this->palette[*src >> 4];
            red = e->r >> this->srcRedShift;
            green = e->g >> this->srcGreenShift;
            blue = e->b >> this->srcBlueShift;
            if (red == this->keyColor.r && green == this->keyColor.g && blue == this->keyColor.b) {
                *dst++ = this->keyReplacePixel;
            } else {
                color = red << this->dstRedShift;
                color |= green << this->dstGreenShift;
                color |= blue << this->dstBlueShift;
                color |= this->opaqueAlpha;
                *dst++ = color;
            }
            e = &this->palette[*src++ & 0xf];
            red = e->r >> this->srcRedShift;
            green = e->g >> this->srcGreenShift;
            blue = e->b >> this->srcBlueShift;
            if (red == this->keyColor.r && green == this->keyColor.g && blue == this->keyColor.b) {
                *dst++ = this->keyReplacePixel;
            } else {
                color = red << this->dstRedShift;
                color |= green << this->dstGreenShift;
                color |= blue << this->dstBlueShift;
                color |= this->opaqueAlpha;
                *dst++ = color;
            }
        }
        if (dst < end) {
            e = &this->palette[*src >> 4];
            red = e->r >> this->srcRedShift;
            green = e->g >> this->srcGreenShift;
            blue = e->b >> this->srcBlueShift;
            if (red == this->keyColor.r && green == this->keyColor.g && blue == this->keyColor.b) {
                *dst = this->keyReplacePixel;
            } else {
                color = red << this->dstRedShift;
                color |= green << this->dstGreenShift;
                color |= blue << this->dstBlueShift;
                color |= this->opaqueAlpha;
                *dst = color;
            }
        }
    } else {
        while (dst + 1 < end) {
            e = &this->palette[*src >> 4];
            red = e->r >> this->srcRedShift;
            green = e->g >> this->srcGreenShift;
            blue = e->b >> this->srcBlueShift;
            color = red << this->dstRedShift;
            color |= green << this->dstGreenShift;
            color |= blue << this->dstBlueShift;
            *dst++ = color;
            e = &this->palette[*src++ & 0xf];
            red = e->r >> this->srcRedShift;
            green = e->g >> this->srcGreenShift;
            blue = e->b >> this->srcBlueShift;
            color = red << this->dstRedShift;
            color |= green << this->dstGreenShift;
            color |= blue << this->dstBlueShift;
            *dst++ = color;
        }
        if (dst < end) {
            e = &this->palette[*src >> 4];
            red = e->r >> this->srcRedShift;
            green = e->g >> this->srcGreenShift;
            blue = e->b >> this->srcBlueShift;
            color = red << this->dstRedShift;
            color |= green << this->dstGreenShift;
            color |= blue << this->dstBlueShift;
            *dst = color;
        }
    }
}

void GolImgFile::convertRowIdx4To16(u8* src, u16* dst) {
    ColorRGBA* e;
    s32 red, green, blue;
    u32 color;
    u16* end = dst + this->width;
    if (this->hasColorKey != 0) {
        while (dst + 1 < end) {
            e = &this->palette[*src >> 4];
            red = e->r >> this->srcRedShift;
            green = e->g >> this->srcGreenShift;
            blue = e->b >> this->srcBlueShift;
            if (red == this->keyColor.r && green == this->keyColor.g && blue == this->keyColor.b) {
                *dst++ = this->keyReplacePixel;
            } else {
                color = red << this->dstRedShift;
                color |= green << this->dstGreenShift;
                color |= blue << this->dstBlueShift;
                color |= this->opaqueAlpha;
                *dst++ = color;
            }
            e = &this->palette[*src++ & 0xf];
            red = e->r >> this->srcRedShift;
            green = e->g >> this->srcGreenShift;
            blue = e->b >> this->srcBlueShift;
            if (red == this->keyColor.r && green == this->keyColor.g && blue == this->keyColor.b) {
                *dst++ = this->keyReplacePixel;
            } else {
                color = red << this->dstRedShift;
                color |= green << this->dstGreenShift;
                color |= blue << this->dstBlueShift;
                color |= this->opaqueAlpha;
                *dst++ = color;
            }
        }
        if (dst < end) {
            e = &this->palette[*src >> 4];
            red = e->r >> this->srcRedShift;
            green = e->g >> this->srcGreenShift;
            blue = e->b >> this->srcBlueShift;
            if (red == this->keyColor.r && green == this->keyColor.g && blue == this->keyColor.b) {
                *dst = this->keyReplacePixel;
            } else {
                color = red << this->dstRedShift;
                color |= green << this->dstGreenShift;
                color |= blue << this->dstBlueShift;
                color |= this->opaqueAlpha;
                *dst = color;
            }
        }
    } else {
        while (dst + 1 < end) {
            e = &this->palette[*src >> 4];
            red = e->r >> this->srcRedShift;
            green = e->g >> this->srcGreenShift;
            blue = e->b >> this->srcBlueShift;
            color = red << this->dstRedShift;
            color |= green << this->dstGreenShift;
            color |= blue << this->dstBlueShift;
            *dst++ = color;
            e = &this->palette[*src++ & 0xf];
            red = e->r >> this->srcRedShift;
            green = e->g >> this->srcGreenShift;
            blue = e->b >> this->srcBlueShift;
            color = red << this->dstRedShift;
            color |= green << this->dstGreenShift;
            color |= blue << this->dstBlueShift;
            *dst++ = color;
        }
        if (dst < end) {
            e = &this->palette[*src >> 4];
            red = e->r >> this->srcRedShift;
            green = e->g >> this->srcGreenShift;
            blue = e->b >> this->srcBlueShift;
            color = red << this->dstRedShift;
            color |= green << this->dstGreenShift;
            color |= blue << this->dstBlueShift;
            *dst = color;
        }
    }
}

void GolImgFile::convertRowIdx4To24(u8* src, u8* dst) {
    ColorRGBA* e;
    s32 red, green, blue;
    u32 color;
    s32 i;
    if (this->hasColorKey != 0) {
        for (i = 0; i + 1 < this->width; i += 2) {
            e = &this->palette[*src >> 4];
            red = e->r >> this->srcRedShift;
            green = e->g >> this->srcGreenShift;
            blue = e->b >> this->srcBlueShift;
            if (red == this->keyColor.r && green == this->keyColor.g && blue == this->keyColor.b) {
                *dst++ = this->keyReplacePixel >> 16;
                *dst++ = this->keyReplacePixel >> 8;
                *dst++ = this->keyReplacePixel;
            } else {
                color = red << this->dstRedShift;
                color |= green << this->dstGreenShift;
                color |= blue << this->dstBlueShift;
                color |= this->opaqueAlpha;
                *dst++ = color >> 16;
                *dst++ = color >> 8;
                *dst++ = color;
            }
            e = &this->palette[*src++ & 0xf];
            red = e->r >> this->srcRedShift;
            green = e->g >> this->srcGreenShift;
            blue = e->b >> this->srcBlueShift;
            if (red == this->keyColor.r && green == this->keyColor.g && blue == this->keyColor.b) {
                *dst++ = this->keyReplacePixel >> 16;
                *dst++ = this->keyReplacePixel >> 8;
                *dst++ = this->keyReplacePixel;
            } else {
                color = red << this->dstRedShift;
                color |= green << this->dstGreenShift;
                color |= blue << this->dstBlueShift;
                color |= this->opaqueAlpha;
                *dst++ = color >> 16;
                *dst++ = color >> 8;
                *dst++ = color;
            }
        }
        if (i < this->width) {
            e = &this->palette[*src >> 4];
            red = e->r >> this->srcRedShift;
            green = e->g >> this->srcGreenShift;
            blue = e->b >> this->srcBlueShift;
            if (red == this->keyColor.r && green == this->keyColor.g && blue == this->keyColor.b) {
                *dst++ = this->keyReplacePixel >> 16;
                *dst++ = this->keyReplacePixel >> 8;
                *dst++ = this->keyReplacePixel;
            } else {
                color = red << this->dstRedShift;
                color |= green << this->dstGreenShift;
                color |= blue << this->dstBlueShift;
                color |= this->opaqueAlpha;
                *dst++ = color >> 16;
                *dst++ = color >> 8;
                *dst++ = color;
            }
        }
    } else {
        for (i = 0; i + 1 < this->width; i += 2) {
            e = &this->palette[*src >> 4];
            red = e->r >> this->srcRedShift;
            green = e->g >> this->srcGreenShift;
            blue = e->b >> this->srcBlueShift;
            color = red << this->dstRedShift;
            color |= green << this->dstGreenShift;
            color |= blue << this->dstBlueShift;
            *dst++ = color >> 16;
            *dst++ = color >> 8;
            *dst++ = color;
            e = &this->palette[*src++ & 0xf];
            red = e->r >> this->srcRedShift;
            green = e->g >> this->srcGreenShift;
            blue = e->b >> this->srcBlueShift;
            color = red << this->dstRedShift;
            color |= green << this->dstGreenShift;
            color |= blue << this->dstBlueShift;
            *dst++ = color >> 16;
            *dst++ = color >> 8;
            *dst++ = color;
        }
        if (i < this->width) {
            e = &this->palette[*src >> 4];
            red = e->r >> this->srcRedShift;
            green = e->g >> this->srcGreenShift;
            blue = e->b >> this->srcBlueShift;
            color = red << this->dstRedShift;
            color |= green << this->dstGreenShift;
            color |= blue << this->dstBlueShift;
            *dst++ = color >> 16;
            *dst++ = color >> 8;
            *dst++ = color;
        }
    }
}

void GolImgFile::convertRowIdx4To32(u8* src, u32* dst) {
    ColorRGBA* e;
    s32 red, green, blue;
    u32 color;
    u32* end = dst + this->width;
    if (this->hasColorKey != 0) {
        while (dst + 1 < end) {
            e = &this->palette[*src >> 4];
            red = e->r >> this->srcRedShift;
            green = e->g >> this->srcGreenShift;
            blue = e->b >> this->srcBlueShift;
            if (red == this->keyColor.r && green == this->keyColor.g && blue == this->keyColor.b) {
                *dst++ = this->keyReplacePixel;
            } else {
                color = red << this->dstRedShift;
                color |= green << this->dstGreenShift;
                color |= blue << this->dstBlueShift;
                color |= this->opaqueAlpha;
                *dst++ = color;
            }
            e = &this->palette[*src++ & 0xf];
            red = e->r >> this->srcRedShift;
            green = e->g >> this->srcGreenShift;
            blue = e->b >> this->srcBlueShift;
            if (red == this->keyColor.r && green == this->keyColor.g && blue == this->keyColor.b) {
                *dst++ = this->keyReplacePixel;
            } else {
                color = red << this->dstRedShift;
                color |= green << this->dstGreenShift;
                color |= blue << this->dstBlueShift;
                color |= this->opaqueAlpha;
                *dst++ = color;
            }
        }
        if (dst < end) {
            e = &this->palette[*src >> 4];
            red = e->r >> this->srcRedShift;
            green = e->g >> this->srcGreenShift;
            blue = e->b >> this->srcBlueShift;
            if (red == this->keyColor.r && green == this->keyColor.g && blue == this->keyColor.b) {
                *dst = this->keyReplacePixel;
            } else {
                color = red << this->dstRedShift;
                color |= green << this->dstGreenShift;
                color |= blue << this->dstBlueShift;
                color |= this->opaqueAlpha;
                *dst = color;
            }
        }
    } else {
        while (dst + 1 < end) {
            e = &this->palette[*src >> 4];
            red = e->r >> this->srcRedShift;
            green = e->g >> this->srcGreenShift;
            blue = e->b >> this->srcBlueShift;
            color = red << this->dstRedShift;
            color |= green << this->dstGreenShift;
            color |= blue << this->dstBlueShift;
            *dst++ = color;
            e = &this->palette[*src++ & 0xf];
            red = e->r >> this->srcRedShift;
            green = e->g >> this->srcGreenShift;
            blue = e->b >> this->srcBlueShift;
            color = red << this->dstRedShift;
            color |= green << this->dstGreenShift;
            color |= blue << this->dstBlueShift;
            *dst++ = color;
        }
        if (dst < end) {
            e = &this->palette[*src >> 4];
            red = e->r >> this->srcRedShift;
            green = e->g >> this->srcGreenShift;
            blue = e->b >> this->srcBlueShift;
            color = red << this->dstRedShift;
            color |= green << this->dstGreenShift;
            color |= blue << this->dstBlueShift;
            *dst = color;
        }
    }
}

void GolImgFile::remapRowIdx4Alt(u8* src, u8* dst) {
    u8* end = dst + ((u32)(this->width + 1) >> 1);
    if (dst < end) {
        do {
            u8 lo = this->indexMap[*src & 0xF];
            *dst = lo;
            u8 hi = this->indexMap[*src >> 4];
            *dst = lo | (hi << 4);
            dst++;
            src++;
        } while (dst < end);
    }
}

void GolImgFile::remapRowIdx4(u8* src, u8* dst) {
    u8* end = dst + ((u32)(this->width + 1) >> 1);
    if (dst < end) {
        do {
            u8 lo = this->indexMap[*src & 0xF];
            *dst = lo;
            u8 hi = this->indexMap[*src >> 4];
            *dst = lo | (hi << 4);
            dst++;
            src++;
        } while (dst < end);
    }
}

void GolImgFile::expandRowIdx4To8(u8* src, u8* dst) {
    u8* end = dst + this->width;
    u8* dst2 = dst + 1;
    while (dst2 < end) {
        *dst = this->indexMap[*src >> 4];
        *dst2 = this->indexMap[*src & 0xF];
        dst += 2;
        dst2 += 2;
        src++;
    }
    if (dst < end) {
        *dst = this->indexMap[*src & 0xF];
    }
}

void GolImgFile::remapRowIdx8(u8* src, u8* dst) {
    u8* end = dst + this->width;
    while (dst < end) {
        *dst = this->indexMap[*src];
        dst++;
        src++;
    }
}

void GolImgFile::convertRowIdx8To8(u8* src, u8* dst) {
    ColorRGBA* e;
    s32 red, green, blue;
    u32 color;
    u8* end = dst + this->width;
    if (this->hasColorKey != 0) {
        while (dst < end) {
            e = &this->palette[*src++];
            red = e->r >> this->srcRedShift;
            green = e->g >> this->srcGreenShift;
            blue = e->b >> this->srcBlueShift;
            if (red == this->keyColor.r && green == this->keyColor.g && blue == this->keyColor.b) {
                *dst++ = this->keyReplacePixel;
            } else {
                color = red << this->dstRedShift;
                color |= green << this->dstGreenShift;
                color |= blue << this->dstBlueShift;
                color |= this->opaqueAlpha;
                *dst++ = color;
            }
        }
    } else {
        while (dst < end) {
            e = &this->palette[*src++];
            red = e->r >> this->srcRedShift;
            green = e->g >> this->srcGreenShift;
            blue = e->b >> this->srcBlueShift;
            color = red << this->dstRedShift;
            color |= green << this->dstGreenShift;
            color |= blue << this->dstBlueShift;
            *dst++ = color;
        }
    }
}

void GolImgFile::convertRowIdx8To16(u8* src, u16* dst) {
    ColorRGBA* e;
    s32 red, green, blue;
    u32 color;
    u16* end = dst + this->width;
    if (this->hasColorKey != 0) {
        while (dst < end) {
            e = &this->palette[*src++];
            red = e->r >> this->srcRedShift;
            green = e->g >> this->srcGreenShift;
            blue = e->b >> this->srcBlueShift;
            if (red == this->keyColor.r && green == this->keyColor.g && blue == this->keyColor.b) {
                *dst++ = this->keyReplacePixel;
            } else {
                color = red << this->dstRedShift;
                color |= green << this->dstGreenShift;
                color |= blue << this->dstBlueShift;
                color |= this->opaqueAlpha;
                *dst++ = color;
            }
        }
    } else {
        while (dst < end) {
            e = &this->palette[*src++];
            red = e->r >> this->srcRedShift;
            green = e->g >> this->srcGreenShift;
            blue = e->b >> this->srcBlueShift;
            color = red << this->dstRedShift;
            color |= green << this->dstGreenShift;
            color |= blue << this->dstBlueShift;
            *dst++ = color;
        }
    }
}

void GolImgFile::convertRowIdx8To24(u8* src, u8* dst) {
    ColorRGBA* e;
    s32 red, green, blue;
    u32 color;
    u8* end = src + this->width;
    if (this->hasColorKey != 0) {
        while (src < end) {
            e = &this->palette[*src++];
            red = e->r >> this->srcRedShift;
            green = e->g >> this->srcGreenShift;
            blue = e->b >> this->srcBlueShift;
            if (red == this->keyColor.r && green == this->keyColor.g && blue == this->keyColor.b) {
                *dst++ = this->keyReplacePixel >> 16;
                *dst++ = this->keyReplacePixel >> 8;
                *dst++ = this->keyReplacePixel;
            } else {
                color = red << this->dstRedShift;
                color |= green << this->dstGreenShift;
                color |= blue << this->dstBlueShift;
                color |= this->opaqueAlpha;
                *dst++ = color >> 16;
                *dst++ = color >> 8;
                *dst++ = color;
            }
        }
    } else {
        while (src < end) {
            e = &this->palette[*src++];
            red = e->r >> this->srcRedShift;
            green = e->g >> this->srcGreenShift;
            blue = e->b >> this->srcBlueShift;
            color = red << this->dstRedShift;
            color |= green << this->dstGreenShift;
            color |= blue << this->dstBlueShift;
            *dst++ = color >> 16;
            *dst++ = color >> 8;
            *dst++ = color;
        }
    }
}

void GolImgFile::convertRowIdx8To32(u8* src, u32* dst) {
    ColorRGBA* e;
    s32 red, green, blue;
    u32 color;
    u32* end = dst + this->width;
    if (this->hasColorKey != 0) {
        while (dst < end) {
            e = &this->palette[*src++];
            red = e->r >> this->srcRedShift;
            green = e->g >> this->srcGreenShift;
            blue = e->b >> this->srcBlueShift;
            if (red == this->keyColor.r && green == this->keyColor.g && blue == this->keyColor.b) {
                *dst++ = this->keyReplacePixel;
            } else {
                color = red << this->dstRedShift;
                color |= green << this->dstGreenShift;
                color |= blue << this->dstBlueShift;
                color |= this->opaqueAlpha;
                *dst++ = color;
            }
        }
    } else {
        while (dst < end) {
            e = &this->palette[*src++];
            red = e->r >> this->srcRedShift;
            green = e->g >> this->srcGreenShift;
            blue = e->b >> this->srcBlueShift;
            color = red << this->dstRedShift;
            color |= green << this->dstGreenShift;
            color |= blue << this->dstBlueShift;
            *dst++ = color;
        }
    }
}

const char* GolImgFile::getExtension() {
    return ".img";
}

void GolImgFile::readToSurface(GolSurface*, s32, u8*) {
}

void GolImgFile::readToTiledSurface(TiledSurface*, s32, u8*) {
}

void GolImgFile::readHeader() {
}

void GolImgFile::readToBuffer(u8* dst) {
}

void GolImgFile::decodeToSurface(u8*, GolSurface*, s32, u8*) {
}

void GolImgFile::setImage(GolSurfaceFormat* pf, u32 width, u32 height, u32 arg4, u8* palette, s32 paletteCount) {
    if (this->file.state & STREAM_OPEN) {
        this->close();
    }
    this->pixelFormat = *pf;
    this->width = width;
    this->height = height;
    this->stride = arg4;
    this->unk5A4 = 0;
    this->remapBlack = 0;
    this->paletteCount = 1 << this->pixelFormat.bitDepth;
    if (palette != NULL && paletteCount != 0) {
        memcpy(this->palette, palette, paletteCount * 4);
    }
}

void GolImgFile::convertImage(u8* src, u8* dst, u32 dstWidth, u32 dstHeight, s32 dstStride, GolSurfaceFormat* dstPf, GolPaletteBase* palette, s32 flipVertical, u8* transColor) {
    u32 scaleX = 1;
    u32 scaleY = 1;
    if (this->height != dstHeight || this->width != dstWidth) {
        scaleY = dstHeight / this->height;
        scaleX = dstWidth / this->width;
    }
    if (dstHeight < this->height || dstWidth < this->width) {
        __assert("", NULL, 0, NULL);
    }
    setupConversion(dstPf, transColor);
    if (dstPf->paletteMask != 0 && palette != NULL) {
        mapPalette(palette, transColor);
    }
    s32 stride;
    if (flipVertical != 0) {
        stride = -dstStride;
        dst += (dstHeight - 1) * dstStride;
    } else {
        stride = dstStride;
    }
    u8* srcPtr = src;
    u32 row = 0;
    s32 skipScale = scaleX < 2;
    while (row < this->height) {
        convertRow(srcPtr, dst, dstPf);
        u32 copy;
        if (skipScale == 0) {
            scaleRow(dst, scaleX, dstWidth, dstPf->bitDepth);
        }
        copy = 1;
        if (copy < scaleY) {
            do {
                u8* next = dst + stride;
                memcpy(next, dst, stride);
                copy++;
                dst = next;
            } while (copy < scaleY);
        }
        dst += stride;
        row++;
        srcPtr += this->stride;
    }
}

void GolImgFile::convertImageHalf(u8* src, u8* dst, u32 dstWidth, u32 dstHeight, s32 dstStride, GolSurfaceFormat* dstPf, s32 unused, u8* transColor) {
    if ((this->height >> 1) != dstHeight || (this->width >> 1) != dstWidth) {
        __assert("", NULL, 0, NULL);
    }
    setupConversion(dstPf, transColor);
    u32 halfHeight = this->height >> 1;
    s32 srcStride2 = this->stride << 1;
    if (dstPf->paletteMask != 0) {
        for (u32 i = 0; i < halfHeight; i++) {
            downsampleRows8(src, src + this->stride, dst);
            src += srcStride2;
            dst += dstStride;
        }
    } else {
        for (u32 i = 0; i < halfHeight; i++) {
            downsampleRows16(src, src + this->stride, (u16*)dst);
            src += srcStride2;
            dst += dstStride;
        }
    }
}

void GolImgFile::scaleRow(u8* buf, s32 scaleX, s32 dstWidth, s32 bitDepth) {
    s32 i;
    s32 j;
    switch (bitDepth) {
        case 4: {
            u8 pixel;
            u8* out = buf + ((u32)dstWidth >> 1) - 1;
            s32 n = 1;
            u8* src = buf + (this->width >> 1) - 1;
            for (i = this->width - 1; i >= 0; i--) {
                if (i & 1) {
                    pixel = *src >> 4;
                } else {
                    pixel = *src & 0xF;
                    src--;
                }
                for (j = scaleX; j > 0; j--) {
                    if (n & 1) {
                        *out |= pixel;
                    } else {
                        *out = pixel << 4;
                        out--;
                    }
                    n++;
                }
            }
            break;
        }
        case 8: {
            u8* out = buf + dstWidth - 1;
            u8* src = buf + this->width - 1;
            for (i = this->width; i > 0; i--) {
                for (j = scaleX; j > 0; j--) {
                    *out = *src;
                    out--;
                }
                src--;
            }
            break;
        }
        case 15:
        case 16: {
            u8* out = buf + dstWidth * 2 - 2;
            u8* src = buf + this->width * 2 - 2;
            for (i = this->width; i > 0; i--) {
                for (j = scaleX; j > 0; j--) {
                    *(u16*)out = *(u16*)src;
                    out -= 2;
                }
                src -= 2;
            }
            break;
        }
        case 24: {
            u8* out = buf + dstWidth * 3 - 3;
            u8* src = buf + this->width * 3 - 3;
            for (i = this->width; i > 0; i--) {
                for (j = scaleX; j > 0; j--) {
                    out[0] = src[0];
                    out[1] = src[1];
                    out[2] = src[2];
                    out -= 3;
                }
                src -= 3;
            }
            break;
        }
        case 32: {
            u8* out = buf + dstWidth * 4 - 4;
            u8* src = buf + this->width * 4 - 4;
            for (i = this->width; i > 0; i--) {
                for (j = scaleX; j > 0; j--) {
                    *(u32*)out = *(u32*)src;
                    out -= 4;
                }
                src -= 4;
            }
            break;
        }
    }
}

void GolImgFile::downsampleRows16(u8* src1, u8* src2, u16* dst) {
    u32 pixels[4];
    u32 red, green, blue;
    u32 sumRed, sumGreen, sumBlue, sumAlpha;
    u32 i;
    u16* end = dst + (this->width >> 1);
    if (this->hasColorKey != 0) {
        while (dst < end) {
            u32 byte;
            pixels[0] = *src1;
            src1 += this->byteSteps & 1;
            byte = *src1;
            pixels[0] |= byte << 8;
            src1 += (this->byteSteps >> 1) & 1;
            byte = *src1;
            pixels[0] |= byte << 16;
            src1 += (this->byteSteps >> 2) & 1;
            byte = *src1;
            pixels[0] |= byte << 24;
            src1 += (this->byteSteps >> 3) & 1;
            pixels[1] = *src1;
            src1 += this->byteSteps & 1;
            byte = *src1;
            pixels[1] |= byte << 8;
            src1 += (this->byteSteps >> 1) & 1;
            byte = *src1;
            pixels[1] |= byte << 16;
            src1 += (this->byteSteps >> 2) & 1;
            byte = *src1;
            pixels[1] |= byte << 24;
            src1 += (this->byteSteps >> 3) & 1;
            pixels[2] = *src2;
            src2 += this->byteSteps & 1;
            byte = *src2;
            pixels[2] |= byte << 8;
            src2 += (this->byteSteps >> 1) & 1;
            byte = *src2;
            pixels[2] |= byte << 16;
            src2 += (this->byteSteps >> 2) & 1;
            byte = *src2;
            pixels[2] |= byte << 24;
            src2 += (this->byteSteps >> 3) & 1;
            pixels[3] = *src2;
            src2 += this->byteSteps & 1;
            byte = *src2;
            pixels[3] |= byte << 8;
            src2 += (this->byteSteps >> 1) & 1;
            byte = *src2;
            pixels[3] |= byte << 16;
            src2 += (this->byteSteps >> 2) & 1;
            byte = *src2;
            pixels[3] |= byte << 24;
            src2 += (this->byteSteps >> 3) & 1;
            sumRed = 0;
            sumGreen = 0;
            sumBlue = 0;
            for (i = 0; i < 4; i++) {
                GolSurfaceFormat* pf = &this->pixelFormat;
                u32 maskRed = pf->maskRed;
                red = pixels[i] & maskRed;
                green = pixels[i] & pf->maskGreen;
                blue = pixels[i] & pf->maskBlue;
                red >>= this->srcRedShift;
                green >>= this->srcGreenShift;
                blue >>= this->srcBlueShift;
                if (red == this->keyColor.r && green == this->keyColor.g && blue == this->keyColor.b) {
                    break;
                }
                sumRed += red;
                sumGreen += green;
                sumBlue += blue;
            }
            if (i < 4) {
                *dst = this->keyReplacePixel;
            } else {
                pixels[0] = (sumRed >>= 2) << this->dstRedShift;
                pixels[0] |= (sumGreen >>= 2) << this->dstGreenShift;
                pixels[0] |= (sumBlue >>= 2) << this->dstBlueShift;
                pixels[0] |= this->opaqueAlpha;
                *dst = pixels[0];
            }
            dst++;
        }
    } else {
        while (dst < end) {
            u32 byte;
            pixels[0] = *src1;
            src1 += this->byteSteps & 1;
            byte = *src1;
            pixels[0] |= byte << 8;
            src1 += (this->byteSteps >> 1) & 1;
            byte = *src1;
            pixels[0] |= byte << 16;
            src1 += (this->byteSteps >> 2) & 1;
            byte = *src1;
            pixels[0] |= byte << 24;
            src1 += (this->byteSteps >> 3) & 1;
            pixels[1] = *src1;
            src1 += this->byteSteps & 1;
            byte = *src1;
            pixels[1] |= byte << 8;
            src1 += (this->byteSteps >> 1) & 1;
            byte = *src1;
            pixels[1] |= byte << 16;
            src1 += (this->byteSteps >> 2) & 1;
            byte = *src1;
            pixels[1] |= byte << 24;
            src1 += (this->byteSteps >> 3) & 1;
            pixels[2] = *src2;
            src2 += this->byteSteps & 1;
            byte = *src2;
            pixels[2] |= byte << 8;
            src2 += (this->byteSteps >> 1) & 1;
            byte = *src2;
            pixels[2] |= byte << 16;
            src2 += (this->byteSteps >> 2) & 1;
            byte = *src2;
            pixels[2] |= byte << 24;
            src2 += (this->byteSteps >> 3) & 1;
            pixels[3] = *src2;
            src2 += this->byteSteps & 1;
            byte = *src2;
            pixels[3] |= byte << 8;
            src2 += (this->byteSteps >> 1) & 1;
            byte = *src2;
            pixels[3] |= byte << 16;
            src2 += (this->byteSteps >> 2) & 1;
            byte = *src2;
            pixels[3] |= byte << 24;
            src2 += (this->byteSteps >> 3) & 1;
            sumRed = 0;
            sumGreen = 0;
            sumBlue = 0;
            sumAlpha = 0;
            for (i = 0; i < 4; i++) {
                GolSurfaceFormat* pf = &this->pixelFormat;
                red = pixels[i] & pf->maskRed;
                green = pixels[i] & pf->maskGreen;
                blue = pixels[i] & pf->maskBlue;
                u32 alpha = pixels[i] & pf->maskAlpha;
                red >>= this->srcRedShift;
                green >>= this->srcGreenShift;
                blue >>= this->srcBlueShift;
                alpha >>= this->srcAlphaShift;
                sumRed += red;
                sumGreen += green;
                sumBlue += blue;
                sumAlpha += alpha;
            }
            pixels[0] = (sumRed >>= 2) << this->dstRedShift;
            pixels[0] |= (sumGreen >>= 2) << this->dstGreenShift;
            pixels[0] |= (sumBlue >>= 2) << this->dstBlueShift;
            pixels[0] |= (sumAlpha >>= 2) << this->dstAlphaShift;
            *dst = pixels[0];
            dst++;
        }
    }
}

void GolImgFile::downsampleRows8(u8* src1, u8* src2, u8* dst) {
    s32 pixels[4];
    u8* end = dst + (this->width >> 1);
    while (dst < end) {
        dst++;
        src1 += 2;
        src2 += 2;
        pixels[0] = src1[-2];
        pixels[1] = src1[-1];
        if (pixels[1] == pixels[0]) {
            dst[-1] = pixels[1];
        } else {
            pixels[2] = src2[-2];
            if (pixels[2] == pixels[0] || pixels[2] == pixels[1]) {
                dst[-1] = pixels[2];
            } else {
                dst[-1] = src2[-1];
            }
        }
    }
}
