#include "common.h"
#include "PR/os_libc.h"
#include "types/gol_font_base.h"
#include "types/gol_string.h"
#include "types/gol_texture.h"
#include "types/render/gol_render_device.h"
#include "src/main/gol_font_base.h"
#include "src/main/gol_font_base_inline.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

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
    return font->unk24[::findGlyph(font, ch)].unkA;
}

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

void Font_ClipGlyph(void* arg0, GolRect* a1, GolRect* a2, GolRect* a3, f32 sx, f32 sy) {
    clipGlyph(a1, a2, a3, sx, sy);
}

void Font_SetHeap(s32 heap) {
    gFontHeap = heap;
}

int Font_CompareGlyphs(const void* a, const void* b) {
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

void GolFontBase::drawString(GolString* str, GolRenderDevice* device, s32 x, s32 y, f32 sx, f32 sy, GolRect* clip,
                                s32 arg8) {
    ::drawString(this, str, device, x, y, sx, sy, clip, arg8);
}

void GolFontBase::drawCString(u8* str, GolRenderDevice* device, s32 x, s32 y, f32 sx, f32 sy, GolRect* clip,
                                s32 arg8) {
    u8* s = str;
    while (*s != 0) {
        u32 n = 0;
        while (*s != 0 && n < 0x80) {
            gGlyphIndexBuf[n] = ::findGlyph(this, *s);
            n++;
            s++;
        }
        x = drawGlyphs(n, device, x, y, sx, sy, clip, arg8);
    }
}

s32 GolFontBase::findGlyph(u16 ch) {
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
void GolFontBase::measureCString(u8* str, s32* width, s32* height) {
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
                cw = this->unk24[findGlyph(str[i])].unkA;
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
INCLUDE_ASM("src/main/gol_font_base_inline", measureCString__11GolFontBasePUcPlT2);
#endif

#ifdef NON_MATCHING
// differs: register allocation: i/w swapped, the width clamp's branch inverted
void GolFontBase::measureString(GolString* str, s32* width, s32* height) {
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
            if (*str->charAt(i) == ' ') {
                cw = this->unk14;
            } else {
                cw = this->unk24[findGlyph(*str->charAt(i))].unkA;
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
INCLUDE_ASM("src/main/gol_font_base_inline", measureString__11GolFontBaseP9GolStringPlT2);
#endif

#ifdef NON_MATCHING
// differs: the column address is built through $v0, not in $a2 (twice)
s32 GolFontBase::countSeparatorColumns(s32* ref, u8* addr, s32 pitch, s32 x) {
    u32 nibbles = gFontTexturePtr->hdr.bitDepth >> 2;
    s32 i = x;
    u32 pos = x * nibbles;
    u8* p = addr + (pos >> 1);

    while (1) {
        if ((u32)i >= gFontTexturePtr->unk26) {
            break;
        }
        if (isSeparatorColumn(ref, p, pitch, pos & 1) == 0) {
            break;
        }
        pos += nibbles;
        p = addr + (pos >> 1);
        i++;
    }
    return i - x;
}
#else
INCLUDE_ASM("src/main/gol_font_base_inline", countSeparatorColumns__11GolFontBasePlPUcll);
#endif

#ifdef NON_MATCHING
// differs: the column address is built through $v0, not in $a2 (twice)
s32 GolFontBase::countGlyphColumns(s32* ref, u8* addr, s32 pitch, s32 x) {
    u32 nibbles = gFontTexturePtr->hdr.bitDepth >> 2;
    s32 i = x;
    u32 pos = x * nibbles;
    u8* p = addr + (pos >> 1);

    while (1) {
        if ((u32)i >= gFontTexturePtr->unk26) {
            break;
        }
        if (isSeparatorColumn(ref, p, pitch, pos & 1) != 0) {
            break;
        }
        pos += nibbles;
        p = addr + (pos >> 1);
        i++;
    }
    return i - x;
}
#else
INCLUDE_ASM("src/main/gol_font_base_inline", countGlyphColumns__11GolFontBasePlPUcll);
#endif

void GolFontBase::readReferenceColumn(s32* buf, u8* addr, s32 pitch) {
    u16 depth = gFontTexturePtr->hdr.bitDepth;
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

void GolFontBase::free() {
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

void GolFontBase::allocGlyphs(s32 arg1) {
    this->unk20 = arg1;
    Heap_PushId(gFontHeap);
    this->unk24 = new GolFontBase_Glyph[this->unk20];
    Heap_PopId();
    if (this->unk24 == NULL) {
        __assert(D_80001530, NULL, 0, NULL);
    }
}

void GolFontBase::createFromString(const char* a1, GolRenderDevice* a2, u8* color, GolString* str, s32 count) {
    if (this->unk24 != NULL) {
        this->free();
    }
    allocGlyphs(count + 1);
    this->unk24[0].unk0 = 0x20;
    for (u32 i = 1; i < this->unk20; i++) {
        this->unk24[i].unk0 = *str->charAt(i - 1);
    }
    this->unk28 = 8;
    if (color != NULL) {
        this->unk28 = 0x28;
        this->unk34.r = color[0];
        this->unk34.g = color[1];
        this->unk34.b = color[2];
        this->unk34.a = color[3];
    }
    this->build(a1, a2);
}

void GolFontBase::createFromCString(const char* a1, GolRenderDevice* a2, u8* color, u8* str, s32 count) {
    if (this->unk24 != NULL) {
        this->free();
    }
    if (str == NULL) {
        str = gDefaultCharSet;
        count = 0x3F;
    }
    allocGlyphs(count + 1);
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
    this->build(a1, a2);
}

void GolFontBase::createFromTable(GolRenderDevice* a1, GolString* str, s32 count) {
    if (this->unk24 != NULL) {
        this->free();
    }
    allocGlyphs(count + 1);
    this->unk24[0].unk0 = 0x20;
    for (u32 i = 1; i < this->unk20; i++) {
        this->unk24[i].unk0 = *str->charAt(i - 1);
    }
    GolFontBase_DrawPos pos;
    pos.xy = this->unk2C.coords;
    pos.flag = 0;
    this->build((const char*)&pos, a1);
}

void GolFontBase::reset() {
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
    GolFontBase::free();
}

GolFontBase::GolFontBase() {
    reset();
    this->unk2C.raw.b[0] = 0;
    this->unk28 = 0;
    this->unk1C = 0;
}

void GolFontBase::getColor(ColorRGBA* arg1) {
    *arg1 = this->unk38;
}

void GolFontBase::setColor(ColorRGBA* arg1) {
    this->unk38 = *arg1;
}

s32 GolFontBase::isColorKeyed() {
    return this->unk28 & 0x20;
}

void GolFontBase::setSpacing(s32 arg1) {
    this->unk1C = arg1;
}

s32 GolFontBase::getSpacing() {
    return this->unk1C;
}

s32 GolFontBase::isBuilt() {
    return this->unk24 != NULL;
}

s32 GolFontBase::getHeight() {
    return this->unk18;
}

void GolFontBase::setImageName(Bytes8* arg1) {
    this->unk2C.raw = *arg1;
}

void GolFontBase::setColorKey(ColorRGBA* arg1) {
    this->unk34 = *arg1;
    this->unk28 |= 0x800;
}

void GolFontBase::setFlags(u16 arg1) {
    this->unk28 = arg1;
}
