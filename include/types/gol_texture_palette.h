#ifndef GOL_TEXTURE_PALETTE_H
#define GOL_TEXTURE_PALETTE_H

#include "common.h"
#include "types/gol_surface_format.h"
#include "types/gol_surface.h"

struct PossumInfo {
    u8 pad[0x16];
    u16 bitDepth;
};

struct GolTexturePalette : GolPaletteBase {
    /* 0x04 */ ColorRGBA* data;
    /* 0x08 */ u32 count;

    GolTexturePalette();
    virtual ~GolTexturePalette();

    void getEntries(u8* dst, s32 start, u32 num);
    void setEntries(ColorRGBA* src, s32 start, u32 num);
    void getEntry(u8* dst, s32 index);
    void copyFrom(GolPaletteBase* src);
    s32 findColor(u8* color);
    s32 getFirstFree();
    u32 getFreeCount();
    u32 getCount();

    void free();
    void allocate(GolSurfaceFormat* pf);
    ColorRGBA* getData();
    s32 hasData();

    static void setHeapId(s32 heap);
};

#endif
