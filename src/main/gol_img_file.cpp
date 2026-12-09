#include "common.h"
#include "types/gol_img_file.h"
#include "types/gol_surface.h"
#include "src/main/gol_img_file.h"
#include "src/main/pak_note_name.h"

INCLUDE_RODATA("src/main/gol_img_file", D_80001620);

INCLUDE_RODATA("src/main/gol_img_file", D_80001628);

void GolImgFile::mapPalette(GolPaletteBase* dstPalette, u8* transColor) {
    s32 transparent = -1;
    u32 count = 1 << this->pixelFormat.bitDepth;
    u32 i;
    if (transColor != NULL) {
        for (i = 0; i < count; i++) {
            if (transColor[0] == this->palette[i].r && transColor[1] == this->palette[i].g && transColor[2] == this->palette[i].b) {
                transparent = i;
                if (this->unk94 != 0) {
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
    this->unk8 = dstPalette->getCount();
    if (this->unk8 < count) {
        count = this->unk8;
    }
    if (this->unk8 == available && transColor == NULL) {
        for (i = 0; i < count; i++) {
            this->unk4A4[i] = i;
        }
        dstPalette->setEntries(this->palette, 0, count);
    } else {
        if (this->unkC == NULL) {
            this->unkC = new ColorRGBA[this->unk8];
            if (this->unkC == NULL) {
                __assert(D_80001628, NULL, 0, NULL);
            }
        }
        u32 first = dstPalette->getFirstFree();
        this->unk0 = first;
        if (first != 0) {
            dstPalette->getEntries((u8*)this->unkC, 0, first);
        }
        this->unk4 = this->unk8 - available - first;
        if (this->unk4 != 0 && available < this->unk8) {
            dstPalette->getEntries((u8*)(this->unkC + (first + available)), first + available, this->unk4);
        }
        if (transparent >= 0) {
            this->unk4A4[transparent] = findOrAddColor(&this->palette[transparent]);
            for (i = 0; i < count; i++) {
                if (i != transparent) {
                    this->unk4A4[i] = findOrAddColor(&this->palette[i]);
                }
            }
        } else if (this->unk5A8 != 0) {
            for (i = 0; i < count; i++) {
                if (this->palette[i].r == 0 && this->palette[i].g == 0 && this->palette[i].b == 0) {
                    gImgBlackColor.a = this->palette[i].a;
                    this->unk4A4[i] = findOrAddColor(&gImgBlackColor);
                } else {
                    this->unk4A4[i] = findOrAddColor(&this->palette[i]);
                }
            }
        } else {
            for (i = 0; i < count; i++) {
                this->unk4A4[i] = findOrAddColor(&this->palette[i]);
            }
        }
        dstPalette->setEntries(this->unkC + first, first, this->unk0 - first);
        delete[] this->unkC;
        this->unkC = NULL;
    }
}

s32 GolImgFile::findOrAddColor(ColorRGBA* color) {
    u32 i = 0;
    for (; i < this->unk0; i++) {
        if (color->r == this->unkC[i].r && color->g == this->unkC[i].g && color->b == this->unkC[i].b) {
            return i;
        }
    }
    for (i = this->unk8 - this->unk4; i < this->unk8; i++) {
        if (color->r == this->unkC[i].r && color->g == this->unkC[i].g && color->b == this->unkC[i].b) {
            return i;
        }
    }
    s32 idx;
    if ((this->unk0 + this->unk4) >= this->unk8) {
        s32 minDist = 0x7FFFFFFF;
        s32 dist;
        i = 0;
        idx = 0;
        for (; i < this->unk8; i++) {
            dist = (this->unkC[i].r - color->r) * (this->unkC[i].r - color->r) + (this->unkC[i].g - color->g) * (this->unkC[i].g - color->g) + (this->unkC[i].b - color->b) * (this->unkC[i].b - color->b);
            if (dist < minDist) {
                idx = i;
                minDist = dist;
            }
        }
        return idx;
    }
    idx = this->unk0;
    this->unkC[idx].r = color->r;
    this->unkC[idx].g = color->g;
    this->unkC[idx].b = color->b;
    this->unkC[idx].a = color->a;
    this->unk0 = this->unk0 + 1;
    return idx;
}

void GolImgFile::setupConversion(GolSurfaceFormat* dstPf, u8* transColor) {
    this->unk94 = 0;
    if (dstPf->paletteMask != 0) {
        if (transColor != NULL) {
            this->unk94 = 1;
        }
    } else {
        switch (this->pixelFormat.bitDepth) {
            case 4:
                this->unk6C = 0x80;
                break;
            case 8:
                this->unk6C = 0x88;
                break;
            case 16:
                this->unk6C = 0x99;
                break;
            case 24:
                this->unk6C = 0xBB;
                break;
            case 32:
                this->unk6C = 0xFF;
                break;
            default:
                __assert(D_80001628, NULL, 0, NULL);
                break;
        }
        GolSurfaceFormat* srcPf = &this->pixelFormat;
        u32 srcRedWidth = 8;
        u32 srcGreenWidth, srcBlueWidth, srcAlphaWidth;
        if (srcPf->paletteMask != 0) {
            srcGreenWidth = 8;
            srcBlueWidth = 8;
            srcAlphaWidth = 0;
            this->unk74 = 0;
            this->unk78 = 0;
            this->unk7C = 0;
            this->unk80 = 0;
        } else {
            this->unk74 = srcPf->ctzMaskRed();
            srcRedWidth = srcPf->bitWidthMaskRed();
            this->unk78 = srcPf->ctzMaskGreen();
            srcGreenWidth = srcPf->bitWidthMaskGreen();
            this->unk7C = srcPf->ctzMaskBlue();
            srcBlueWidth = srcPf->bitWidthMaskBlue();
            this->unk80 = srcPf->ctzMaskAlpha();
            srcAlphaWidth = srcPf->bitWidthMaskAlpha();
        }
        u32 dstRedWidth = dstPf->bitWidthMaskRed();
        if (dstRedWidth < srcRedWidth) {
            this->unk74 += srcRedWidth - dstRedWidth;
        }
        this->unk84 = dstPf->ctzMaskRed();
        if (srcRedWidth < dstRedWidth) {
            this->unk84 += dstRedWidth - srcRedWidth;
        }
        u32 dstBlueWidth;
        u32 dstGreenWidth = dstPf->bitWidthMaskGreen();
        if (dstGreenWidth < srcGreenWidth) {
            this->unk78 += srcGreenWidth - dstGreenWidth;
        }
        this->unk88 = dstPf->ctzMaskGreen();
        if (srcGreenWidth < dstGreenWidth) {
            this->unk88 += dstGreenWidth - srcGreenWidth;
        }
        dstBlueWidth = dstPf->bitWidthMaskBlue();
        if (dstBlueWidth < srcBlueWidth) {
            this->unk7C += srcBlueWidth - dstBlueWidth;
        }
        this->unk8C = dstPf->ctzMaskBlue();
        if (srcBlueWidth < dstBlueWidth) {
            this->unk8C += dstBlueWidth - srcBlueWidth;
        }
        if (transColor != NULL) {
            s32 redShift = 8 - dstRedWidth;
            s32 greenShift = 8 - dstGreenWidth;
            this->unk94 = 1;
            this->unk98 = (s32)transColor[0] >> redShift;
            this->unk99 = (s32)transColor[1] >> greenShift;
            s32 v1 = ((s32)this->keyReplaceColor.r >> redShift) << this->unk84;
            s32 blue = transColor[2];
            s32 blueShift = 8 - dstBlueWidth;
            this->unk80 = 0;
            this->unk90 = 0;
            this->unkA0 = v1;
            v1 = v1 | (((s32)this->keyReplaceColor.g >> greenShift) << this->unk88);
            this->unk9A = (s32)blue >> blueShift;
            this->unkA0 = v1;
            this->unkA0 = v1 | (((s32)this->keyReplaceColor.b >> blueShift) << this->unk8C);
            this->unk70 = dstPf->maskAlpha;
            return;
        }
        u32 dstAlphaWidth = dstPf->bitWidthMaskAlpha();
        if (dstAlphaWidth < srcAlphaWidth) {
            this->unk80 += srcAlphaWidth - dstAlphaWidth;
        }
        this->unk90 = dstPf->ctzMaskAlpha();
        if (srcAlphaWidth < dstAlphaWidth) {
            this->unk90 += dstAlphaWidth - srcAlphaWidth;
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
        if (srcPf->unk10 != 0 || dstPf->paletteMask != 0) {
            __assert(D_80001628, NULL, 0, NULL);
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
    if (this->unk94 != 0) {
        while (dst < end) {
            u32 b3;
            pixel = *src;
            src += this->unk6C & 1;
            pixel |= *src << 8;
            src += (this->unk6C >> 1) & 1;
            pixel |= *src << 16;
            src += (this->unk6C >> 2) & 1;
            b3 = *src;
            src += (this->unk6C >> 3) & 1;
            pixel |= b3 << 24;
            GolSurfaceFormat* pf = &this->pixelFormat;
            red = pixel & pf->maskRed;
            green = pixel & pf->maskGreen;
            blue = pixel & pf->maskBlue;
            red >>= this->unk74;
            green >>= this->unk78;
            blue >>= this->unk7C;
            if (red == this->unk98 && green == this->unk99 && blue == this->unk9A) {
                *dst++ = this->unkA0;
            } else {
                pixel = red << this->unk84;
                pixel |= green << this->unk88;
                pixel |= blue << this->unk8C;
                pixel |= this->unk70;
                *dst++ = pixel;
            }
        }
    } else {
        while (dst < end) {
            u32 b3;
            pixel = *src;
            src += this->unk6C & 1;
            pixel |= *src << 8;
            src += (this->unk6C >> 1) & 1;
            pixel |= *src << 16;
            src += (this->unk6C >> 2) & 1;
            b3 = *src;
            src += (this->unk6C >> 3) & 1;
            pixel |= b3 << 24;
            GolSurfaceFormat* pf = &this->pixelFormat;
            red = pixel & pf->maskRed;
            green = pixel & pf->maskGreen;
            blue = pixel & pf->maskBlue;
            u32 alpha = pixel & pf->maskAlpha;
            red >>= this->unk74;
            green >>= this->unk78;
            blue >>= this->unk7C;
            alpha >>= this->unk80;
            pixel = red << this->unk84;
            pixel |= green << this->unk88;
            pixel |= blue << this->unk8C;
            pixel |= alpha << this->unk90;
            *dst++ = pixel;
        }
    }
}

void GolImgFile::convertRowRgbTo16(u8* src, u16* dst) {
    u32 pixel, red, green, blue;
    u16* end = dst + this->width;
    if (this->unk94 != 0) {
        while (dst < end) {
            u32 b3;
            pixel = *src;
            src += this->unk6C & 1;
            pixel |= *src << 8;
            src += (this->unk6C >> 1) & 1;
            pixel |= *src << 16;
            src += (this->unk6C >> 2) & 1;
            b3 = *src;
            src += (this->unk6C >> 3) & 1;
            pixel |= b3 << 24;
            GolSurfaceFormat* pf = &this->pixelFormat;
            red = pixel & pf->maskRed;
            green = pixel & pf->maskGreen;
            blue = pixel & pf->maskBlue;
            red >>= this->unk74;
            green >>= this->unk78;
            blue >>= this->unk7C;
            if (red == this->unk98 && green == this->unk99 && blue == this->unk9A) {
                *dst = this->unkA0;
                dst++;
            } else {
                pixel = red << this->unk84;
                pixel |= green << this->unk88;
                pixel |= blue << this->unk8C;
                pixel |= this->unk70;
                *dst = pixel;
                dst++;
            }
        }
    } else {
        while (dst < end) {
            u32 b3;
            pixel = *src;
            src += this->unk6C & 1;
            pixel |= *src << 8;
            src += (this->unk6C >> 1) & 1;
            pixel |= *src << 16;
            src += (this->unk6C >> 2) & 1;
            b3 = *src;
            src += (this->unk6C >> 3) & 1;
            pixel |= b3 << 24;
            GolSurfaceFormat* pf = &this->pixelFormat;
            red = pixel & pf->maskRed;
            green = pixel & pf->maskGreen;
            blue = pixel & pf->maskBlue;
            u32 alpha = pixel & pf->maskAlpha;
            red >>= this->unk74;
            green >>= this->unk78;
            blue >>= this->unk7C;
            alpha >>= this->unk80;
            pixel = red << this->unk84;
            pixel |= green << this->unk88;
            pixel |= blue << this->unk8C;
            pixel |= alpha << this->unk90;
            *dst = pixel;
            dst++;
        }
    }
}

void GolImgFile::convertRowRgbTo24(u8* src, u8* dst) {
    u32 pixel, red, green, blue;
    u32 i;
    if (this->unk94 != 0) {
        for (i = 0; i < this->width; i++) {
            u32 b3;
            pixel = *src;
            src += this->unk6C & 1;
            pixel |= *src << 8;
            src += (this->unk6C >> 1) & 1;
            pixel |= *src << 16;
            src += (this->unk6C >> 2) & 1;
            b3 = *src;
            src += (this->unk6C >> 3) & 1;
            pixel |= b3 << 24;
            GolSurfaceFormat* pf = &this->pixelFormat;
            red = pixel & pf->maskRed;
            green = pixel & pf->maskGreen;
            blue = pixel & pf->maskBlue;
            red >>= this->unk74;
            green >>= this->unk78;
            blue >>= this->unk7C;
            if (red == this->unk98 && green == this->unk99 && blue == this->unk9A) {
                *dst++ = this->unkA0 >> 16;
                *dst++ = this->unkA0 >> 8;
                *dst++ = this->unkA0;
            } else {
                pixel = red << this->unk84;
                pixel |= green << this->unk88;
                pixel |= blue << this->unk8C;
                pixel |= this->unk70;
                *dst++ = pixel >> 16;
                *dst++ = pixel >> 8;
                *dst++ = pixel;
            }
        }
    } else {
        for (i = 0; i < this->width; i++) {
            u32 b3;
            pixel = *src;
            src += this->unk6C & 1;
            pixel |= *src << 8;
            src += (this->unk6C >> 1) & 1;
            pixel |= *src << 16;
            src += (this->unk6C >> 2) & 1;
            b3 = *src;
            src += (this->unk6C >> 3) & 1;
            pixel |= b3 << 24;
            GolSurfaceFormat* pf = &this->pixelFormat;
            red = pixel & pf->maskRed;
            green = pixel & pf->maskGreen;
            blue = pixel & pf->maskBlue;
            u32 alpha = pixel & pf->maskAlpha;
            red >>= this->unk74;
            green >>= this->unk78;
            blue >>= this->unk7C;
            alpha >>= this->unk80;
            pixel = red << this->unk84;
            pixel |= green << this->unk88;
            pixel |= blue << this->unk8C;
            pixel |= alpha << this->unk90;
            *dst++ = pixel >> 16;
            *dst++ = pixel >> 8;
            *dst++ = pixel;
        }
    }
}

void GolImgFile::convertRowRgbTo32(u8* src, u32* dst) {
    u32 pixel, red, green, blue;
    u32* end = dst + this->width;
    if (this->unk94 != 0) {
        while (dst < end) {
            u32 b3;
            pixel = *src;
            src += this->unk6C & 1;
            pixel |= *src << 8;
            src += (this->unk6C >> 1) & 1;
            pixel |= *src << 16;
            src += (this->unk6C >> 2) & 1;
            b3 = *src;
            src += (this->unk6C >> 3) & 1;
            pixel |= b3 << 24;
            GolSurfaceFormat* pf = &this->pixelFormat;
            red = pixel & pf->maskRed;
            green = pixel & pf->maskGreen;
            blue = pixel & pf->maskBlue;
            red >>= this->unk74;
            green >>= this->unk78;
            blue >>= this->unk7C;
            if (red == this->unk98 && green == this->unk99 && blue == this->unk9A) {
                *dst = this->unkA0;
                dst++;
            } else {
                pixel = red << this->unk84;
                pixel |= green << this->unk88;
                pixel |= blue << this->unk8C;
                pixel |= this->unk70;
                *dst = pixel;
                dst++;
            }
        }
    } else {
        while (dst < end) {
            u32 b3;
            pixel = *src;
            src += this->unk6C & 1;
            pixel |= *src << 8;
            src += (this->unk6C >> 1) & 1;
            pixel |= *src << 16;
            src += (this->unk6C >> 2) & 1;
            b3 = *src;
            src += (this->unk6C >> 3) & 1;
            pixel |= b3 << 24;
            GolSurfaceFormat* pf = &this->pixelFormat;
            red = pixel & pf->maskRed;
            green = pixel & pf->maskGreen;
            blue = pixel & pf->maskBlue;
            u32 alpha = pixel & pf->maskAlpha;
            red >>= this->unk74;
            green >>= this->unk78;
            blue >>= this->unk7C;
            alpha >>= this->unk80;
            pixel = red << this->unk84;
            pixel |= green << this->unk88;
            pixel |= blue << this->unk8C;
            pixel |= alpha << this->unk90;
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
    if (this->unk94 != 0) {
        while (dst + 1 < end) {
            e = &this->palette[*src >> 4];
            red = e->r >> this->unk74;
            green = e->g >> this->unk78;
            blue = e->b >> this->unk7C;
            if (red == this->unk98 && green == this->unk99 && blue == this->unk9A) {
                *dst++ = this->unkA0;
            } else {
                color = red << this->unk84;
                color |= green << this->unk88;
                color |= blue << this->unk8C;
                color |= this->unk70;
                *dst++ = color;
            }
            e = &this->palette[*src++ & 0xf];
            red = e->r >> this->unk74;
            green = e->g >> this->unk78;
            blue = e->b >> this->unk7C;
            if (red == this->unk98 && green == this->unk99 && blue == this->unk9A) {
                *dst++ = this->unkA0;
            } else {
                color = red << this->unk84;
                color |= green << this->unk88;
                color |= blue << this->unk8C;
                color |= this->unk70;
                *dst++ = color;
            }
        }
        if (dst < end) {
            e = &this->palette[*src >> 4];
            red = e->r >> this->unk74;
            green = e->g >> this->unk78;
            blue = e->b >> this->unk7C;
            if (red == this->unk98 && green == this->unk99 && blue == this->unk9A) {
                *dst = this->unkA0;
            } else {
                color = red << this->unk84;
                color |= green << this->unk88;
                color |= blue << this->unk8C;
                color |= this->unk70;
                *dst = color;
            }
        }
    } else {
        while (dst + 1 < end) {
            e = &this->palette[*src >> 4];
            red = e->r >> this->unk74;
            green = e->g >> this->unk78;
            blue = e->b >> this->unk7C;
            color = red << this->unk84;
            color |= green << this->unk88;
            color |= blue << this->unk8C;
            *dst++ = color;
            e = &this->palette[*src++ & 0xf];
            red = e->r >> this->unk74;
            green = e->g >> this->unk78;
            blue = e->b >> this->unk7C;
            color = red << this->unk84;
            color |= green << this->unk88;
            color |= blue << this->unk8C;
            *dst++ = color;
        }
        if (dst < end) {
            e = &this->palette[*src >> 4];
            red = e->r >> this->unk74;
            green = e->g >> this->unk78;
            blue = e->b >> this->unk7C;
            color = red << this->unk84;
            color |= green << this->unk88;
            color |= blue << this->unk8C;
            *dst = color;
        }
    }
}

void GolImgFile::convertRowIdx4To16(u8* src, u16* dst) {
    ColorRGBA* e;
    s32 red, green, blue;
    u32 color;
    u16* end = dst + this->width;
    if (this->unk94 != 0) {
        while (dst + 1 < end) {
            e = &this->palette[*src >> 4];
            red = e->r >> this->unk74;
            green = e->g >> this->unk78;
            blue = e->b >> this->unk7C;
            if (red == this->unk98 && green == this->unk99 && blue == this->unk9A) {
                *dst++ = this->unkA0;
            } else {
                color = red << this->unk84;
                color |= green << this->unk88;
                color |= blue << this->unk8C;
                color |= this->unk70;
                *dst++ = color;
            }
            e = &this->palette[*src++ & 0xf];
            red = e->r >> this->unk74;
            green = e->g >> this->unk78;
            blue = e->b >> this->unk7C;
            if (red == this->unk98 && green == this->unk99 && blue == this->unk9A) {
                *dst++ = this->unkA0;
            } else {
                color = red << this->unk84;
                color |= green << this->unk88;
                color |= blue << this->unk8C;
                color |= this->unk70;
                *dst++ = color;
            }
        }
        if (dst < end) {
            e = &this->palette[*src >> 4];
            red = e->r >> this->unk74;
            green = e->g >> this->unk78;
            blue = e->b >> this->unk7C;
            if (red == this->unk98 && green == this->unk99 && blue == this->unk9A) {
                *dst = this->unkA0;
            } else {
                color = red << this->unk84;
                color |= green << this->unk88;
                color |= blue << this->unk8C;
                color |= this->unk70;
                *dst = color;
            }
        }
    } else {
        while (dst + 1 < end) {
            e = &this->palette[*src >> 4];
            red = e->r >> this->unk74;
            green = e->g >> this->unk78;
            blue = e->b >> this->unk7C;
            color = red << this->unk84;
            color |= green << this->unk88;
            color |= blue << this->unk8C;
            *dst++ = color;
            e = &this->palette[*src++ & 0xf];
            red = e->r >> this->unk74;
            green = e->g >> this->unk78;
            blue = e->b >> this->unk7C;
            color = red << this->unk84;
            color |= green << this->unk88;
            color |= blue << this->unk8C;
            *dst++ = color;
        }
        if (dst < end) {
            e = &this->palette[*src >> 4];
            red = e->r >> this->unk74;
            green = e->g >> this->unk78;
            blue = e->b >> this->unk7C;
            color = red << this->unk84;
            color |= green << this->unk88;
            color |= blue << this->unk8C;
            *dst = color;
        }
    }
}

void GolImgFile::convertRowIdx4To24(u8* src, u8* dst) {
    ColorRGBA* e;
    s32 red, green, blue;
    u32 color;
    s32 i;
    if (this->unk94 != 0) {
        for (i = 0; i + 1 < this->width; i += 2) {
            e = &this->palette[*src >> 4];
            red = e->r >> this->unk74;
            green = e->g >> this->unk78;
            blue = e->b >> this->unk7C;
            if (red == this->unk98 && green == this->unk99 && blue == this->unk9A) {
                *dst++ = this->unkA0 >> 16;
                *dst++ = this->unkA0 >> 8;
                *dst++ = this->unkA0;
            } else {
                color = red << this->unk84;
                color |= green << this->unk88;
                color |= blue << this->unk8C;
                color |= this->unk70;
                *dst++ = color >> 16;
                *dst++ = color >> 8;
                *dst++ = color;
            }
            e = &this->palette[*src++ & 0xf];
            red = e->r >> this->unk74;
            green = e->g >> this->unk78;
            blue = e->b >> this->unk7C;
            if (red == this->unk98 && green == this->unk99 && blue == this->unk9A) {
                *dst++ = this->unkA0 >> 16;
                *dst++ = this->unkA0 >> 8;
                *dst++ = this->unkA0;
            } else {
                color = red << this->unk84;
                color |= green << this->unk88;
                color |= blue << this->unk8C;
                color |= this->unk70;
                *dst++ = color >> 16;
                *dst++ = color >> 8;
                *dst++ = color;
            }
        }
        if (i < this->width) {
            e = &this->palette[*src >> 4];
            red = e->r >> this->unk74;
            green = e->g >> this->unk78;
            blue = e->b >> this->unk7C;
            if (red == this->unk98 && green == this->unk99 && blue == this->unk9A) {
                *dst++ = this->unkA0 >> 16;
                *dst++ = this->unkA0 >> 8;
                *dst++ = this->unkA0;
            } else {
                color = red << this->unk84;
                color |= green << this->unk88;
                color |= blue << this->unk8C;
                color |= this->unk70;
                *dst++ = color >> 16;
                *dst++ = color >> 8;
                *dst++ = color;
            }
        }
    } else {
        for (i = 0; i + 1 < this->width; i += 2) {
            e = &this->palette[*src >> 4];
            red = e->r >> this->unk74;
            green = e->g >> this->unk78;
            blue = e->b >> this->unk7C;
            color = red << this->unk84;
            color |= green << this->unk88;
            color |= blue << this->unk8C;
            *dst++ = color >> 16;
            *dst++ = color >> 8;
            *dst++ = color;
            e = &this->palette[*src++ & 0xf];
            red = e->r >> this->unk74;
            green = e->g >> this->unk78;
            blue = e->b >> this->unk7C;
            color = red << this->unk84;
            color |= green << this->unk88;
            color |= blue << this->unk8C;
            *dst++ = color >> 16;
            *dst++ = color >> 8;
            *dst++ = color;
        }
        if (i < this->width) {
            e = &this->palette[*src >> 4];
            red = e->r >> this->unk74;
            green = e->g >> this->unk78;
            blue = e->b >> this->unk7C;
            color = red << this->unk84;
            color |= green << this->unk88;
            color |= blue << this->unk8C;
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
    if (this->unk94 != 0) {
        while (dst + 1 < end) {
            e = &this->palette[*src >> 4];
            red = e->r >> this->unk74;
            green = e->g >> this->unk78;
            blue = e->b >> this->unk7C;
            if (red == this->unk98 && green == this->unk99 && blue == this->unk9A) {
                *dst++ = this->unkA0;
            } else {
                color = red << this->unk84;
                color |= green << this->unk88;
                color |= blue << this->unk8C;
                color |= this->unk70;
                *dst++ = color;
            }
            e = &this->palette[*src++ & 0xf];
            red = e->r >> this->unk74;
            green = e->g >> this->unk78;
            blue = e->b >> this->unk7C;
            if (red == this->unk98 && green == this->unk99 && blue == this->unk9A) {
                *dst++ = this->unkA0;
            } else {
                color = red << this->unk84;
                color |= green << this->unk88;
                color |= blue << this->unk8C;
                color |= this->unk70;
                *dst++ = color;
            }
        }
        if (dst < end) {
            e = &this->palette[*src >> 4];
            red = e->r >> this->unk74;
            green = e->g >> this->unk78;
            blue = e->b >> this->unk7C;
            if (red == this->unk98 && green == this->unk99 && blue == this->unk9A) {
                *dst = this->unkA0;
            } else {
                color = red << this->unk84;
                color |= green << this->unk88;
                color |= blue << this->unk8C;
                color |= this->unk70;
                *dst = color;
            }
        }
    } else {
        while (dst + 1 < end) {
            e = &this->palette[*src >> 4];
            red = e->r >> this->unk74;
            green = e->g >> this->unk78;
            blue = e->b >> this->unk7C;
            color = red << this->unk84;
            color |= green << this->unk88;
            color |= blue << this->unk8C;
            *dst++ = color;
            e = &this->palette[*src++ & 0xf];
            red = e->r >> this->unk74;
            green = e->g >> this->unk78;
            blue = e->b >> this->unk7C;
            color = red << this->unk84;
            color |= green << this->unk88;
            color |= blue << this->unk8C;
            *dst++ = color;
        }
        if (dst < end) {
            e = &this->palette[*src >> 4];
            red = e->r >> this->unk74;
            green = e->g >> this->unk78;
            blue = e->b >> this->unk7C;
            color = red << this->unk84;
            color |= green << this->unk88;
            color |= blue << this->unk8C;
            *dst = color;
        }
    }
}

void GolImgFile::convertRowIdx8To24(u8* src, u8* dst) {
    ColorRGBA* e;
    s32 red, green, blue;
    u32 color;
    u8* end = src + this->width;
    if (this->unk94 != 0) {
        while (src < end) {
            e = &this->palette[*src++];
            red = e->r >> this->unk74;
            green = e->g >> this->unk78;
            blue = e->b >> this->unk7C;
            if (red == this->unk98 && green == this->unk99 && blue == this->unk9A) {
                *dst++ = this->unkA0 >> 16;
                *dst++ = this->unkA0 >> 8;
                *dst++ = this->unkA0;
            } else {
                color = red << this->unk84;
                color |= green << this->unk88;
                color |= blue << this->unk8C;
                color |= this->unk70;
                *dst++ = color >> 16;
                *dst++ = color >> 8;
                *dst++ = color;
            }
        }
    } else {
        while (src < end) {
            e = &this->palette[*src++];
            red = e->r >> this->unk74;
            green = e->g >> this->unk78;
            blue = e->b >> this->unk7C;
            color = red << this->unk84;
            color |= green << this->unk88;
            color |= blue << this->unk8C;
            *dst++ = color >> 16;
            *dst++ = color >> 8;
            *dst++ = color;
        }
    }
}

INCLUDE_RODATA("src/main/gol_img_file", D_800016A4);

#ifdef NON_MATCHING
// differs: jump-table load sequence and the scaling loops (paperboy-n64 draft)
void GolImgFile::scaleRow(u8* buf, s32 scaleX, s32 dstWidth, s32 bitDepth) {
    s32 srcWidth, count;
    u8 *src, *out;
    switch (bitDepth) {
        case 4: {
            s32 halfDst = (u32)dstWidth >> 1;
            out = buf + halfDst - 1;
            srcWidth = this->width;
            s32 halfSrc = (u32)srcWidth >> 1;
            src = buf + halfSrc - 1;
            s32 t0 = 1;
            src = buf + ((u32)srcWidth >> t0) - 1;
            srcWidth -= 1;
            if (srcWidth < 0)
                break;
            do {
                u8 pixel;
                s32 odd = srcWidth & 1;
                if (odd != 0) {
                    pixel = *src >> 4;
                } else {
                    pixel = *src & 0xF;
                    src--;
                }
                count = scaleX;
                if (count > 0) {
                    u8 hi = pixel << 4;
                    do {
                        if (t0 & 1) {
                            u8 val = *out;
                            *out = val | pixel;
                        } else {
                            *out = hi;
                            out--;
                        }
                        count--;
                        t0++;
                    } while (count > 0);
                }
                srcWidth--;
            } while (srcWidth >= 0);
            break;
        }
        case 8: {
            out = buf + dstWidth - 1;
            srcWidth = this->width;
            src = buf + srcWidth - 1;
            if (srcWidth <= 0)
                break;
            do {
                count = scaleX;
                if (count > 0) {
                    do {
                        *out = *src;
                        count--;
                        out--;
                    } while (count > 0);
                }
                srcWidth--;
                src--;
            } while (srcWidth > 0);
            break;
        }
        case 15:
        case 16: {
            out = buf + (dstWidth << 1) - 2;
            srcWidth = this->width;
            src = buf + (srcWidth << 1) - 2;
            if (srcWidth <= 0)
                break;
            do {
                count = scaleX;
                if (count > 0) {
                    do {
                        *(u16*)out = *(u16*)src;
                        count--;
                        out -= 2;
                    } while (count > 0);
                }
                srcWidth--;
                src -= 2;
            } while (srcWidth > 0);
            break;
        }
        case 24: {
            s32 dstBytes = (dstWidth << 1) + dstWidth;
            u8* t0p = buf + dstBytes - 3;
            srcWidth = this->width;
            s32 srcBytes = (srcWidth << 1) + srcWidth;
            u8* t1p = buf + srcBytes - 3;
            if (srcWidth <= 0)
                break;
            src = buf + srcBytes - 1;
            do {
                count = scaleX;
                if (count > 0) {
                    out = t0p + 2;
                    do {
                        *t0p = *t1p;
                        out[-1] = src[-1];
                        *out = *src;
                        count--;
                        t0p -= 3;
                        out -= 3;
                    } while (count > 0);
                }
                src -= 3;
                srcWidth--;
                t1p -= 3;
            } while (srcWidth > 0);
            break;
        }
        case 32: {
            out = buf + (dstWidth << 2) - 4;
            srcWidth = this->width;
            src = buf + (srcWidth << 2) - 4;
            if (srcWidth <= 0)
                break;
            do {
                count = scaleX;
                if (count > 0) {
                    do {
                        *(s32*)out = *(s32*)src;
                        count--;
                        out -= 4;
                    } while (count > 0);
                }
                srcWidth--;
                src -= 4;
            } while (srcWidth > 0);
            break;
        }
    }
}
#else
INCLUDE_ASM("src/main/gol_img_file", scaleRow__10GolImgFilePUclll);
#endif

void GolImgFile::downsampleRows16(u8* src1, u8* src2, u16* dst) {
    u32 pixels[4];
    u32 red, green, blue;
    u32 sumRed, sumGreen, sumBlue, sumAlpha;
    u32 i;
    u16* end = dst + (this->width >> 1);
    if (this->unk94 != 0) {
        while (dst < end) {
            u32 byte;
            pixels[0] = *src1;
            src1 += this->unk6C & 1;
            byte = *src1;
            pixels[0] |= byte << 8;
            src1 += (this->unk6C >> 1) & 1;
            byte = *src1;
            pixels[0] |= byte << 16;
            src1 += (this->unk6C >> 2) & 1;
            byte = *src1;
            pixels[0] |= byte << 24;
            src1 += (this->unk6C >> 3) & 1;
            pixels[1] = *src1;
            src1 += this->unk6C & 1;
            byte = *src1;
            pixels[1] |= byte << 8;
            src1 += (this->unk6C >> 1) & 1;
            byte = *src1;
            pixels[1] |= byte << 16;
            src1 += (this->unk6C >> 2) & 1;
            byte = *src1;
            pixels[1] |= byte << 24;
            src1 += (this->unk6C >> 3) & 1;
            pixels[2] = *src2;
            src2 += this->unk6C & 1;
            byte = *src2;
            pixels[2] |= byte << 8;
            src2 += (this->unk6C >> 1) & 1;
            byte = *src2;
            pixels[2] |= byte << 16;
            src2 += (this->unk6C >> 2) & 1;
            byte = *src2;
            pixels[2] |= byte << 24;
            src2 += (this->unk6C >> 3) & 1;
            pixels[3] = *src2;
            src2 += this->unk6C & 1;
            byte = *src2;
            pixels[3] |= byte << 8;
            src2 += (this->unk6C >> 1) & 1;
            byte = *src2;
            pixels[3] |= byte << 16;
            src2 += (this->unk6C >> 2) & 1;
            byte = *src2;
            pixels[3] |= byte << 24;
            src2 += (this->unk6C >> 3) & 1;
            sumRed = 0;
            sumGreen = 0;
            sumBlue = 0;
            for (i = 0; i < 4; i++) {
                GolSurfaceFormat* pf = &this->pixelFormat;
                u32 maskRed = pf->maskRed;
                red = pixels[i] & maskRed;
                green = pixels[i] & pf->maskGreen;
                blue = pixels[i] & pf->maskBlue;
                red >>= this->unk74;
                green >>= this->unk78;
                blue >>= this->unk7C;
                if (red == this->unk98 && green == this->unk99 && blue == this->unk9A) {
                    break;
                }
                sumRed += red;
                sumGreen += green;
                sumBlue += blue;
            }
            if (i < 4) {
                *dst = this->unkA0;
            } else {
                pixels[0] = (sumRed >>= 2) << this->unk84;
                pixels[0] |= (sumGreen >>= 2) << this->unk88;
                pixels[0] |= (sumBlue >>= 2) << this->unk8C;
                pixels[0] |= this->unk70;
                *dst = pixels[0];
            }
            dst++;
        }
    } else {
        while (dst < end) {
            u32 byte;
            pixels[0] = *src1;
            src1 += this->unk6C & 1;
            byte = *src1;
            pixels[0] |= byte << 8;
            src1 += (this->unk6C >> 1) & 1;
            byte = *src1;
            pixels[0] |= byte << 16;
            src1 += (this->unk6C >> 2) & 1;
            byte = *src1;
            pixels[0] |= byte << 24;
            src1 += (this->unk6C >> 3) & 1;
            pixels[1] = *src1;
            src1 += this->unk6C & 1;
            byte = *src1;
            pixels[1] |= byte << 8;
            src1 += (this->unk6C >> 1) & 1;
            byte = *src1;
            pixels[1] |= byte << 16;
            src1 += (this->unk6C >> 2) & 1;
            byte = *src1;
            pixels[1] |= byte << 24;
            src1 += (this->unk6C >> 3) & 1;
            pixels[2] = *src2;
            src2 += this->unk6C & 1;
            byte = *src2;
            pixels[2] |= byte << 8;
            src2 += (this->unk6C >> 1) & 1;
            byte = *src2;
            pixels[2] |= byte << 16;
            src2 += (this->unk6C >> 2) & 1;
            byte = *src2;
            pixels[2] |= byte << 24;
            src2 += (this->unk6C >> 3) & 1;
            pixels[3] = *src2;
            src2 += this->unk6C & 1;
            byte = *src2;
            pixels[3] |= byte << 8;
            src2 += (this->unk6C >> 1) & 1;
            byte = *src2;
            pixels[3] |= byte << 16;
            src2 += (this->unk6C >> 2) & 1;
            byte = *src2;
            pixels[3] |= byte << 24;
            src2 += (this->unk6C >> 3) & 1;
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
                red >>= this->unk74;
                green >>= this->unk78;
                blue >>= this->unk7C;
                alpha >>= this->unk80;
                sumRed += red;
                sumGreen += green;
                sumBlue += blue;
                sumAlpha += alpha;
            }
            pixels[0] = (sumRed >>= 2) << this->unk84;
            pixels[0] |= (sumGreen >>= 2) << this->unk88;
            pixels[0] |= (sumBlue >>= 2) << this->unk8C;
            pixels[0] |= (sumAlpha >>= 2) << this->unk90;
            *dst = pixels[0];
            dst++;
        }
    }
}

#ifdef NON_MATCHING
// differs: branch layout and register use in the pixel-pair loop (paperboy-n64 draft)
void GolImgFile::downsampleRows8(u8* src1, u8* src2, u8* dst) {
    s32 pixels[4];
    u32 halfWidth = this->width >> 1;
    u8* end = dst + halfWidth;
    u8* counter = dst;
    if (dst < end) {
        src2--;
        src1--;
        dst--;
        do {
            dst++;
            src1 += 2;
            pixels[0] = src1[-1];
            counter++;
            pixels[1] = src1[0];
            src2 += 2;
            if (pixels[1] == pixels[0]) {
                *dst = (u8)pixels[1];
            } else {
                pixels[2] = src2[-1];
                if (pixels[2] == pixels[0] || pixels[2] == pixels[1]) {
                    *dst = (u8)pixels[2];
                } else {
                    *dst = src2[0];
                }
            }
        } while (counter < end);
    }
}
#else
INCLUDE_ASM("src/main/gol_img_file", downsampleRows8__10GolImgFilePUcN21);
#endif

void GolImgFile::convertImageHalf(u8* src, u8* dst, u32 dstWidth, u32 dstHeight, s32 dstStride, GolSurfaceFormat* dstPf, s32 unused, u8* transColor) {
    if ((this->height >> 1) != dstHeight || (this->width >> 1) != dstWidth) {
        __assert(D_80001628, NULL, 0, NULL);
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

void GolImgFile::convertImage(u8* src, u8* dst, u32 dstWidth, u32 dstHeight, s32 dstStride, GolSurfaceFormat* dstPf, GolPaletteBase* palette, s32 flipVertical, u8* transColor) {
    u32 scaleX = 1;
    u32 scaleY = 1;
    if (this->height != dstHeight || this->width != dstWidth) {
        scaleY = dstHeight / this->height;
        scaleX = dstWidth / this->width;
    }
    if (dstHeight < this->height || dstWidth < this->width) {
        __assert(D_80001628, NULL, 0, NULL);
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

void GolImgFile::setImage(GolSurfaceFormat* pf, u32 width, u32 height, u32 arg4, u8* palette, s32 paletteCount) {
    if (this->file.state & 1) {
        this->close();
    }
    this->pixelFormat = *pf;
    this->width = width;
    this->height = height;
    this->stride = arg4;
    this->unk5A4 = 0;
    this->unk5A8 = 0;
    this->paletteCount = 1 << this->pixelFormat.bitDepth;
    if (palette != NULL && paletteCount != 0) {
        memcpy(this->palette, palette, paletteCount * 4);
    }
}

void GolImgFile::decodeToSurface(u8*, GolSurface*, s32, u8*) {
}

void GolImgFile::readToBuffer(u8* dst) {
}

void GolImgFile::readHeader() {
}

void GolImgFile::readToTiledSurface(TiledSurface*, s32, u8*) {
}

void GolImgFile::readToSurface(GolSurface*, s32, u8*) {
}

const char* GolImgFile::getExtension() {
    return D_800016A4;
}

void GolImgFile::convertRowIdx8To32(u8* src, u32* dst) {
    ColorRGBA* e;
    s32 red, green, blue;
    u32 color;
    u32* end = dst + this->width;
    if (this->unk94 != 0) {
        while (dst < end) {
            e = &this->palette[*src++];
            red = e->r >> this->unk74;
            green = e->g >> this->unk78;
            blue = e->b >> this->unk7C;
            if (red == this->unk98 && green == this->unk99 && blue == this->unk9A) {
                *dst++ = this->unkA0;
            } else {
                color = red << this->unk84;
                color |= green << this->unk88;
                color |= blue << this->unk8C;
                color |= this->unk70;
                *dst++ = color;
            }
        }
    } else {
        while (dst < end) {
            e = &this->palette[*src++];
            red = e->r >> this->unk74;
            green = e->g >> this->unk78;
            blue = e->b >> this->unk7C;
            color = red << this->unk84;
            color |= green << this->unk88;
            color |= blue << this->unk8C;
            *dst++ = color;
        }
    }
}

void GolImgFile::convertRowIdx8To16(u8* src, u16* dst) {
    ColorRGBA* e;
    s32 red, green, blue;
    u32 color;
    u16* end = dst + this->width;
    if (this->unk94 != 0) {
        while (dst < end) {
            e = &this->palette[*src++];
            red = e->r >> this->unk74;
            green = e->g >> this->unk78;
            blue = e->b >> this->unk7C;
            if (red == this->unk98 && green == this->unk99 && blue == this->unk9A) {
                *dst++ = this->unkA0;
            } else {
                color = red << this->unk84;
                color |= green << this->unk88;
                color |= blue << this->unk8C;
                color |= this->unk70;
                *dst++ = color;
            }
        }
    } else {
        while (dst < end) {
            e = &this->palette[*src++];
            red = e->r >> this->unk74;
            green = e->g >> this->unk78;
            blue = e->b >> this->unk7C;
            color = red << this->unk84;
            color |= green << this->unk88;
            color |= blue << this->unk8C;
            *dst++ = color;
        }
    }
}

void GolImgFile::convertRowIdx8To8(u8* src, u8* dst) {
    ColorRGBA* e;
    s32 red, green, blue;
    u32 color;
    u8* end = dst + this->width;
    if (this->unk94 != 0) {
        while (dst < end) {
            e = &this->palette[*src++];
            red = e->r >> this->unk74;
            green = e->g >> this->unk78;
            blue = e->b >> this->unk7C;
            if (red == this->unk98 && green == this->unk99 && blue == this->unk9A) {
                *dst++ = this->unkA0;
            } else {
                color = red << this->unk84;
                color |= green << this->unk88;
                color |= blue << this->unk8C;
                color |= this->unk70;
                *dst++ = color;
            }
        }
    } else {
        while (dst < end) {
            e = &this->palette[*src++];
            red = e->r >> this->unk74;
            green = e->g >> this->unk78;
            blue = e->b >> this->unk7C;
            color = red << this->unk84;
            color |= green << this->unk88;
            color |= blue << this->unk8C;
            *dst++ = color;
        }
    }
}

void GolImgFile::remapRowIdx8(u8* src, u8* dst) {
    u8* end = dst + this->width;
    while (dst < end) {
        *dst = this->unk4A4[*src];
        dst++;
        src++;
    }
}

void GolImgFile::expandRowIdx4To8(u8* src, u8* dst) {
    u8* end = dst + this->width;
    u8* dst2 = dst + 1;
    while (dst2 < end) {
        *dst = this->unk4A4[*src >> 4];
        *dst2 = this->unk4A4[*src & 0xF];
        dst += 2;
        dst2 += 2;
        src++;
    }
    if (dst < end) {
        *dst = this->unk4A4[*src & 0xF];
    }
}

void GolImgFile::remapRowIdx4(u8* src, u8* dst) {
    u8* end = dst + ((u32)(this->width + 1) >> 1);
    if (dst < end) {
        do {
            u8 lo = this->unk4A4[*src & 0xF];
            *dst = lo;
            u8 hi = this->unk4A4[*src >> 4];
            *dst = lo | (hi << 4);
            dst++;
            src++;
        } while (dst < end);
    }
}

void GolImgFile::remapRowIdx4Alt(u8* src, u8* dst) {
    u8* end = dst + ((u32)(this->width + 1) >> 1);
    if (dst < end) {
        do {
            u8 lo = this->unk4A4[*src & 0xF];
            *dst = lo;
            u8 hi = this->unk4A4[*src >> 4];
            *dst = lo | (hi << 4);
            dst++;
            src++;
        } while (dst < end);
    }
}

void GolImgFile::close() {
    file.close();
    if (unkC != NULL) {
        delete[] unkC;
        unkC = NULL;
    }
}

void GolImgFile::open(const char* filename) {
    char buf[0x100];
    s32 err = file.open(filename, 2, 0x2000);
    if (err != 0) {
        strcpy(buf, GolStream::errorMessage(err));
        strcat(buf, D_80001620);
        strcat(buf, filename);
        __assert(D_80001628, NULL, 0, NULL);
    }
    GolSurfaceFormat* pf = &pixelFormat;
    pf->maskRed = 0;
    pf->maskGreen = 0;
    pf->maskBlue = 0;
    pf->maskAlpha = 0;
    pf->unk10 = 0;
    pf->paletteMask = 0;
    unk5A4 = 0;
    unk5A8 = 0;
    readHeader();
}

GolImgFile::~GolImgFile() {
    close();
}

GolImgFile::GolImgFile() {
    this->width = 0;
    this->height = 0;
    this->stride = 0;
    unk94 = 0;
    this->paletteCount = 0;
    unk98 = 0;
    unk99 = 0;
    unk9A = 0;
    unk9B = 0;
    unk70 = 0;
    unk64 = 0;
    keyReplaceColor.r = 0;
    keyReplaceColor.g = 0;
    keyReplaceColor.b = 0;
    keyReplaceColor.a = 0;
    unkA0 = 0;
    unk5A4 = 0;
    unk5A8 = 0;
    unk0 = 0;
    unk4 = 0;
    unk8 = 0;
    unkC = NULL;
}

void GolImgFile::disableBlackRemap() {
    this->unk5A8 = 0;
}

void GolImgFile::enableBlackRemap() {
    this->unk5A8 = 1;
}

void GolImgFile::func_8001E960() {
    this->unk5A4 = 0;
}

void GolImgFile::func_8001E968() {
    this->unk5A4 = 1;
}

s32 GolImgFile::getImageSize() {
    return this->stride * this->height;
}

void GolImgFile::setColorKey(u8* src) {
    memcpy(&this->keyReplaceColor, src, 4);
}

void GolImgFile::setPalette(u8* src) {
    memcpy(this->palette, src, 0x400);
}

u8* GolImgFile::getPalette() {
    return (u8*)this->palette;
}

u16 GolImgFile::getPaletteMask() {
    return this->pixelFormat.paletteMask;
}

u32 GolImgFile::getIntensityMask() {
    return this->pixelFormat.unk10;
}

u32 GolImgFile::getAlphaMask() {
    return this->pixelFormat.maskAlpha;
}

u32 GolImgFile::getBlueMask() {
    return this->pixelFormat.maskBlue;
}

u32 GolImgFile::getGreenMask() {
    return this->pixelFormat.maskGreen;
}

u32 GolImgFile::getRedMask() {
    return this->pixelFormat.maskRed;
}

s32 GolImgFile::getPaletteBits() {
    return this->pixelFormat.bitWidthPaletteMask();
}

s32 GolImgFile::getIntensityBits() {
    return this->pixelFormat.bitWidthUnk10();
}

s32 GolImgFile::getAlphaBits() {
    return this->pixelFormat.bitWidthMaskAlpha();
}

s32 GolImgFile::getBlueBits() {
    return this->pixelFormat.bitWidthMaskBlue();
}

s32 GolImgFile::getGreenBits() {
    return this->pixelFormat.bitWidthMaskGreen();
}

s32 GolImgFile::getRedBits() {
    return this->pixelFormat.bitWidthMaskRed();
}

s32 GolImgFile::hasIntensity() {
    return this->pixelFormat.unk10 != 0;
}

s32 GolImgFile::hasAlpha() {
    return this->pixelFormat.maskAlpha != 0;
}

s32 GolImgFile::isPaletted() {
    return this->pixelFormat.paletteMask != 0;
}

u16 GolImgFile::getBitDepth() {
    return this->pixelFormat.bitDepth;
}

void GolImgFile::getFormat(GolSurfaceFormat* out) {
    *out = this->pixelFormat;
}

s32 GolImgFile::getHeight() {
    return this->height;
}

s32 GolImgFile::getStride() {
    return this->stride;
}

s32 GolImgFile::getWidth() {
    return this->width;
}

s32 GolImgFile::isOpen() {
    return this->file.state & 1;
}
