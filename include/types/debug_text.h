#ifndef DEBUG_TEXT_H
#define DEBUG_TEXT_H

#include "common.h"

class N64Platform;
class N64FontSet;
class GolRenderDevice;
struct GolFontBase;

// The game session's debug text (debug_text): lines drawn with the first font of "game.fdb", one
// below the other. Its one instance is gDebugText.
class DebugText {
  public:
    /* 0x00 */ N64Platform* platform;
    /* 0x04 */ GolRenderDevice* device;
    /* 0x08 */ N64FontSet* fonts;
    /* 0x0C */ GolFontBase* font;
    /* 0x10 */ s32 y;  // the next line's

    DebugText();
    ~DebugText();

    void home();
    void printLine(const char* text);
    void printAt(const char* text, s32 x, s32 y);
    void unloadFont();
    void loadFont();
};
SIZE_ASSERT(DebugText, 0x14);

#endif
