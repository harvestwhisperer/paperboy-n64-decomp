#ifndef N64_FONT_H
#define N64_FONT_H

#include "common.h"
#include "types/gol_font_base.h"
#include "types/n64_texture.h"
#include "PR/gbi.h"

// The N64 font: its glyph surfaces are N64Texture textures, drawn as RDP texture rectangles
// into a display list reserved from the device's (n64_font).
class N64Font : public GolFontBase {
  public:
    /* 0x40 */ N64Texture* surfaces;
    /* 0x44 */ GolRenderDevice* device;
    /* 0x48 */ Gfx* dlStart;
    /* 0x4C */ Gfx* dl;

    N64Font();
    virtual void createStrips(GolRenderDevice* device, GolSurfaceFormat* format);
    virtual GolSurface* getStrip(s32 idx);
    virtual void beginDraw(GolRenderDevice* device, u32 numChars);
    virtual void selectStrip(s32 idx);
    virtual void drawGlyph(GolRect* src, GolRect* dst);
    virtual void endDraw();
    virtual ~N64Font();
    virtual void free();
};
SIZE_ASSERT(N64Font, 0x50);

#endif
