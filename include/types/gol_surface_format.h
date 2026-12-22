#ifndef GOL_SURFACE_FORMAT_H
#define GOL_SURFACE_FORMAT_H

#include "common.h"

// The channel masks of the RDP's 16-bit RGBA (5551) pixels and TLUT entries.
#define RGBA16_RED 0xF800
#define RGBA16_GREEN 0x7C0
#define RGBA16_BLUE 0x3E
#define RGBA16_ALPHA 0x1

class GolSurfaceFormat {
  public:
    /* 0x00 */ u32 maskRed;
    /* 0x04 */ u32 maskGreen;
    /* 0x08 */ u32 maskBlue;
    /* 0x0C */ u32 maskAlpha;
    /* 0x10 */ u32 maskIntensity;
    /* 0x14 */ u16 paletteMask;
    /* 0x16 */ u16 bitDepth;

    GolSurfaceFormat()
        : maskRed(0), maskGreen(0), maskBlue(0), maskAlpha(0),
          maskIntensity(0), paletteMask(0), bitDepth(0) {
    }

    u32 packColor(const u8* rgba);
    void unpackColor(u32 pixel, u8* rgba);

    s32 ctzPaletteMask();
    s32 ctzMaskIntensity();
    s32 ctzMaskAlpha();
    s32 ctzMaskBlue();
    s32 ctzMaskGreen();
    s32 ctzMaskRed();

    s32 bitWidthPaletteMask();
    s32 bitWidthMaskIntensity();
    s32 bitWidthMaskAlpha();
    s32 bitWidthMaskBlue();
    s32 bitWidthMaskGreen();
    s32 bitWidthMaskRed();
};

#endif
