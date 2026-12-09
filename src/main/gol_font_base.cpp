#include "common.h"
#include "PR/os_libc.h"
#include "types/gol_font_base.h"
#include "types/gol_string.h"
#include "types/gol_texture.h"
#include "types/render/gol_render_device.h"
#include "src/main/gol_font_base.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

INCLUDE_RODATA("src/main/gol_font_base", D_800014F0);

INCLUDE_RODATA("src/main/gol_font_base", D_80001530);

void GolFontBase::build(const char* arg1, GolRenderDevice* arg2) {
    GolSurfaceFormat fmt;

    GolImgFile* ctx;
    if (this->flags & 0x10) {
        ctx = &gTgaReader;
    } else {
        ctx = &gBmpReader;
    }

    ctx->open(arg1);

    this->height = ctx->height;

    gFontTexture.flags = this->flags;
    gFontTexturePtr = &gFontTexture;

    if (this->flags & 0x20) {
        gFontTexture.colorKey = this->colorKey;
        gFontTexture.colorKey.a = 0;
        gFontTexture.flags |= 0x800;
    }

    gFontTexturePtr->loadImage(arg2, ctx);

    fmt = gFontTexturePtr->hdr;

    ctx->close();

    measureGlyphs(arg1);
    packStrips(arg2, &fmt);

    this->createStrips(arg2, &fmt);

    blitGlyphs();
    qsort(this->glyphs, this->glyphCount, 0xC, Font_CompareGlyphs);

    gFontTexturePtr->flags = 0;
    gFontTexturePtr->destroy();
}

#ifdef NON_MATCHING
// differs: register allocation and the branch layout around the first assert (paperboy-n64 draft)
void GolFontBase::measureGlyphs(const char* arg1) {
    char buf[256];
    u8* addr;
    s32 pitch;
    u32 i = 1;

    s32* glyphBuf = new s32[this->height];
    if (glyphBuf == NULL) {
        __assert(D_80001530, NULL, 0, NULL);
    }
    gFontTexturePtr->lock(&addr, &pitch, 1);
    readReferenceColumn(glyphBuf, addr, pitch);
    s32 r = countSeparatorColumns(glyphBuf, addr, pitch, 0);
    this->spaceWidth = r;
    this->glyphs[0].x = 0;
    this->glyphs[0].width = this->spaceWidth;
    s32 x = r + 1;
    for (; i < this->glyphCount; i++) {
        if (i != 1) {
            x += countSeparatorColumns(glyphBuf, addr, pitch, x);
        }
        this->glyphs[i].x = x;
        this->glyphs[i].width = countGlyphColumns(glyphBuf, addr, pitch, x);
        if (this->glyphs[i].width == 0) {
            sprintf(buf, "Incomplete font image: %s\nmissing character %x\n", arg1, this->glyphs[i].charCode);
            __assert(D_80001530, NULL, 0, NULL);
        }
        x += this->glyphs[i].width;
    }
    gFontTexturePtr->unlock();
    delete[] glyphBuf;
}
#else
INCLUDE_ASM("src/main/gol_font_base", measureGlyphs__11GolFontBasePCc);
#endif

#ifdef NON_MATCHING
// differs: the 8-bit loop keeps its y < h entry test and y = 0 (the ROM folds both)
s32 GolFontBase::isSeparatorColumn(s32* ref, u8* addr, s32 pitch, s32 lowNibble) {
    u32 y;
    u32 bpp = gFontTexturePtr->hdr.bitDepth;

    if (bpp == 4) {
        if (lowNibble) {
            for (y = 0; y < this->height; y++) {
                if ((*addr & 0xF) != ref[y]) {
                    return 0;
                }
                addr += pitch;
            }
        } else {
            for (y = 0; y < this->height; y++) {
                if ((*addr >> 4) != ref[y]) {
                    return 0;
                }
                addr += pitch;
            }
        }
        return 1;
    }

    u32 bytes = bpp >> 3;
    for (y = 0; y < this->height; y++) {
        u32 shift = 0;
        for (u32 b = 0; b < bytes; b++) {
            if (addr[b] != (((u32)ref[y] >> shift) & 0xFF)) {
                return 0;
            }
            shift += 8;
        }
        addr += pitch;
    }
    return 1;
}
#else
INCLUDE_ASM("src/main/gol_font_base", isSeparatorColumn__11GolFontBasePlPUcll);
#endif

#ifdef NON_MATCHING
// differs: draft: layout differs
void GolFontBase::packStrips(GolRenderDevice* device, GolSurfaceFormat* format) {
    u16 depth = format->bitDepth;
    s16 x;
    s16 y;
    u32 i;
    u32 lastCount;

    this->unk08 = device->getMaxTextureHeight(depth);
    if (this->unk08 > 0x100) {
        this->unk08 = 0x100;
    }
    if (device->needsPow2Textures()) {
        this->unk04 = device->getMaxTextureWidth(depth);
        if (this->unk04 > 0x100) {
            this->unk04 = 0x100;
        }
    } else {
        this->unk04 = this->unk08;
    }
    if (this->unk08 < (u32)this->height) {
        __assert("", NULL, 0, NULL);
    }

    y = 0;
    x = 0;
    lastCount = 0;
    this->unk00 = 0;
    for (i = 0; i < this->glyphCount; i++) {
        if (this->unk04 < this->glyphs[i].width) {
            __assert("", NULL, 0, NULL);
        }
        if (this->unk04 < (u32)(x + this->glyphs[i].width)) {
            y += this->height;
            x = 0;
            if (this->unk08 < (u32)(y + this->height)) {
                lastCount = 0;
                y = 0;
                this->unk00++;
            }
        }
        lastCount++;
        this->glyphs[i].unk6 = x;
        this->glyphs[i].unk8 = y;
        this->glyphs[i].unk4 = this->unk00;
        x += this->glyphs[i].width;
    }

    s32 bits = 0;
    s32 round = 0;
    this->unk10 = this->height;
    this->unk00++;
    while (this->unk10 >= 2) {
        round |= this->unk10 & 1;
        this->unk10 >>= 1;
        bits++;
    }
    this->unk10 = 1 << (bits + round);
    if (this->unk10 < (u32)device->getMinTextureHeight(depth)) {
        this->unk10 = device->getMinTextureHeight(depth);
    }
    this->unk0C = this->unk10;

    u32 placed = 0;
    while (1) {
        y = 0;
        x = 0;
        for (i = this->glyphCount - lastCount; i < this->glyphCount; i++) {
            u32 w = this->glyphs[i].width;
            if (this->unk0C < w) {
                break;
            }
            if (this->unk0C < (u32)(x + w)) {
                y += this->height;
                x = 0;
                if (this->unk10 < (u32)(y + this->height)) {
                    break;
                }
            }
            this->glyphs[i].unk6 = x;
            placed++;
            this->glyphs[i].unk8 = y;
            x += this->glyphs[i].width;
        }
        if (placed >= lastCount) {
            break;
        }
        this->unk10 *= 2;
        if ((u32)device->getMaxTextureHeight(depth) < this->unk10) {
            this->unk10 = device->getMaxTextureHeight(depth);
        }
        this->unk0C *= 2;
        if ((u32)device->getMaxTextureWidth(depth) < this->unk0C) {
            this->unk0C = device->getMaxTextureWidth(depth);
        }
        placed = 0;
    }
}
#else
INCLUDE_ASM("src/main/gol_font_base", packStrips__11GolFontBaseP15GolRenderDeviceP16GolSurfaceFormat);
#endif

void GolFontBase::blitGlyphs() {
    GolRect rect;
    u8* addr;
    s32 pitch;
    s32 ch = 0;

    GolSurface* src = this->getStrip(ch);
    rect.unk4 = 0;
    rect.unkC = this->height;
    gFontTexturePtr->lock(&addr, &pitch, 1);
    src->lock(&addr, &pitch, 2);

    for (u32 i = 0; i < this->glyphCount; i++) {
        if (this->glyphs[i].unk4 != ch) {
            src->unlock();
            ch = this->glyphs[i].unk4;
            src = this->getStrip(ch);
            src->lock(&addr, &pitch, 2);
        }
        rect.unk0 = this->glyphs[i].x;
        rect.unk8 = rect.unk0 + this->glyphs[i].width;
        src->blit(this->glyphs[i].unk6, this->glyphs[i].unk8, &gFontTexture, &rect);
    }
    src->unlock();
    gFontTexturePtr->unlock();
}

// The glyph index of character ch (0 when the font has none): binary search of the sorted table.
static inline s32 findGlyph(GolFontBase* font, u16 ch) {
    s32 lo = 0;
    s32 hi = font->glyphCount - 1;
    s32 mid;

    for (mid = font->glyphCount >> 1; lo <= hi; mid = (lo + hi) >> 1) {
        if (font->glyphs[mid].charCode == ch) {
            break;
        }
        if (ch < font->glyphs[mid].charCode) {
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }
    if (hi < lo) {
        return 0;
    }
    return mid;
}

// The advance of character ch: the space width or its glyph's width.
static inline s32 glyphWidth(GolFontBase* font, u16 ch) {
    if (ch == ' ') {
        return font->spaceWidth;
    }
    return font->glyphs[::findGlyph(font, ch)].width;
}

#ifdef NON_MATCHING
// differs: draft: the word-wrap measuring logic; block layout differs (0x504 vs 0x42C)
void GolFontBase::measureWrapped(GolString* str, s32 maxWidth, s32 lineGap, f32 sx, f32 sy, u32* outWidth, s32* outHeight) {
    u32 len;
    s32 pos;
    u8 newLine = 1;

    *outHeight = 0;
    *outWidth = 0;
    if (str == NULL || (len = str->size()) == 0) {
        return;
    }
    if (lineGap < 0) {
        f32 f = (f32)-lineGap * sy;
        f32 c = (s32)f;
        if (c < f) {
            c += 1.0f;
        }
        *outHeight = (s32)c;
    }
    f32 q = (f32)maxWidth / sx;
    f32 fl = (s32)q;
    if (q < fl) {
        fl -= 1.0f;
    }
    u32 limit = (s32)fl;
    f32 lh = sy * (f32)(lineGap + this->height);
    f32 c = (s32)lh;
    if (c < lh) {
        c += 1.0f;
    }
    lineGap = (s32)c;
    *outHeight += lineGap;

    for (pos = 0; (u32)pos < len;) {
        u32 lineW = 0;
        if (!newLine) {
            while (*str->charAt(pos) == ' ') {
                pos++;
            }
        }
        newLine = 0;
        s32 wordStart = pos;
        s32 wordW = 0;
        while (limit >= lineW && (u32)pos < len && *str->charAt(pos) != '\n' && *str->charAt(pos) != '\r') {
            u16 ch = *str->charAt(pos);
            if (ch == ' ' && wordW != 0 && *str->charAt(pos - 1) != ' ') {
                wordStart = pos;
                wordW = 0;
            }
            s32 d = glyphWidth(this, ch) + this->spacing;
            pos++;
            wordW += d;
            lineW += d;
        }
        if (limit < lineW) {
            if (wordW != lineW) {
                pos = wordStart;
                lineW -= wordW;
            } else {
                while (limit < lineW && (u32)(wordStart + 1) < (u32)pos) {
                    pos--;
                    lineW -= glyphWidth(this, *str->charAt(pos)) + this->spacing;
                }
            }
        }
        u32 w = lineW - this->spacing;
        if (*outWidth < w) {
            *outWidth = w;
        }
        if (*str->charAt(pos) == '\r') {
            pos++;
            newLine = 1;
        }
        if (*str->charAt(pos) == '\n') {
            pos++;
            newLine = 1;
        }
        if ((u32)pos < len) {
            *outHeight += lineGap;
        }
    }
    if (this->spacing < 0) {
        *outWidth -= this->spacing;
    }
    f32 fw = sx * (f32)*outWidth;
    f32 cw = (s32)fw;
    if (cw < fw) {
        cw += 1.0f;
    }
    *outWidth = (s32)cw;
}
#else
INCLUDE_ASM("src/main/gol_font_base", measureWrapped__11GolFontBaseP9GolStringllffPUlPl);
#endif

#ifdef NON_MATCHING
// differs: draft: the word-wrapped drawing; block layout differs (0x51C vs 0x404)
void GolFontBase::drawWrapped(GolString* str, GolRenderDevice* device, s32 x, s32 y, s32 maxWidth, s32 lineGap,
                                f32 sx, f32 sy, GolRect* clip, s32 arg10, s32 align) {
    u32 len;
    s32 pos;
    u8 newLine = 1;

    len = str->size();
    if (len == 0) {
        return;
    }
    f32 q = (f32)maxWidth / sx;
    f32 fl = (s32)q;
    if (q < fl) {
        fl -= 1.0f;
    }
    u32 limit = (s32)fl;
    f32 lh = sy * (f32)(lineGap + this->height);
    f32 c = (s32)lh;
    if (c < lh) {
        c += 1.0f;
    }
    lineGap = (s32)c;

    for (pos = 0; (u32)pos < len;) {
        u32 lineW = 0;
        if (newLine) {
            while (*str->charAt(pos) == ' ') {
                pos++;
            }
        }
        newLine = 0;
        s32 lineStart = pos;
        s32 wordStart = pos;
        s32 wordW = 0;
        while (limit >= lineW && (u32)pos < len && *str->charAt(pos) != '\n' && *str->charAt(pos) != '\r') {
            u16 ch = *str->charAt(pos);
            if (ch == ' ' && wordW != 0 && *str->charAt(pos - 1) != ' ') {
                wordStart = pos;
                wordW = 0;
            }
            s32 d = glyphWidth(this, ch) + this->spacing;
            pos++;
            wordW += d;
            lineW += d;
        }
        if (limit < lineW) {
            if (wordW != lineW) {
                pos = wordStart;
                lineW -= wordW;
            } else {
                while (limit < lineW && (u32)(wordStart + 1) < (u32)pos) {
                    pos--;
                    lineW -= glyphWidth(this, *str->charAt(pos)) + this->spacing;
                }
            }
        }
        s32 cx = x;
        if (align == 1 && lineW < limit) {
            cx += (limit - lineW) >> 1;
        }
        while ((u32)lineStart < (u32)pos) {
            u32 n = pos - lineStart;
            if (n > 0x80) {
                n = 0x80;
            }
            for (u32 k = 0; k < n; k++) {
                gGlyphIndexBuf[k] = ::findGlyph(this, *str->charAt(lineStart++));
            }
            cx = drawGlyphs(n, device, cx, y, sx, sy, clip, arg10);
        }
        y += lineGap;
        if (*str->charAt(pos) == '\r') {
            pos++;
            newLine = 1;
        }
        if (*str->charAt(pos) == '\n') {
            pos++;
            newLine = 1;
        }
    }
}
#else
INCLUDE_ASM("src/main/gol_font_base", drawWrapped__11GolFontBaseP9GolStringP15GolRenderDevicellllffP7GolRectll);
#endif

// Draws str in runs of up to 0x80 glyphs (drawString's body).
static inline s32 drawString(GolFontBase* font, GolString* str, GolRenderDevice* device, s32 x, s32 y, f32 sx, f32 sy,
                             GolRect* clip, s32 arg8) {
    u32 len = str->size();
    if (len != 0) {
        u32 start = 0;
        u32 remaining = len;
        while (remaining != 0) {
            u32 n;
            if (remaining > 0x80) {
                n = 0x80;
                remaining -= 0x80;
            } else {
                n = remaining;
                remaining = 0;
            }
            for (u32 k = 0; k < n; k++) {
                gGlyphIndexBuf[k] = ::findGlyph(font, *str->charAt(start + k));
            }
            x = font->drawGlyphs(n, device, x, y, sx, sy, clip, arg8);
            start += n;
        }
    }
    return x;
}

#ifdef NON_MATCHING
// differs: draft: measuring and drawing inlined; differs (0x29C vs 0x26C)
void GolFontBase::drawInBox(GolString* str, GolRenderDevice* device, s32 x, s32 y, f32 width, f32 height,
                                GolRect* clip, s32 arg8) {
    u32 len = str->size();
    if (len != 0) {
        s32 w;
        if (str == NULL) {
            w = 0;
        } else {
            s32 sum = 0;
            for (u32 i = 0; i < len; i++) {
                sum += glyphWidth(this, *str->charAt(i)) + this->spacing;
            }
            sum -= this->spacing;
            w = sum >= 0 ? sum : 0;
        }
        ::drawString(this, str, device, x, y, width / (f32)w, height / (f32)this->height, clip, arg8);
    }
}
#else
INCLUDE_ASM("src/main/gol_font_base", drawInBox__11GolFontBaseP9GolStringP15GolRenderDevicellffP7GolRectl);
#endif

#ifdef NON_MATCHING
// differs: the clip == NULL path does not share the unkC tail with the last clamp (0x198 vs 0x178)
s32 GolFontBase::getClipRect(GolRenderDevice* device, GolRect* clip, GolRect* out) {
    if (clip == NULL) {
        out->unk0 = 0;
        out->unk4 = 0;
        out->unk8 = device->getSurface()->unk26;
        out->unkC = device->getSurface()->unk28;
        return 1;
    }
    if (clip->unk8 <= 0) {
        return 0;
    }
    if (clip->unk0 >= device->getSurface()->unk26) {
        return 0;
    }
    if (clip->unkC <= 0) {
        return 0;
    }
    if (clip->unk4 >= device->getSurface()->unk28) {
        return 0;
    }
    if (clip->unk0 < 0) {
        out->unk0 = 0;
    } else {
        out->unk0 = clip->unk0;
    }
    if (clip->unk4 < 0) {
        out->unk4 = 0;
    } else {
        out->unk4 = clip->unk4;
    }
    if (device->getSurface()->unk26 < clip->unk8) {
        out->unk8 = device->getSurface()->unk26;
    } else {
        out->unk8 = clip->unk8;
    }
    if (device->getSurface()->unk28 < clip->unkC) {
        out->unkC = device->getSurface()->unk28;
    } else {
        out->unkC = clip->unkC;
    }
    return 1;
}
#else
INCLUDE_ASM("src/main/gol_font_base", getClipRect__11GolFontBaseP15GolRenderDeviceP7GolRectT2);
#endif

// Clips the glyph rectangle dst to box, moving src's edges by the clipped amount (scaled).
static inline void clipGlyph(GolRect* box, GolRect* src, GolRect* dst, f32 sx, f32 sy) {
    s32 lo, hi;
    lo = box->unkC;
    hi = dst->unkC;
    if (lo < hi) {
        f32 f = sy * (f32)(hi - lo);
        dst->unkC = lo;
        src->unkC -= (s32)f;
    }
    lo = box->unk4;
    hi = dst->unk4;
    if (hi < lo) {
        f32 f = sy * (f32)(lo - hi);
        dst->unk4 = lo;
        src->unk4 += (s32)f;
    }
    lo = box->unk8;
    hi = dst->unk8;
    if (lo < hi) {
        f32 f = sx * (f32)(hi - lo);
        dst->unk8 = lo;
        src->unk8 -= (s32)f;
    }
    {
        s32 lo2 = box->unk0, hi2 = dst->unk0;
        if (hi2 < lo2) {
            f32 f = sx * (f32)(lo2 - hi2);
            dst->unk0 = lo2;
            src->unk0 += (s32)f;
        }
    }
}

#ifdef NON_MATCHING
// differs: draft: the glyph loop; differs (0x3AC vs 0x398)
s32 GolFontBase::drawGlyphs(u32 count, GolRenderDevice* device, s32 x, s32 y, f32 sx, f32 sy, GolRect* clip,
                               s32 arg8) {
    GolRect src;
    GolRect dst;
    GolRect box;
    s32 cx = 0;

    if (sx <= 0.0f || sy <= 0.0f) {
        return x;
    }
    if (!getClipRect(device, clip, &box)) {
        return x;
    }
    if (box.unk8 < x || box.unkC < y) {
        return x;
    }
    s32 bottom = y + (s32)(sy * (f32)this->height);
    if (bottom < box.unk4) {
        return x;
    }
    f32 gap = sx * (f32)this->spacing;
    f32 invSx = 1.0f / sx;
    f32 invSy = 1.0f / sy;
    this->beginDraw(device, count);
    for (u32 surf = 0; surf < this->unk00; surf++) {
        s32 started = 0;
        cx = x;
        f32 fx = cx;
        for (u32 k = 0; k < count && cx < box.unk8; k++) {
            GolFontBase_Glyph* g = &this->glyphs[gGlyphIndexBuf[k]];
            dst.unk0 = cx;
            f32 w = sx * (f32)g->width;
            dst.unk8 = cx + (s32)w;
            fx += w + gap;
            cx = (s32)fx;
            if (this->glyphs[gGlyphIndexBuf[k]].unk4 != surf || dst.unk8 < box.unk0) {
                continue;
            }
            dst.unk4 = y;
            dst.unkC = bottom;
            src.unk0 = g->unk6;
            src.unk4 = g->unk8;
            src.unk8 = g->unk6 + g->width;
            src.unkC = g->unk8 + this->height;
            clipGlyph(&box, &src, &dst, invSx, invSy);
            if (!started) {
                started = 1;
                this->selectStrip(surf);
            }
            this->drawGlyph(&src, &dst);
        }
    }
    this->endDraw();
    return cx;
}
#else
INCLUDE_ASM("src/main/gol_font_base", drawGlyphs__11GolFontBaseUlP15GolRenderDevicellffP7GolRectl);
#endif

#ifdef NON_MATCHING
// The font's draw surface; the compiler writes its static constructor and destructor.
// differs: -O2 emits _GLOBAL_.D before _GLOBAL_.I; under -O3 they come out in the ROM's order
// (docs/compiler.md, research/decomp/main_gol_font_base.md)
GolPalettedTexture gFontTexture;
#else
INCLUDE_ASM("src/main/gol_font_base", _GLOBAL_.I.gFontTexture);

INCLUDE_ASM("src/main/gol_font_base", _GLOBAL_.D.gFontTexture);
#endif
