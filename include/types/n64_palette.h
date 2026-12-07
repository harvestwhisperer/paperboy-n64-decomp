#ifndef N64_PALETTE_H
#define N64_PALETTE_H

#include "common.h"
#include "types/gol_surface.h"

struct N64Palette : GolPaletteBase {
    /* 0x04 */ u16* data;
    /* 0x08 */ u32 count;

    void getEntries(u8* dst, s32 start, u32 num);
    void setEntries(ColorRGBA* colors, s32 start, u32 num);
    void getEntry(u8* dst, s32 index);
    void copyFrom(GolPaletteBase* src);
    virtual s32 findColor(u8* color);
    virtual s32 getFirstFree();
    virtual u32 getFreeCount();
    virtual u32 getCount();

    N64Palette();
    virtual ~N64Palette();

    void free();
    void allocate(GolSurfaceFormat* pf);
    u16* getData();
    s32 hasData();

    static void setHeapId(s32 val);
    static s32 getHeapId();
};

#endif // N64_PALETTE_H
