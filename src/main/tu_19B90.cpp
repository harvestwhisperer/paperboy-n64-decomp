#include "common.h"
#include "PR/os_libc.h"
#include "types/gol_font_base.h"
#include "types/gol_string.h"
#include "types/gol_texture.h"
#include "types/render/gol_render_device.h"
#include "src/main/tu_18120.h"
#include "src/main/tu_19B90.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_7FE0.h"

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
INCLUDE_ASM("src/main/tu_19B90", func_80019408);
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
INCLUDE_ASM("src/main/tu_19B90", func_80019520);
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
INCLUDE_ASM("src/main/tu_19B90", func_80019648);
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
INCLUDE_ASM("src/main/tu_19B90", func_80019724);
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
