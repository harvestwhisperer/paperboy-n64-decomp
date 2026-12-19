#ifndef GOL_FONT_BASE_H
#define GOL_FONT_BASE_H

#include "common.h"
#include "types/gol_surface.h"
#include "types/surface/color.h"

class GolString;
class GolRenderDevice;

// The font image's name at 0x2C: read as two aligned words, or copied as 8 unaligned bytes.
struct GolFontBase_Coords {
    /* 0x0 */ s32 x;
    /* 0x4 */ s32 y;
};

struct Bytes8 {
    u8 b[8];
};

union GolFontBase_Pos {
    GolFontBase_Coords coords;
    Bytes8 raw;
};

// One glyph of the font's table (sorted by character code).
struct GolFontBase_Glyph {
    /* 0x0 */ u16 charCode; // character code
    /* 0x2 */ u16 x; // x in the font image
    /* 0x4 */ u16 strip; // source surface index (getStrip)
    /* 0x6 */ u16 stripX;
    /* 0x8 */ u16 stripY;
    /* 0xA */ u16 width; // glyph width
};
SIZE_ASSERT(GolFontBase_Glyph, 0xC);

struct GolFontBase_DrawPos {
    /* 0x0 */ GolFontBase_Coords xy;
    /* 0x8 */ s8 flag;
};

struct GolFontBase {
    /* 0x00 */ s32 stripCount;
    /* 0x04 */ u32 stripWidth;
    /* 0x08 */ u32 stripHeight;
    /* 0x0C */ u32 lastStripWidth;
    /* 0x10 */ u32 lastStripHeight;
    /* 0x14 */ s32 spaceWidth;
    /* 0x18 */ s32 height;
    /* 0x1C */ s32 spacing;
    /* 0x20 */ u32 glyphCount;
    /* 0x24 */ GolFontBase_Glyph* glyphs;
    /* 0x28 */ u32 flags;
    /* 0x2C */ GolFontBase_Pos imageName;
    /* 0x34 */ ColorRGBA colorKey;
    /* 0x38 */ ColorRGBA color;
    /* 0x3C */ // vptr

    GolFontBase();
    // Builds the font from the image file `name`.
    virtual void build(const char* name, GolRenderDevice* device);
    // Creates the glyph surfaces in the device's format.
    virtual void createStrips(GolRenderDevice* device, GolSurfaceFormat* format) = 0;
    virtual GolSurface* getStrip(s32 idx) = 0;
    // Drawing: begin a string of numChars glyphs, select surface idx, draw a glyph, end.
    virtual void beginDraw(GolRenderDevice* device, u32 numChars) = 0;
    virtual void selectStrip(s32 idx) = 0;
    virtual void drawGlyph(GolRect* src, GolRect* dst) = 0;
    virtual void endDraw() = 0;
    virtual ~GolFontBase();
    virtual void free();

    void measureGlyphs(const char* name);
    s32 isSeparatorColumn(s32* ref, u8* addr, s32 pitch, s32 lowNibble);
    void packStrips(GolRenderDevice* device, GolSurfaceFormat* format);
    void blitGlyphs();
    void measureWrapped(GolString* str, s32 maxWidth, s32 lineGap, f32 sx, f32 sy, u32* outWidth, s32* outHeight);
    void drawWrapped(GolString* str, GolRenderDevice* device, s32 x, s32 y, s32 maxWidth, s32 lineGap, f32 sx, f32 sy,
                       GolRect* clip, s32 arg10, s32 align);
    void drawInBox(GolString* str, GolRenderDevice* device, s32 x, s32 y, f32 width, f32 height, GolRect* clip,
                       s32 arg8);
    s32 getClipRect(GolRenderDevice* device, GolRect* clip, GolRect* out);
    s32 drawGlyphs(u32 count, GolRenderDevice* device, s32 x, s32 y, f32 sx, f32 sy, GolRect* clip, s32 arg8);
    void drawString(GolString* str, GolRenderDevice* device, s32 x, s32 y, f32 sx, f32 sy, GolRect* clip,
                       s32 arg8);
    void drawCString(u8* str, GolRenderDevice* device, s32 x, s32 y, f32 sx, f32 sy, GolRect* clip,
                       s32 arg8);
    s32 findGlyph(u16 ch);
    void measureCString(u8* str, s32* width, s32* height);
    void measureString(GolString* str, s32* width, s32* height);
    s32 countSeparatorColumns(s32* ref, u8* addr, s32 pitch, s32 x);
    s32 countGlyphColumns(s32* ref, u8* addr, s32 pitch, s32 x);
    void readReferenceColumn(s32* buf, u8* addr, s32 pitch);
    void allocGlyphs(s32 arg1);
    void createFromString(const char* name, GolRenderDevice* device, u8* color, GolString* str, s32 count);
    void createFromCString(const char* name, GolRenderDevice* device, u8* color, u8* str, s32 count);
    void createFromTable(GolRenderDevice* device, GolString* str, s32 count);
    void reset();
    void getColor(ColorRGBA* arg1);
    void setColor(ColorRGBA* arg1);
    s32 isColorKeyed();
    void setSpacing(s32 arg1);
    s32 getSpacing();
    s32 isBuilt();
    s32 getHeight();
    void setImageName(Bytes8* arg1);
    void setColorKey(ColorRGBA* arg1);
    void setFlags(u16 arg1);
};
SIZE_ASSERT(GolFontBase, 0x40);

#endif
