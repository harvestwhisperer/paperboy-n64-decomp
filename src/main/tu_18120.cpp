#include "common.h"
#include "PR/os_libc.h"
#include "types/gol_font_base.h"
#include "types/gol_string.h"
#include "types/gol_texture.h"
#include "types/render/gol_render_device.h"
#include "src/main/tu_18120.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_7FE0.h"

INCLUDE_RODATA("src/main/tu_18120", D_800014F0);

INCLUDE_RODATA("src/main/tu_18120", D_80001530);

void GolFontBase::vfunc1(const char* arg1, GolRenderDevice* arg2) {
    GolSurfaceFormat fmt;

    GolImgFile* ctx;
    if (this->unk28 & 0x10) {
        ctx = &D_80070508;
    } else {
        ctx = &D_8006F630;
    }

    ctx->vfunc3(arg1);

    this->unk18 = ctx->unk44;

    D_8008CA40.flags = this->unk28;
    D_8006F624 = &D_8008CA40;

    if (this->unk28 & 0x20) {
        D_8008CA40.unk30 = this->unk34;
        D_8008CA40.unk30.a = 0;
        D_8008CA40.flags |= 0x800;
    }

    D_8006F624->vfunc16(arg2, ctx);

    fmt = D_8006F624->hdr;

    ctx->vfunc4();

    func_800176EC(arg1);
    func_800179CC(arg2, &fmt);

    this->vfunc2(arg2, &fmt);

    func_80017DA8();
    qsort(this->unk24, this->unk20, 0xC, func_8001908C);

    D_8006F624->flags = 0;
    D_8006F624->vfunc15();
}

#ifdef NON_MATCHING
// differs: register allocation and the branch layout around the first assert (paperboy-n64 draft)
void GolFontBase::func_800176EC(const char* arg1) {
    char buf[256];
    u8* addr;
    s32 pitch;
    u32 i = 1;

    s32* glyphBuf = new s32[this->unk18];
    if (glyphBuf == NULL) {
        __assert(D_80001530, NULL, 0, NULL);
    }
    D_8006F624->vfunc2(&addr, &pitch, 1);
    func_80019800(glyphBuf, addr, pitch);
    s32 r = func_80019648(glyphBuf, addr, pitch, 0);
    this->unk14 = r;
    this->unk24[0].unk2 = 0;
    this->unk24[0].unkA = this->unk14;
    s32 x = r + 1;
    for (; i < this->unk20; i++) {
        if (i != 1) {
            x += func_80019648(glyphBuf, addr, pitch, x);
        }
        this->unk24[i].unk2 = x;
        this->unk24[i].unkA = func_80019724(glyphBuf, addr, pitch, x);
        if (this->unk24[i].unkA == 0) {
            sprintf(buf, "Incomplete font image: %s\nmissing character %x\n", arg1, this->unk24[i].unk0);
            __assert(D_80001530, NULL, 0, NULL);
        }
        x += this->unk24[i].unkA;
    }
    D_8006F624->vfunc3();
    delete[] glyphBuf;
}
#else
INCLUDE_ASM("src/main/tu_18120", func_800176EC);
#endif

#ifdef NON_MATCHING
// differs: the 8-bit loop keeps its y < h entry test and y = 0 (the ROM folds both)
s32 GolFontBase::func_800178D0(s32* ref, u8* addr, s32 pitch, s32 lowNibble) {
    u32 y;
    u32 bpp = D_8006F624->hdr.bitDepth;

    if (bpp == 4) {
        if (lowNibble) {
            for (y = 0; y < this->unk18; y++) {
                if ((*addr & 0xF) != ref[y]) {
                    return 0;
                }
                addr += pitch;
            }
        } else {
            for (y = 0; y < this->unk18; y++) {
                if ((*addr >> 4) != ref[y]) {
                    return 0;
                }
                addr += pitch;
            }
        }
        return 1;
    }

    u32 bytes = bpp >> 3;
    for (y = 0; y < this->unk18; y++) {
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
INCLUDE_ASM("src/main/tu_18120", func_800178D0);
#endif

#ifdef NON_MATCHING
// differs: draft: calls GolRenderDevice::vfunc66 with a dummy argument (declared with one); layout differs
void GolFontBase::func_800179CC(GolRenderDevice* device, GolSurfaceFormat* format) {
    u16 depth = format->bitDepth;
    s16 x;
    s16 y;
    u32 i;
    u32 lastCount;

    this->unk08 = device->vfunc65(depth);
    if (this->unk08 > 0x100) {
        this->unk08 = 0x100;
    }
    if (device->vfunc66(0)) {
        this->unk04 = device->vfunc63(depth);
        if (this->unk04 > 0x100) {
            this->unk04 = 0x100;
        }
    } else {
        this->unk04 = this->unk08;
    }
    if (this->unk08 < (u32)this->unk18) {
        __assert("", NULL, 0, NULL);
    }

    y = 0;
    x = 0;
    lastCount = 0;
    this->unk00 = 0;
    for (i = 0; i < this->unk20; i++) {
        if (this->unk04 < this->unk24[i].unkA) {
            __assert("", NULL, 0, NULL);
        }
        if (this->unk04 < (u32)(x + this->unk24[i].unkA)) {
            y += this->unk18;
            x = 0;
            if (this->unk08 < (u32)(y + this->unk18)) {
                lastCount = 0;
                y = 0;
                this->unk00++;
            }
        }
        lastCount++;
        this->unk24[i].unk6 = x;
        this->unk24[i].unk8 = y;
        this->unk24[i].unk4 = this->unk00;
        x += this->unk24[i].unkA;
    }

    s32 bits = 0;
    s32 round = 0;
    this->unk10 = this->unk18;
    this->unk00++;
    while (this->unk10 >= 2) {
        round |= this->unk10 & 1;
        this->unk10 >>= 1;
        bits++;
    }
    this->unk10 = 1 << (bits + round);
    if (this->unk10 < (u32)device->vfunc64(depth)) {
        this->unk10 = device->vfunc64(depth);
    }
    this->unk0C = this->unk10;

    u32 placed = 0;
    while (1) {
        y = 0;
        x = 0;
        for (i = this->unk20 - lastCount; i < this->unk20; i++) {
            u32 w = this->unk24[i].unkA;
            if (this->unk0C < w) {
                break;
            }
            if (this->unk0C < (u32)(x + w)) {
                y += this->unk18;
                x = 0;
                if (this->unk10 < (u32)(y + this->unk18)) {
                    break;
                }
            }
            this->unk24[i].unk6 = x;
            placed++;
            this->unk24[i].unk8 = y;
            x += this->unk24[i].unkA;
        }
        if (placed >= lastCount) {
            break;
        }
        this->unk10 *= 2;
        if ((u32)device->vfunc65(depth) < this->unk10) {
            this->unk10 = device->vfunc65(depth);
        }
        this->unk0C *= 2;
        if ((u32)device->vfunc63(depth) < this->unk0C) {
            this->unk0C = device->vfunc63(depth);
        }
        placed = 0;
    }
}
#else
INCLUDE_ASM("src/main/tu_18120", func_800179CC);
#endif

void GolFontBase::func_80017DA8() {
    Rect16970 rect;
    u8* addr;
    s32 pitch;
    s32 ch = 0;

    GolSurface* src = this->vfunc3(ch);
    rect.unk4 = 0;
    rect.unkC = this->unk18;
    D_8006F624->vfunc2(&addr, &pitch, 1);
    src->vfunc2(&addr, &pitch, 2);

    for (u32 i = 0; i < this->unk20; i++) {
        if (this->unk24[i].unk4 != ch) {
            src->vfunc3();
            ch = this->unk24[i].unk4;
            src = this->vfunc3(ch);
            src->vfunc2(&addr, &pitch, 2);
        }
        rect.unk0 = this->unk24[i].unk2;
        rect.unk8 = rect.unk0 + this->unk24[i].unkA;
        src->vfunc10(this->unk24[i].unk6, this->unk24[i].unk8, &D_8008CA40, &rect);
    }
    src->vfunc3();
    D_8006F624->vfunc3();
}

// The glyph index of character ch (0 when the font has none): binary search of the sorted table.
static inline s32 findGlyph(GolFontBase* font, u16 ch) {
    s32 lo = 0;
    s32 hi = font->unk20 - 1;
    s32 mid;

    for (mid = font->unk20 >> 1; lo <= hi; mid = (lo + hi) >> 1) {
        if (font->unk24[mid].unk0 == ch) {
            break;
        }
        if (ch < font->unk24[mid].unk0) {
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
        return font->unk14;
    }
    return font->unk24[findGlyph(font, ch)].unkA;
}

#ifdef NON_MATCHING
// differs: draft: the word-wrap measuring logic; block layout differs (0x504 vs 0x42C)
void GolFontBase::func_80017F80(GolString* str, s32 maxWidth, s32 lineGap, f32 sx, f32 sy, u32* outWidth, s32* outHeight) {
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
    f32 lh = sy * (f32)(lineGap + this->unk18);
    f32 c = (s32)lh;
    if (c < lh) {
        c += 1.0f;
    }
    lineGap = (s32)c;
    *outHeight += lineGap;

    for (pos = 0; (u32)pos < len;) {
        u32 lineW = 0;
        if (!newLine) {
            while (*str->func_8001075C(pos) == ' ') {
                pos++;
            }
        }
        newLine = 0;
        s32 wordStart = pos;
        s32 wordW = 0;
        while (limit >= lineW && (u32)pos < len && *str->func_8001075C(pos) != '\n' && *str->func_8001075C(pos) != '\r') {
            u16 ch = *str->func_8001075C(pos);
            if (ch == ' ' && wordW != 0 && *str->func_8001075C(pos - 1) != ' ') {
                wordStart = pos;
                wordW = 0;
            }
            s32 d = glyphWidth(this, ch) + this->unk1C;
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
                    lineW -= glyphWidth(this, *str->func_8001075C(pos)) + this->unk1C;
                }
            }
        }
        u32 w = lineW - this->unk1C;
        if (*outWidth < w) {
            *outWidth = w;
        }
        if (*str->func_8001075C(pos) == '\r') {
            pos++;
            newLine = 1;
        }
        if (*str->func_8001075C(pos) == '\n') {
            pos++;
            newLine = 1;
        }
        if ((u32)pos < len) {
            *outHeight += lineGap;
        }
    }
    if (this->unk1C < 0) {
        *outWidth -= this->unk1C;
    }
    f32 fw = sx * (f32)*outWidth;
    f32 cw = (s32)fw;
    if (cw < fw) {
        cw += 1.0f;
    }
    *outWidth = (s32)cw;
}
#else
INCLUDE_ASM("src/main/tu_18120", func_80017F80);
#endif

#ifdef NON_MATCHING
// differs: draft: the word-wrapped drawing; block layout differs (0x51C vs 0x404)
void GolFontBase::func_800183AC(GolString* str, GolRenderDevice* device, s32 x, s32 y, s32 maxWidth, s32 lineGap,
                                f32 sx, f32 sy, Rect16970* clip, s32 arg10, s32 align) {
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
    f32 lh = sy * (f32)(lineGap + this->unk18);
    f32 c = (s32)lh;
    if (c < lh) {
        c += 1.0f;
    }
    lineGap = (s32)c;

    for (pos = 0; (u32)pos < len;) {
        u32 lineW = 0;
        if (newLine) {
            while (*str->func_8001075C(pos) == ' ') {
                pos++;
            }
        }
        newLine = 0;
        s32 lineStart = pos;
        s32 wordStart = pos;
        s32 wordW = 0;
        while (limit >= lineW && (u32)pos < len && *str->func_8001075C(pos) != '\n' && *str->func_8001075C(pos) != '\r') {
            u16 ch = *str->func_8001075C(pos);
            if (ch == ' ' && wordW != 0 && *str->func_8001075C(pos - 1) != ' ') {
                wordStart = pos;
                wordW = 0;
            }
            s32 d = glyphWidth(this, ch) + this->unk1C;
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
                    lineW -= glyphWidth(this, *str->func_8001075C(pos)) + this->unk1C;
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
                D_8008CA90[k] = findGlyph(this, *str->func_8001075C(lineStart++));
            }
            cx = func_80018B94(n, device, cx, y, sx, sy, clip, arg10);
        }
        y += lineGap;
        if (*str->func_8001075C(pos) == '\r') {
            pos++;
            newLine = 1;
        }
        if (*str->func_8001075C(pos) == '\n') {
            pos++;
            newLine = 1;
        }
    }
}
#else
INCLUDE_ASM("src/main/tu_18120", func_800183AC);
#endif

// Draws str in runs of up to 0x80 glyphs (func_800190B8's body).
static inline s32 drawString(GolFontBase* font, GolString* str, GolRenderDevice* device, s32 x, s32 y, f32 sx, f32 sy,
                             Rect16970* clip, s32 arg8) {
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
                D_8008CA90[k] = findGlyph(font, *str->func_8001075C(start + k));
            }
            x = font->func_80018B94(n, device, x, y, sx, sy, clip, arg8);
            start += n;
        }
    }
    return x;
}

#ifdef NON_MATCHING
// differs: draft: measuring and drawing inlined; differs (0x29C vs 0x26C)
void GolFontBase::func_800187B0(GolString* str, GolRenderDevice* device, s32 x, s32 y, f32 width, f32 height,
                                Rect16970* clip, s32 arg8) {
    u32 len = str->size();
    if (len != 0) {
        s32 w;
        if (str == NULL) {
            w = 0;
        } else {
            s32 sum = 0;
            for (u32 i = 0; i < len; i++) {
                sum += glyphWidth(this, *str->func_8001075C(i)) + this->unk1C;
            }
            sum -= this->unk1C;
            w = sum >= 0 ? sum : 0;
        }
        drawString(this, str, device, x, y, width / (f32)w, height / (f32)this->unk18, clip, arg8);
    }
}
#else
INCLUDE_ASM("src/main/tu_18120", func_800187B0);
#endif

#ifdef NON_MATCHING
// differs: the clip == NULL path does not share the unkC tail with the last clamp (0x198 vs 0x178)
s32 GolFontBase::func_80018A1C(GolRenderDevice* device, Rect16970* clip, Rect16970* out) {
    if (clip == NULL) {
        out->unk0 = 0;
        out->unk4 = 0;
        out->unk8 = device->vfunc6()->unk26;
        out->unkC = device->vfunc6()->unk28;
        return 1;
    }
    if (clip->unk8 <= 0) {
        return 0;
    }
    if (clip->unk0 >= device->vfunc6()->unk26) {
        return 0;
    }
    if (clip->unkC <= 0) {
        return 0;
    }
    if (clip->unk4 >= device->vfunc6()->unk28) {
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
    if (device->vfunc6()->unk26 < clip->unk8) {
        out->unk8 = device->vfunc6()->unk26;
    } else {
        out->unk8 = clip->unk8;
    }
    if (device->vfunc6()->unk28 < clip->unkC) {
        out->unkC = device->vfunc6()->unk28;
    } else {
        out->unkC = clip->unkC;
    }
    return 1;
}
#else
INCLUDE_ASM("src/main/tu_18120", func_80018A1C);
#endif

// Clips the glyph rectangle dst to box, moving src's edges by the clipped amount (scaled).
static inline void clipGlyph(Rect16970* box, Rect16970* src, Rect16970* dst, f32 sx, f32 sy) {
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
s32 GolFontBase::func_80018B94(u32 count, GolRenderDevice* device, s32 x, s32 y, f32 sx, f32 sy, Rect16970* clip,
                               s32 arg8) {
    Rect16970 src;
    Rect16970 dst;
    Rect16970 box;
    s32 cx = 0;

    if (sx <= 0.0f || sy <= 0.0f) {
        return x;
    }
    if (!func_80018A1C(device, clip, &box)) {
        return x;
    }
    if (box.unk8 < x || box.unkC < y) {
        return x;
    }
    s32 bottom = y + (s32)(sy * (f32)this->unk18);
    if (bottom < box.unk4) {
        return x;
    }
    f32 gap = sx * (f32)this->unk1C;
    f32 invSx = 1.0f / sx;
    f32 invSy = 1.0f / sy;
    this->vfunc4(device, count);
    for (u32 surf = 0; surf < this->unk00; surf++) {
        s32 started = 0;
        cx = x;
        f32 fx = cx;
        for (u32 k = 0; k < count && cx < box.unk8; k++) {
            GolFontBase_Glyph* g = &this->unk24[D_8008CA90[k]];
            dst.unk0 = cx;
            f32 w = sx * (f32)g->unkA;
            dst.unk8 = cx + (s32)w;
            fx += w + gap;
            cx = (s32)fx;
            if (this->unk24[D_8008CA90[k]].unk4 != surf || dst.unk8 < box.unk0) {
                continue;
            }
            dst.unk4 = y;
            dst.unkC = bottom;
            src.unk0 = g->unk6;
            src.unk4 = g->unk8;
            src.unk8 = g->unk6 + g->unkA;
            src.unkC = g->unk8 + this->unk18;
            clipGlyph(&box, &src, &dst, invSx, invSy);
            if (!started) {
                started = 1;
                this->vfunc5(surf);
            }
            this->vfunc6(&src, &dst);
        }
    }
    this->vfunc7();
    return cx;
}
#else
INCLUDE_ASM("src/main/tu_18120", func_80018B94);
#endif

INCLUDE_ASM("src/main/tu_18120", func_80018F2C);

INCLUDE_ASM("src/main/tu_18120", func_80018F6C);

void func_80018F90(void* arg0, Rect16970* a1, Rect16970* a2, Rect16970* a3, f32 sx, f32 sy) {
    clipGlyph(a1, a2, a3, sx, sy);
}

void func_80019080(s32 heap) {
    D_8006F620 = heap;
}

int func_8001908C(const void* a, const void* b) {
    u16 x = ((const GolFontBase_Glyph*)a)->unk0;
    u16 y = ((const GolFontBase_Glyph*)b)->unk0;
    if (x > y) {
        return 1;
    }
    if (x == y) {
        return 0;
    }
    return -1;
}

void GolFontBase::func_800190B8(GolString* str, GolRenderDevice* device, s32 x, s32 y, f32 sx, f32 sy, Rect16970* clip,
                                s32 arg8) {
    drawString(this, str, device, x, y, sx, sy, clip, arg8);
}

void GolFontBase::func_80019250(u8* str, GolRenderDevice* device, s32 x, s32 y, f32 sx, f32 sy, Rect16970* clip,
                                s32 arg8) {
    u8* s = str;
    while (*s != 0) {
        u32 n = 0;
        while (*s != 0 && n < 0x80) {
            D_8008CA90[n] = findGlyph(this, *s);
            n++;
            s++;
        }
        x = func_80018B94(n, device, x, y, sx, sy, clip, arg8);
    }
}

s32 GolFontBase::func_80019398(u16 ch) {
    s32 lo = 0;
    s32 hi = this->unk20 - 1;
    s32 mid;

    for (mid = this->unk20 >> 1; lo <= hi; mid = (lo + hi) >> 1) {
        if (this->unk24[mid].unk0 == ch) {
            break;
        }
        if (ch < this->unk24[mid].unk0) {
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

#ifdef NON_MATCHING
// differs: register allocation: str/width and i/w swapped, the width clamp's branch inverted
void GolFontBase::func_80019408(u8* str, s32* width, s32* height) {
    u32 len;
    s32 w;
    s32 cw;
    u32 i;

    if (str == NULL) {
        if (width != NULL) {
            *width = 0;
        }
        if (height != NULL) {
            *height = 0;
        }
        return;
    }
    if (height != NULL) {
        *height = this->unk18;
    }
    if (width != NULL) {
        len = strlen((char*)str);
        w = 0;
        for (i = 0; i < len; i++) {
            if (str[i] == ' ') {
                cw = this->unk14;
            } else {
                cw = this->unk24[func_80019398(str[i])].unkA;
            }
            w += cw + this->unk1C;
        }
        w -= this->unk1C;
        if (w < 0) {
            w = 0;
        }
        *width = w;
    }
}
#else
INCLUDE_ASM("src/main/tu_18120", func_80019408);
#endif

#ifdef NON_MATCHING
// differs: register allocation: i/w swapped, the width clamp's branch inverted
void GolFontBase::func_80019520(GolString* str, s32* width, s32* height) {
    u32 len;
    s32 w;
    s32 cw;
    u32 i;

    if (str == NULL) {
        if (width != NULL) {
            *width = 0;
        }
        if (height != NULL) {
            *height = 0;
        }
        return;
    }
    if (height != NULL) {
        *height = this->unk18;
    }
    if (width != NULL) {
        len = str->size();
        w = 0;
        for (i = 0; i < len; i++) {
            if (*str->func_8001075C(i) == ' ') {
                cw = this->unk14;
            } else {
                cw = this->unk24[func_80019398(*str->func_8001075C(i))].unkA;
            }
            w += cw + this->unk1C;
        }
        w -= this->unk1C;
        if (w < 0) {
            w = 0;
        }
        *width = w;
    }
}
#else
INCLUDE_ASM("src/main/tu_18120", func_80019520);
#endif

#ifdef NON_MATCHING
// differs: the column address is built through $v0, not in $a2 (twice)
s32 GolFontBase::func_80019648(s32* ref, u8* addr, s32 pitch, s32 x) {
    u32 nibbles = D_8006F624->hdr.bitDepth >> 2;
    s32 i = x;
    u32 pos = x * nibbles;
    u8* p = addr + (pos >> 1);

    while (1) {
        if ((u32)i >= D_8006F624->unk26) {
            break;
        }
        if (func_800178D0(ref, p, pitch, pos & 1) == 0) {
            break;
        }
        pos += nibbles;
        p = addr + (pos >> 1);
        i++;
    }
    return i - x;
}
#else
INCLUDE_ASM("src/main/tu_18120", func_80019648);
#endif

#ifdef NON_MATCHING
// differs: the column address is built through $v0, not in $a2 (twice)
s32 GolFontBase::func_80019724(s32* ref, u8* addr, s32 pitch, s32 x) {
    u32 nibbles = D_8006F624->hdr.bitDepth >> 2;
    s32 i = x;
    u32 pos = x * nibbles;
    u8* p = addr + (pos >> 1);

    while (1) {
        if ((u32)i >= D_8006F624->unk26) {
            break;
        }
        if (func_800178D0(ref, p, pitch, pos & 1) != 0) {
            break;
        }
        pos += nibbles;
        p = addr + (pos >> 1);
        i++;
    }
    return i - x;
}
#else
INCLUDE_ASM("src/main/tu_18120", func_80019724);
#endif

void GolFontBase::func_80019800(s32* buf, u8* addr, s32 pitch) {
    u16 depth = D_8006F624->hdr.bitDepth;
    u32 i;

    if (depth == 4) {
        for (i = 0; i < this->unk18; i++, addr += pitch) {
            buf[i] = *addr >> 4;
        }
    } else {
        u32 mask = (1 << depth) - 1;
        for (i = 0; i < this->unk18; i++, addr += pitch) {
            buf[i] = (addr[0] | (addr[1] << 8) | (addr[2] << 16) | (addr[3] << 24)) & mask;
        }
    }
}

void GolFontBase::vfunc9() {
    if (this->unk24 != NULL) {
        delete[] this->unk24;
        this->unk24 = NULL;
    }
    this->unk00 = 0;
    this->unk18 = 0;
    this->unk20 = 0;
    this->unk24 = NULL;
    this->unk14 = 0;
    this->unk38.r = 0xFF;
    this->unk38.g = 0xFF;
    this->unk38.b = 0xFF;
    this->unk38.a = 0xFF;
}

void GolFontBase::func_80019924(s32 arg1) {
    this->unk20 = arg1;
    func_8004B3BC(D_8006F620);
    this->unk24 = new GolFontBase_Glyph[this->unk20];
    func_8004B390();
    if (this->unk24 == NULL) {
        __assert(D_80001530, NULL, 0, NULL);
    }
}

void GolFontBase::func_80019990(const char* a1, GolRenderDevice* a2, u8* color, GolString* str, s32 count) {
    if (this->unk24 != NULL) {
        this->vfunc9();
    }
    func_80019924(count + 1);
    this->unk24[0].unk0 = 0x20;
    for (u32 i = 1; i < this->unk20; i++) {
        this->unk24[i].unk0 = *str->func_8001075C(i - 1);
    }
    this->unk28 = 8;
    if (color != NULL) {
        this->unk28 = 0x28;
        this->unk34.r = color[0];
        this->unk34.g = color[1];
        this->unk34.b = color[2];
        this->unk34.a = color[3];
    }
    this->vfunc1(a1, a2);
}

void GolFontBase::func_80019ABC(const char* a1, GolRenderDevice* a2, u8* color, u8* str, s32 count) {
    if (this->unk24 != NULL) {
        this->vfunc9();
    }
    if (str == NULL) {
        str = D_8006F628;
        count = 0x3F;
    }
    func_80019924(count + 1);
    this->unk24[0].unk0 = 0x20;
    for (u32 i = 1; i < this->unk20; i++) {
        this->unk24[i].unk0 = str[i - 1];
    }
    this->unk28 = 8;
    if (color != NULL) {
        this->unk28 = 0x28;
        this->unk34.r = color[0];
        this->unk34.g = color[1];
        this->unk34.b = color[2];
        this->unk34.a = color[3];
    }
    this->vfunc1(a1, a2);
}

void GolFontBase::func_80019BE8(GolRenderDevice* a1, GolString* str, s32 count) {
    if (this->unk24 != NULL) {
        this->vfunc9();
    }
    func_80019924(count + 1);
    this->unk24[0].unk0 = 0x20;
    for (u32 i = 1; i < this->unk20; i++) {
        this->unk24[i].unk0 = *str->func_8001075C(i - 1);
    }
    GolFontBase_DrawPos pos;
    pos.xy = this->unk2C.coords;
    pos.flag = 0;
    this->vfunc1((const char*)&pos, a1);
}

void GolFontBase::func_80019CDC() {
    this->unk00 = 0;
    this->unk18 = 0;
    this->unk20 = 0;
    this->unk24 = NULL;
    this->unk14 = 0;
    this->unk38.r = 0xFF;
    this->unk38.g = 0xFF;
    this->unk38.b = 0xFF;
    this->unk38.a = 0xFF;
}

GolFontBase::~GolFontBase() {
    GolFontBase::vfunc9();
}

GolFontBase::GolFontBase() {
    func_80019CDC();
    this->unk2C.raw.b[0] = 0;
    this->unk28 = 0;
    this->unk1C = 0;
}

void GolFontBase::func_80019D98(ColorRGBA* arg1) {
    *arg1 = this->unk38;
}

void GolFontBase::func_80019DB0(ColorRGBA* arg1) {
    this->unk38 = *arg1;
}

s32 GolFontBase::func_80019DC8() {
    return this->unk28 & 0x20;
}

void GolFontBase::func_80019DD4(s32 arg1) {
    this->unk1C = arg1;
}

s32 GolFontBase::func_80019DDC() {
    return this->unk1C;
}

s32 GolFontBase::func_80019DE8() {
    return this->unk24 != NULL;
}

s32 GolFontBase::func_80019DF4() {
    return this->unk18;
}

void GolFontBase::func_80019E00(GolFontBase_Bytes8* arg1) {
    this->unk2C.raw = *arg1;
}

void GolFontBase::func_80019E28(ColorRGBA* arg1) {
    this->unk34 = *arg1;
    this->unk28 |= 0x800;
}

void GolFontBase::func_80019E48(u16 arg1) {
    this->unk28 = arg1;
}
