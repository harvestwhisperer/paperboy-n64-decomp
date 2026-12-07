#ifndef CINEMA_TEXT_H
#define CINEMA_TEXT_H

// The vtable stays asm (INCLUDE_RODATA in cinema_text) while the constructor and destructor wait
// for their names: this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/cinema_screen_element.h"
#include "types/gol_string.h"

struct GolFontBase;

// The text scene element (cinema_text, vtable D_80129D10, ": Unable to find font"): draws a text
// with the device's font `name`, either its own (token 0x41) or entry `unk6C` of the cinema
// player's string table `unk50` (token 0x40).
class CinemaText : public CinemaScreenElement {
  public:
    /* 0x58 */ GolString string;  // the string-table entry
    /* 0x64 */ char* text;        // token 0x41
    /* 0x68 */ GolFontBase* font;
    /* 0x6C */ s32 unk6C;         // the entry in string table unk50

    CinemaText();
    ~CinemaText();  // func_801335D4
    virtual void measure(s32* width, s32* height);
    virtual void drawContent(GolRenderDevice* dev, s32 x, s32 y, s32 w, s32 h, f32 scaleX, f32 scaleY);

    void parseText(GolFileParser* parser, CinemaScene* player, GolRenderDevice* dev);
    void resetText();
    void bindText(CinemaScene* player, GolRenderDevice* dev);
    void initText();
};
SIZE_ASSERT(CinemaText, 0x70);

#endif
