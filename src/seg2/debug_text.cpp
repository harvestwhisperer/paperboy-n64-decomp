#include "common.h"
#include "types/app.h"
#include "types/game.h"
#include "types/gol_font_base.h"
#include "types/render/gol_render_device.h"
#include "types/n64_font_set.h"
#include "types/debug_text.h"
#include "src/main/pak_note_name.h"
#include "src/seg2/debug_text.h"
#include "src/seg2/track_obj_manager.h"

DebugText* gDebugText = NULL;

// Inlined into loadFont; defined first, so its literal heads the TU's .rodata.
static inline void loadFonts(N64FontSet* fonts, GolRenderDevice* device) {
    fonts->load(device, "game.fdb", 1);
}

DebugText::DebugText() {
    device = NULL;
    gDebugText = this;
}

DebugText::~DebugText() {
    gDebugText = NULL;
}

// Loads "game.fdb" through the platform's font table and takes its first font.
void DebugText::loadFont() {
    platform = gGameContextPtr->app->platform;
    device = gTrackObjManager->device;
    fonts = platform->createFontSet();
    loadFonts(fonts, device);
    font = fonts->getFont(0);
    home();
}

void DebugText::unloadFont() {
    platform->destroyFontSet(fonts);
    device = NULL;
}

// Draws text at (x, y).
void DebugText::printAt(const char* text, s32 x, s32 y) {
    char buf[64];
    strcpy(buf, text);
    device->drawCString(buf, font, x, y, 1.0f, 1.0f, 0, 0);
}

// Draws a line of text at x 20 and moves down a line.
void DebugText::printLine(const char* text) {
    s32 lineY = y;
    char buf[64];
    strcpy(buf, text);
    device->drawCString(buf, font, 20, lineY, 1.0f, 1.0f, 0, 0);
    y += 16;
}

void DebugText::home() {
    y = 20;
}
