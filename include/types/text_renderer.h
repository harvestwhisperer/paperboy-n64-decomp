#ifndef TEXT_RENDERER_H
#define TEXT_RENDERER_H

#include "common.h"
#include "types/vector.h"

class WorldObject;
class GameObject;
class WorldObjectFactory;
struct N64MaterialSet;
class N64TextureSet;
struct GolModelMaterialTable;

// One glyph entry of a font table (gMainFontGlyphs, gTitleFontGlyphs, gPaperFontGlyphs): the glyph's index in
// the font's images (-1: none), its width in tenths of the scale, and a third byte.
struct TextRenderer_Glyph {
    /* 0x0 */ s8 index;
    /* 0x1 */ u8 width;
    /* 0x2 */ u8 unk2;
};

// TextRenderer::fonts bits.
#define TEXTFONT_MAIN 0x1
#define TEXTFONT_TITLE 0x2
#define TEXTFONT_PAPER 0x4

// text_renderer's text drawer (every game state makes one; gTextRenderer while it lives): three fonts
// (`font` 0..2, each with a glyph table and its images), a scale (`scale`, the width of 10
// units of a glyph's width) and the "FU*" colour tags its text may carry ("%C" starts a line).
// A glyph is drawn by the world object of the current colour (`objs`, made from the
// gTextColorNames descriptions) with the glyph's material table, placed in the frame of the
// object the text belongs to (`dev`, a GameObject).
class TextRenderer {
  public:
    /* 0x000 */ WorldObject** objs;          // one per colour (color), gTextColorNames
    /* 0x004 */ WorldObjectFactory* factory; // gWorldObjectFactory
    /* 0x008 */ f32 scale;
    /* 0x00C */ s32 align;  // alignment: 0 from x, 1 centred (when wider than 1), 2 ending at x
    /* 0x010 */ s32 font;
    /* 0x014 */ s32 color; // colour of the next text
    /* 0x018 */ s32 fonts; // the fonts loaded: 1 main, 2 title, 4 paper
    /* 0x01C */ N64MaterialSet* mainMaterials;  // "mfonts.mdf"
    /* 0x020 */ N64TextureSet* mainTextures;
    /* 0x024 */ N64MaterialSet* paperMaterials; // "nfonts.mdf"
    /* 0x028 */ N64TextureSet* paperTextures;
    /* 0x02C */ N64MaterialSet* titleMaterials; // "tfonts.mdf"
    /* 0x030 */ N64TextureSet* titleTextures;
    /* 0x034 */ GolModelMaterialTable* images0[64]; // font 0's glyph materials
    /* 0x134 */ GolModelMaterialTable* images2[64]; // font 2's (47 used)
    /* 0x234 */ GolModelMaterialTable* images1[64]; // font 1's (47 used)

    s8 getGlyphIndex(s8 ch);                     // the glyph's index
    void drawShadowed(const char* str, void* dev, f32 x, f32 y, f32 size);
    void drawChar(u8 ch, void* dev, s16 i, f32 width, f32 x, f32 y, f32 offset, f32 extra);
    void drawCharAtObject(u8 ch, GameObject* owner, s16 i, f32 len, Mat3f* rot);
    void drawFormatted(const char* str, void* dev, f32 x, f32 y, f32 size, s32 a6);
    s32 countLines(const char* str);          // number of lines
    s32 getFont();
    f32 getWidth(const char* str);          // the width of a string
    GolModelMaterialTable* getGlyphImage(char ch);  // the glyph's image
    void drawClipped(const char* str, void* dev, f32 x, f32 y, f32 lo, f32 hi);
    f32 getGlyphBearing(s8 ch);
    f32 getAdvance(char ch);                     // the advance of a glyph
    void draw(const char* str, void* dev, f32 x, f32 y, f32 extra);
    void drawAtObject(const char* str, GameObject* owner, Mat3f* rot);
    ~TextRenderer();
    TextRenderer();

    void init(s32 unused, s32 fonts);
    void release();
};
SIZE_ASSERT(TextRenderer, 0x334);

#endif
