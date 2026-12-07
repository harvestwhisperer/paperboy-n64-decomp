#ifndef TEXT_RENDERER_H
#define TEXT_RENDERER_H

#include "common.h"

// One glyph entry of a font table (gMainFontGlyphs, gTitleFontGlyphs, gPaperFontGlyphs): the glyph's index in
// the font's images (-1: none), its width in tenths of the scale, and a third byte.
struct TextRenderer_Glyph {
    /* 0x0 */ s8 index;
    /* 0x1 */ u8 width;
    /* 0x2 */ u8 unk2;
};

// text_renderer's text drawer (every game state makes one; gTextRenderer while it lives): three fonts
// (`font` 0..2, each with a glyph table and 64 images), a scale (`scale`, the width of 10
// units of a glyph's width) and the "FU*" colour tags its text may carry ("%C" starts a line).
class TextRenderer {
  public:
    /* 0x000 */ void** unk0;
    /* 0x004 */ u8 pad4[0x8 - 0x4];
    /* 0x008 */ f32 scale;
    /* 0x00C */ s32 unkC;
    /* 0x010 */ s32 font;
    /* 0x014 */ s32 unk14; // colour of the next text
    /* 0x018 */ s32 unk18;
    /* 0x01C */ s32 unk1C;
    /* 0x020 */ s32 unk20;
    /* 0x024 */ s32 unk24;
    /* 0x028 */ s32 unk28;
    /* 0x02C */ s32 unk2C;
    /* 0x030 */ s32 unk30;
    /* 0x034 */ void* images0[64];
    /* 0x134 */ void* images2[64];
    /* 0x234 */ void* images1[64];

    s8 getGlyphIndex(s8 ch);                     // the glyph's index
    void drawShadowed(const char* str, void* dev, f32 x, f32 y, f32 size);
    void drawChar(u8 ch, void* dev, s16 i, f32 width, f32 x, f32 y, f32 offset, f32 extra);
    void drawCharAtObject(u8 ch, void* dev, s16 i, f32 len, s32 arg);
    void drawFormatted(const char* str, void* dev, f32 x, f32 y, f32 size, s32 a6);
    s32 countLines(const char* str);          // number of lines
    s32 getFont();
    f32 getWidth(const char* str);          // the width of a string
    void* getGlyphImage(s8 ch);                  // the glyph's image
    void drawClipped(const char* str, void* dev, f32 x, f32 y, f32 lo, f32 hi);
    f32 getGlyphBearing(s8 ch);
    f32 getAdvance(s8 ch);                    // the advance of a glyph
    void draw(const char* str, void* dev, f32 x, f32 y, f32 extra);
    void drawAtObject(const char* str, void* dev, s32 arg);
    ~TextRenderer();
    TextRenderer();
};
SIZE_ASSERT(TextRenderer, 0x334);

#endif
