#ifndef SURFACE_COLOR_H
#define SURFACE_COLOR_H

#include "common.h"

struct ColorRGBA {
    u8 r, g, b, a;
};

// A colour with a constructor (opaque white) and a by-value setter; seg3 constructs them in
// object arrays (readAmbients) and sets them from packed RGBA words (build).
class PackedColor {
  public:
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;

    PackedColor();
    void set(PackedColor c);
};
SIZE_ASSERT(PackedColor, 0x4);

#endif
