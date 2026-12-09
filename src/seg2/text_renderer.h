#ifndef SRC_SEG2_TEXT_RENDERER_H
#define SRC_SEG2_TEXT_RENDERER_H

#include "common.h"
#include "types/text_renderer.h"

struct TextRenderer_Glyph;

extern "C" {
extern TextRenderer* gTextRenderer;            // the text drawer, while it lives
extern const char* gTextColorNames[7];  // the colour objects' descriptions, "F_BLACK".."F_PURPLE"
extern TextRenderer_Glyph gMainFontGlyphs[124];  // font 0's glyphs, by character
extern TextRenderer_Glyph gTitleFontGlyphs[124];  // font 1's
extern TextRenderer_Glyph gPaperFontGlyphs[124];  // font 2's
void TextRenderer_Init(TextRenderer*, s32, s32);
void TextRenderer_Release(TextRenderer*);
extern TextRenderer* gTextRenderer;
}

#endif
