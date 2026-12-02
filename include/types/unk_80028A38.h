#ifndef UNK_80028A38_H
#define UNK_80028A38_H

#include "common.h"
#include "types/gol_surface_format.h"
#include "types/gol_texture.h"
#include "types/surface/color.h"

// What Unk_80028A38::vfunc1 reports about texture i.
struct Unk_80028A38_Info {
    /* 0x00 */ s32 width;
    /* 0x04 */ s32 height;
    /* 0x08 */ GolSurfaceFormat format;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ u16 flags;
    /* 0x26 */ ColorRGBA color;
};
SIZE_ASSERT(Unk_80028A38_Info, 0x2C);

// A source of texture images for Unk_800023D0 (instead of image files): seen only through
// pointers (Unk_800023D0::source).
class Unk_80028A38 {
  public:
    virtual void vfunc1(s32 idx, Unk_80028A38_Info* info) = 0;
    virtual void vfunc2(s32 idx, s32 arg2, GolTexture* tex) = 0;
};

#endif
