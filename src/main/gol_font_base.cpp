#include "common.h"
#include "PR/os_libc.h"
#include "types/gol_font_base.h"
#include "types/gol_string.h"
#include "types/gol_texture.h"
#include "types/render/gol_render_device.h"
#include "src/main/gol_font_base.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"
#include "src/main/tiled_surface.h"

// Built -O3 (Makefile O3_SRCS): the functions small enough to inline are deferred to the end of the
// TU and emitted in reverse order of definition, after sFontTexture's static constructor and
// destructor; the others come out in place. So the source order of the small ones is the reverse
// of the ROM's.

// The heap the fonts' glyph tables come from.
s32 gFontHeap = -1;
// The font image while a font is built.
GolTexture* gFontTexturePtr = NULL;
// The characters of a font created without a character set.
u8* gDefaultCharSet = (u8*)"!\"#$%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]_~";

static GolPalettedTexture sFontTexture;
// The glyph indices of the run being drawn.
static u8 sGlyphIndexBuf[128];

void GolFontBase::setFlags(u16 arg1) {
    this->flags = arg1;
}

void GolFontBase::setColorKey(ColorRGBA* arg1) {
    this->colorKey = *arg1;
    this->flags |= TEXTURE_COLOR_KEY_SET;
}

void GolFontBase::setImageName(Bytes8* arg1) {
    this->imageName.raw = *arg1;
}

s32 GolFontBase::getHeight() {
    return this->height;
}

s32 GolFontBase::isBuilt() {
    return this->glyphs != NULL;
}

s32 GolFontBase::getSpacing() {
    return this->spacing;
}

void GolFontBase::setSpacing(s32 arg1) {
    this->spacing = arg1;
}

s32 GolFontBase::isColorKeyed() {
    return this->flags & TEXTURE_COLOR_KEYED;
}

void GolFontBase::setColor(ColorRGBA* arg1) {
    this->color = *arg1;
}

void GolFontBase::getColor(ColorRGBA* arg1) {
    *arg1 = this->color;
}

GolFontBase::GolFontBase() {
    reset();
    this->imageName.raw.b[0] = 0;
    this->flags = 0;
    this->spacing = 0;
}

GolFontBase::~GolFontBase() {
    GolFontBase::free();
}

void GolFontBase::reset() {
    this->stripCount = 0;
    this->height = 0;
    this->glyphCount = 0;
    this->glyphs = NULL;
    this->spaceWidth = 0;
    this->color.r = 0xFF;
    this->color.g = 0xFF;
    this->color.b = 0xFF;
    this->color.a = 0xFF;
}

void GolFontBase::createFromTable(GolRenderDevice* a1, GolString* str, s32 count) {
    if (this->glyphs != NULL) {
        this->free();
    }
    allocGlyphs(count + 1);
    this->glyphs[0].charCode = ' ';
    for (u32 i = 1; i < this->glyphCount; i++) {
        this->glyphs[i].charCode = *str->charAt(i - 1);
    }
    GolFontBase_DrawPos pos;
    pos.xy = this->imageName.coords;
    pos.flag = 0;
    this->build((const char*)&pos, a1);
}

void GolFontBase::createFromCString(const char* a1, GolRenderDevice* a2, u8* color, u8* str, s32 count) {
    if (this->glyphs != NULL) {
        this->free();
    }
    if (str == NULL) {
        str = gDefaultCharSet;
        count = 63;
    }
    allocGlyphs(count + 1);
    this->glyphs[0].charCode = ' ';
    for (u32 i = 1; i < this->glyphCount; i++) {
        this->glyphs[i].charCode = str[i - 1];
    }
    this->flags = TEXTURE_BMP;
    if (color != NULL) {
        this->flags = TEXTURE_BMP | TEXTURE_COLOR_KEYED;
        this->colorKey.r = color[0];
        this->colorKey.g = color[1];
        this->colorKey.b = color[2];
        this->colorKey.a = color[3];
    }
    this->build(a1, a2);
}

void GolFontBase::createFromString(const char* a1, GolRenderDevice* a2, u8* color, GolString* str, s32 count) {
    if (this->glyphs != NULL) {
        this->free();
    }
    allocGlyphs(count + 1);
    this->glyphs[0].charCode = ' ';
    for (u32 i = 1; i < this->glyphCount; i++) {
        this->glyphs[i].charCode = *str->charAt(i - 1);
    }
    this->flags = TEXTURE_BMP;
    if (color != NULL) {
        this->flags = TEXTURE_BMP | TEXTURE_COLOR_KEYED;
        this->colorKey.r = color[0];
        this->colorKey.g = color[1];
        this->colorKey.b = color[2];
        this->colorKey.a = color[3];
    }
    this->build(a1, a2);
}

void GolFontBase::allocGlyphs(s32 arg1) {
    this->glyphCount = arg1;
    Heap_PushId(gFontHeap);
    this->glyphs = new GolFontBase_Glyph[this->glyphCount];
    Heap_PopId();
    if (this->glyphs == NULL) {
        __assert("", NULL, 0, NULL);
    }
}

void GolFontBase::build(const char* arg1, GolRenderDevice* arg2) {
    GolSurfaceFormat fmt;

    GolImgFile* ctx;
    if (this->flags & TEXTURE_TGA) {
        ctx = &gTgaReader;
    } else {
        ctx = &gBmpReader;
    }

    ctx->open(arg1);

    this->height = ctx->height;

    sFontTexture.flags = this->flags;
    gFontTexturePtr = &sFontTexture;

    if (this->flags & TEXTURE_COLOR_KEYED) {
        sFontTexture.colorKey = this->colorKey;
        sFontTexture.colorKey.a = 0;
        sFontTexture.flags |= TEXTURE_COLOR_KEY_SET;
    }

    gFontTexturePtr->loadImage(arg2, ctx);

    fmt = gFontTexturePtr->hdr;

    ctx->close();

    measureGlyphs(arg1);
    packStrips(arg2, &fmt);

    this->createStrips(arg2, &fmt);

    blitGlyphs();
    qsort(this->glyphs, this->glyphCount, sizeof(GolFontBase_Glyph), Font_CompareGlyphs);

    gFontTexturePtr->flags = 0;
    gFontTexturePtr->destroy();
}

void GolFontBase::free() {
    if (this->glyphs != NULL) {
        delete[] this->glyphs;
        this->glyphs = NULL;
    }
    this->stripCount = 0;
    this->height = 0;
    this->glyphCount = 0;
    this->glyphs = NULL;
    this->spaceWidth = 0;
    this->color.r = 0xFF;
    this->color.g = 0xFF;
    this->color.b = 0xFF;
    this->color.a = 0xFF;
}

void GolFontBase::measureGlyphs(const char* name) {
    u8* addr;
    s32 pitch;
    u32 i;
    s32 x;

    s32* ref = new s32[this->height];
    if (ref == NULL) {
        __assert("", NULL, 0, NULL);
    }
    gFontTexturePtr->lock(&addr, &pitch, LOCK_READ);
    readReferenceColumn(ref, addr, pitch);
    s32 r = countSeparatorColumns(ref, addr, pitch, 0);
    this->spaceWidth = r;
    this->glyphs[0].x = 0;
    this->glyphs[0].width = this->spaceWidth;
    x = r + 1;
    for (i = 1; i < this->glyphCount; i++) {
        if (i != 1) {
            x += countSeparatorColumns(ref, addr, pitch, x);
        }
        this->glyphs[i].x = x;
        this->glyphs[i].width = countGlyphColumns(ref, addr, pitch, x);
        if (this->glyphs[i].width == 0) {
            char buf[256];
            sprintf(buf, "Incomplete font image: %s\nmissing character %x\n", name, this->glyphs[i].charCode);
            __assert("", NULL, 0, NULL);
        }
        x += this->glyphs[i].width;
    }
    gFontTexturePtr->unlock();
    delete[] ref;
}

void GolFontBase::readReferenceColumn(s32* buf, u8* addr, s32 pitch) {
    u16 depth = gFontTexturePtr->hdr.bitDepth;
    u32 i;

    if (depth == 4) {
        for (i = 0; i < this->height; i++, addr += pitch) {
            buf[i] = *addr >> 4;
        }
    } else {
        u32 mask = (1 << depth) - 1;
        for (i = 0; i < this->height; i++, addr += pitch) {
            buf[i] = (addr[0] | (addr[1] << 8) | (addr[2] << 16) | (addr[3] << 24)) & mask;
        }
    }
}

s32 GolFontBase::countGlyphColumns(s32* ref, u8* addr, s32 pitch, s32 x) {
    u32 nibbles = gFontTexturePtr->hdr.bitDepth >> 2;
    u32 pos = x * nibbles;
    u32 off = pos >> 1;
    u32 i = x;
    u8* p = &addr[off];

    while (1) {
        if (i >= gFontTexturePtr->width) {
            break;
        }
        if (isSeparatorColumn(ref, p, pitch, pos & 1)) {
            break;
        }
        pos += nibbles;
        off = pos >> 1;
        p = &addr[off];
        i++;
    }
    return i - x;
}

s32 GolFontBase::countSeparatorColumns(s32* ref, u8* addr, s32 pitch, s32 x) {
    u32 nibbles = gFontTexturePtr->hdr.bitDepth >> 2;
    u32 pos = x * nibbles;
    u32 off = pos >> 1;
    u32 i = x;
    u8* p = &addr[off];

    while (1) {
        if (i >= gFontTexturePtr->width) {
            break;
        }
        if (!isSeparatorColumn(ref, p, pitch, pos & 1)) {
            break;
        }
        pos += nibbles;
        off = pos >> 1;
        p = &addr[off];
        i++;
    }
    return i - x;
}

// Whether a column of the font image equals the reference column (the one read at x 0).
s32 GolFontBase::isSeparatorColumn(s32* ref, u8* addr, s32 pitch, s32 lowNibble) {
    u32 y;
    u32 b;
    u8 pixel;
    s32 expected;
    u32 shift;
    u32 bytes;
    u16 bpp = gFontTexturePtr->hdr.bitDepth;

    switch (bpp) {
    case 4:
        if (lowNibble) {
            for (y = 0; y < this->height; y++) {
                pixel = *addr & 0xF;
                expected = ref[y];
                if (pixel != expected) {
                    return 0;
                }
                addr += pitch;
            }
        } else {
            for (y = 0; y < this->height; y++) {
                pixel = (*addr >> 4) & 0xF;
                expected = ref[y];
                if (pixel != expected) {
                    return 0;
                }
                addr += pitch;
            }
        }
        return 1;
    default:
        bytes = bpp >> 3;
        for (y = 0; y < this->height; y++) {
            shift = 0;
            for (b = 0; b < bytes; b++) {
                pixel = addr[b];
                if (pixel != (((u32)ref[y] >> shift) & 0xFF)) {
                    return 0;
                }
                shift += 8;
            }
            addr += pitch;
        }
        break;
    }
    return 1;
}

void GolFontBase::packStrips(GolRenderDevice* device, GolSurfaceFormat* format) {
    u32 depth = format->bitDepth;
    u32 x;
    u32 y;
    u32 i;
    u32 lastCount;
    u32 placed;
    s32 bits;
    s32 round;

    this->stripHeight = device->getMaxTextureHeight(depth);
    if (this->stripHeight > 256) {
        this->stripHeight = 256;
    }
    if (device->needsPow2Textures()) {
        this->stripWidth = device->getMaxTextureWidth(depth);
        if (this->stripWidth > 256) {
            this->stripWidth = 256;
        }
    } else {
        this->stripWidth = this->stripHeight;
    }
    if (this->height > this->stripHeight) {
        __assert("", NULL, 0, NULL);
    }

    y = 0;
    x = 0;
    lastCount = 0;
    this->stripCount = 0;
    for (i = 0; i < this->glyphCount; i++) {
        if (this->stripWidth < this->glyphs[i].width) {
            __assert("", NULL, 0, NULL);
        }
        if (this->stripWidth < x + this->glyphs[i].width) {
            y += this->height;
            x = 0;
            if (this->stripHeight < y + this->height) {
                lastCount = 0;
                this->stripCount++;
                y = 0;
            }
        }
        lastCount++;
        this->glyphs[i].stripX = x;
        this->glyphs[i].stripY = y;
        x += this->glyphs[i].width;
        this->glyphs[i].strip = this->stripCount;
    }

    bits = 0;
    round = 0;
    this->stripCount++;
    this->lastStripHeight = this->height;
    while (this->lastStripHeight >= 2) {
        bits++;
        round |= this->lastStripHeight & 1;
        this->lastStripHeight >>= 1;
    }
    this->lastStripHeight = 1 << (bits + round);
    if (this->lastStripHeight < device->getMinTextureHeight(depth)) {
        this->lastStripHeight = device->getMinTextureHeight(depth);
    }
    this->lastStripWidth = this->lastStripHeight;

    placed = 0;
    while (1) {
        y = 0;
        x = 0;
        for (i = this->glyphCount - lastCount; i < this->glyphCount; i++) {
            if (this->lastStripWidth < this->glyphs[i].width) {
                break;
            }
            if (this->lastStripWidth < x + this->glyphs[i].width) {
                y += this->height;
                x = 0;
                if (this->lastStripHeight < y + this->height) {
                    break;
                }
            }
            this->glyphs[i].stripX = x;
            this->glyphs[i].stripY = y;
            placed++;
            x += this->glyphs[i].width;
        }
        if (placed >= lastCount) {
            break;
        }
        this->lastStripHeight *= 2;
        if (device->getMaxTextureHeight(depth) < this->lastStripHeight) {
            this->lastStripHeight = device->getMaxTextureHeight(depth);
        }
        this->lastStripWidth *= 2;
        if (device->getMaxTextureWidth(depth) < this->lastStripWidth) {
            this->lastStripWidth = device->getMaxTextureWidth(depth);
        }
        placed = 0;
    }
}

void GolFontBase::blitGlyphs() {
    GolRect rect;
    u8* addr;
    s32 pitch;
    s32 ch = 0;

    GolSurface* src = this->getStrip(ch);
    rect.top = 0;
    rect.bottom = this->height;
    gFontTexturePtr->lock(&addr, &pitch, LOCK_READ);
    src->lock(&addr, &pitch, LOCK_WRITE);

    for (u32 i = 0; i < this->glyphCount; i++) {
        if (this->glyphs[i].strip != ch) {
            src->unlock();
            ch = this->glyphs[i].strip;
            src = this->getStrip(ch);
            src->lock(&addr, &pitch, LOCK_WRITE);
        }
        rect.left = this->glyphs[i].x;
        rect.right = rect.left + this->glyphs[i].width;
        src->blit(this->glyphs[i].stripX, this->glyphs[i].stripY, &sFontTexture, &rect);
    }
    src->unlock();
    gFontTexturePtr->unlock();
}

void GolFontBase::measureString(GolString* str, s32* width, s32* height) {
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
        *height = this->height;
    }
    if (width != NULL) {
        u32 i;
        s32 w = 0;
        u32 len = str->size();
        for (i = 0; i < len; i++) {
            if (*str->charAt(i) == ' ') {
                w += this->spaceWidth + this->spacing;
            } else {
                w += this->glyphs[findGlyph(*str->charAt(i))].width + this->spacing;
            }
        }
        w -= this->spacing;
        if (w < 0) {
            *width = 0;
        } else {
            *width = w;
        }
    }
}

void GolFontBase::measureCString(u8* str, s32* width, s32* height) {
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
        *height = this->height;
    }
    if (width != NULL) {
        u32 i;
        s32 w = 0;
        u32 len = strlen((char*)str);
        for (i = 0; i < len; i++) {
            if (str[i] == ' ') {
                w += this->spaceWidth + this->spacing;
            } else {
                w += this->glyphs[findGlyph(str[i])].width + this->spacing;
            }
        }
        w -= this->spacing;
        if (w < 0) {
            *width = 0;
        } else {
            *width = w;
        }
    }
}

// x rounded down / up to a whole number.
static inline f32 floorToInt(f32 x) {
    f32 t = (s32)x;
    if (x < t) {
        t -= 1.0f;
    }
    return t;
}

static inline f32 ceilToInt(f32 x) {
    f32 t = (s32)x;
    if (t < x) {
        t += 1.0f;
    }
    return t;
}

// The size of str broken into lines of at most maxWidth (at words, or inside a word too long for one).
void GolFontBase::measureWrapped(GolString* str, s32 maxWidth, s32 lineGap, f32 sx, f32 sy, u32* outWidth, s32* outHeight) {
    u8 newLine = 1;
    u32 pos;
    u32 len;
    u32 lineW;
    u32 wordStart;
    u32 wordW;
    u16 ch;
    s32 d;

    *outHeight = 0;
    *outWidth = 0;
    if (str == NULL || (len = str->size()) == 0) {
        return;
    }
    if (lineGap < 0) {
        *outHeight = (s32)ceilToInt(-lineGap * sy);
    }
    maxWidth = (s32)floorToInt(maxWidth / sx);
    lineGap = (s32)ceilToInt(sy * (lineGap + this->height));
    *outHeight += lineGap;

    for (pos = 0; pos < len;) {
        lineW = 0;
        if (!newLine) {
            while (*str->charAt(pos) == ' ') {
                pos++;
            }
        }
        newLine = 0;
        wordStart = pos;
        wordW = 0;
        while (maxWidth >= lineW && pos < len && *str->charAt(pos) != '\n' && *str->charAt(pos) != '\r') {
            ch = *str->charAt(pos);
            if (ch == ' ') {
                if (wordW != 0 && *str->charAt(pos - 1) != ' ') {
                    wordStart = pos;
                    wordW = 0;
                }
                d = this->spaceWidth + this->spacing;
            } else {
                d = this->glyphs[findGlyph(ch)].width + this->spacing;
            }
            pos++;
            wordW += d;
            lineW += d;
        }
        if (maxWidth < lineW) {
            if (wordW == lineW) {
                wordStart++;
                while (maxWidth < lineW && wordStart < pos) {
                    pos--;
                    ch = *str->charAt(pos);
                    if (ch == ' ') {
                        lineW -= this->spaceWidth + this->spacing;
                    } else {
                        lineW -= this->glyphs[findGlyph(ch)].width + this->spacing;
                    }
                }
            } else {
                pos = wordStart;
                lineW -= wordW;
            }
        }
        lineW -= this->spacing;
        if (*outWidth < lineW) {
            *outWidth = lineW;
        }
        if (*str->charAt(pos) == '\r') {
            pos++;
            newLine = 1;
        }
        if (*str->charAt(pos) == '\n') {
            pos++;
            newLine = 1;
        }
        if (pos < len) {
            *outHeight += lineGap;
        }
    }
    if (this->spacing < 0) {
        *outWidth -= this->spacing;
    }
    *outWidth = (s32)ceilToInt(sx * *(s32*)outWidth);
}

void GolFontBase::drawWrapped(GolString* str, GolRenderDevice* device, s32 x, s32 y, s32 maxWidth, s32 lineGap, f32 sx,
                              f32 sy, GolRect* clip, s32 arg10, s32 align) {
    u32 len;
    u32 pos;
    u32 lineW;
    u32 lineStart;
    u32 wordStart; // then the index into the run of glyphs drawn
    u32 wordW;     // then the length of that run
    u16 ch;
    s32 d;
    s32 cx;
    u8 newLine = 1;

    if (str->size() == 0) {
        return;
    }
    maxWidth = (s32)floorToInt(maxWidth / sx);
    lineGap = (s32)ceilToInt(sy * (lineGap + this->height));

    len = str->size();
    if (len == 0) {
        return;
    }
    for (pos = 0; pos < len;) {
        lineW = 0;
        if (!newLine) {
            while (*str->charAt(pos) == ' ') {
                pos++;
            }
        }
        newLine = 0;
        lineStart = pos;
        wordStart = pos;
        wordW = 0;
        while (maxWidth >= lineW && pos < len && *str->charAt(pos) != '\n' && *str->charAt(pos) != '\r') {
            ch = *str->charAt(pos);
            if (ch == ' ') {
                if (wordW != 0 && *str->charAt(pos - 1) != ' ') {
                    wordStart = pos;
                    wordW = 0;
                }
                d = this->spaceWidth + this->spacing;
            } else {
                d = this->glyphs[findGlyph(ch)].width + this->spacing;
            }
            pos++;
            wordW += d;
            lineW += d;
        }
        if (maxWidth < lineW) {
            if (wordW == lineW) {
                wordStart++;
                while (maxWidth < lineW && wordStart < pos) {
                    pos--;
                    ch = *str->charAt(pos);
                    if (ch == ' ') {
                        lineW -= this->spaceWidth + this->spacing;
                    } else {
                        lineW -= this->glyphs[findGlyph(ch)].width + this->spacing;
                    }
                }
            } else {
                pos = wordStart;
                lineW -= wordW;
            }
        }
        cx = x;
        if (align == 1 && lineW < maxWidth) {
            cx += (maxWidth - lineW) >> 1;
        }
        while (lineStart < pos) {
            wordW = pos - lineStart;
            if (wordW > 128) {
                wordW = 128;
            }
            for (wordStart = 0; wordStart < wordW; wordStart++) {
                sGlyphIndexBuf[wordStart] = findGlyph(*str->charAt(lineStart));
                lineStart++;
            }
            cx = drawGlyphs(wordW, device, cx, y, sx, sy, clip, arg10);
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

// The index of ch in the sorted glyph table; 0 when the font has none.
s32 GolFontBase::findGlyph(u16 ch) {
    s32 lo = 0;
    s32 hi = this->glyphCount - 1;
    s32 mid;

    for (mid = this->glyphCount >> 1; lo <= hi; mid = (lo + hi) >> 1) {
        if (this->glyphs[mid].charCode == ch) {
            break;
        }
        if (ch < this->glyphs[mid].charCode) {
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

void GolFontBase::drawCString(u8* str, GolRenderDevice* device, s32 x, s32 y, f32 sx, f32 sy, GolRect* clip,
                                s32 arg8) {
    u8* s = str;
    while (*s != 0) {
        u32 n = 0;
        while (*s != 0 && n < 128) {
            sGlyphIndexBuf[n] = findGlyph(*s);
            n++;
            s++;
        }
        x = drawGlyphs(n, device, x, y, sx, sy, clip, arg8);
    }
}

void GolFontBase::drawString(GolString* str, GolRenderDevice* device, s32 x, s32 y, f32 sx, f32 sy, GolRect* clip,
                             s32 arg8) {
    u32 len = (u16)(str->length - str->start);
    if (len != 0) {
        u32 start = 0;
        u32 remaining = len;
        while (remaining != 0) {
            u32 n;
            if (remaining > 128) {
                n = 128;
                remaining -= 128;
            } else {
                n = remaining;
                remaining = 0;
            }
            for (u32 k = 0; k < n; k++) {
                sGlyphIndexBuf[k] = findGlyph(*str->charAt(start + k));
            }
            x = drawGlyphs(n, device, x, y, sx, sy, clip, arg8);
            start += n;
        }
    }
}

int Font_CompareGlyphs(const void* a, const void* b) {
    u16 x = ((const GolFontBase_Glyph*)a)->charCode;
    u16 y = ((const GolFontBase_Glyph*)b)->charCode;
    if (x > y) {
        return 1;
    }
    if (x == y) {
        return 0;
    }
    return -1;
}

void Font_SetHeap(s32 heap) {
    gFontHeap = heap;
}

void GolFontBase::drawInBox(GolString* str, GolRenderDevice* device, s32 x, s32 y, f32 width, f32 height,
                            GolRect* clip, s32 arg8) {
    s32 w;

    if (str->size() != 0) {
        measureString(str, &w, NULL);
        f32 sx = width / w;
        f32 sy = height / this->height;
        drawString(str, device, x, y, sx, sy, clip, arg8);
    }
}

s32 GolFontBase::getClipRect(GolRenderDevice* device, GolRect* clip, GolRect* out) {
    if (clip == NULL) {
        out->left = 0;
        out->right = device->getSurface()->width;
        out->top = 0;
        out->bottom = device->getSurface()->height;
    } else {
        if (clip->right <= 0) {
            return 0;
        }
        if (clip->left >= device->getSurface()->width) {
            return 0;
        }
        if (clip->bottom <= 0) {
            return 0;
        }
        if (clip->top >= device->getSurface()->height) {
            return 0;
        }
        if (clip->left < 0) {
            out->left = 0;
        } else {
            out->left = clip->left;
        }
        if (clip->top < 0) {
            out->top = 0;
        } else {
            out->top = clip->top;
        }
        if (device->getSurface()->width < clip->right) {
            out->right = device->getSurface()->width;
        } else {
            out->right = clip->right;
        }
        if (device->getSurface()->height < clip->bottom) {
            out->bottom = device->getSurface()->height;
        } else {
            out->bottom = clip->bottom;
        }
    }
    return 1;
}

// Clips the glyph rectangle dst to box, cutting src (scaled by sx, sy) by the same overhang.
void Font_ClipGlyph(void* arg0, GolRect* box, GolRect* src, GolRect* dst, f32 sx, f32 sy) {
    if (box->bottom < dst->bottom) {
        s32 d = dst->bottom - box->bottom;
        dst->bottom -= d;
        src->bottom -= (s32)(sy * d);
    }
    if (box->top > dst->top) {
        s32 d = box->top - dst->top;
        dst->top += d;
        src->top += (s32)(sy * d);
    }
    if (box->right < dst->right) {
        s32 d = dst->right - box->right;
        dst->right -= d;
        src->right -= (s32)(sx * d);
    }
    if (box->left > dst->left) {
        s32 d = box->left - dst->left;
        dst->left += d;
        src->left += (s32)(sx * d);
    }
}

s32 GolFontBase::drawGlyphs(u32 count, GolRenderDevice* device, s32 x, s32 y, f32 sx, f32 sy, GolRect* clip,
                            s32 arg8) {
    GolRect src;
    GolRect dst;
    GolRect box;
    s32 cx = 0;
    s32 bottom;
    f32 gap;
    f32 invSx;
    f32 invSy;
    f32 fx;
    f32 w;
    u32 strip;
    u32 k;
    u32 g;
    s32 started;

    if (sx <= 0.0f || sy <= 0.0f) {
        return x;
    }
    if (!getClipRect(device, clip, &box)) {
        return x;
    }
    if (box.right < x || box.bottom < y) {
        return x;
    }
    bottom = y + (s32)(sy * this->height);
    if (bottom < box.top) {
        return x;
    }
    gap = sx * this->spacing;
    invSx = 1.0f / sx;
    invSy = 1.0f / sy;
    this->beginDraw(device, count);
    for (strip = 0; strip < this->stripCount; strip++) {
        started = 0;
        cx = x;
        fx = cx;
        for (k = 0; k < count; k++) {
            g = sGlyphIndexBuf[k];
            dst.left = cx;
            if (dst.left >= box.right) {
                break;
            }
            w = sx * this->glyphs[g].width;
            dst.right = cx + (s32)w;
            fx += w + gap;
            cx = (s32)fx;
            if (this->glyphs[g].strip != strip || dst.right < box.left) {
                continue;
            }
            dst.top = y;
            dst.bottom = bottom;
            src.left = this->glyphs[g].stripX;
            src.top = this->glyphs[g].stripY;
            src.right = src.left + this->glyphs[g].width;
            src.bottom = src.top + this->height;
            Font_ClipGlyph(this, &box, &src, &dst, invSx, invSy);
            if (!started) {
                this->selectStrip(strip);
                started = 1;
            }
            this->drawGlyph(&src, &dst);
        }
    }
    this->endDraw();
    return cx;
}
