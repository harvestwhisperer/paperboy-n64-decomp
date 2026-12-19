#ifndef GOL_TEXTURE_SOURCE_H
#define GOL_TEXTURE_SOURCE_H

#include "common.h"
#include "types/gol_surface_format.h"
#include "types/gol_texture.h"
#include "types/surface/color.h"

// What GolTextureSource::getInfo reports about texture i.
struct GolTextureSource_Info {
    /* 0x00 */ s32 width;
    /* 0x04 */ s32 height;
    /* 0x08 */ GolSurfaceFormat format;
    /* 0x20 */ s32 param;
    /* 0x24 */ u16 flags;
    /* 0x26 */ ColorRGBA color;
};
SIZE_ASSERT(GolTextureSource_Info, 0x2C);

// A source of texture images for GolTextureSet (instead of image files): seen only through
// pointers (GolTextureSet::source).
class GolTextureSource {
  public:
    virtual void getInfo(s32 idx, GolTextureSource_Info* info) = 0;
    virtual void readImage(s32 idx, s32 arg2, GolTexture* tex) = 0;
};

#endif
