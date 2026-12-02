#ifndef SURFACE_TILED_SURFACE_H
#define SURFACE_TILED_SURFACE_H

#include "common.h"
#include "types/gol_surface_format.h"
#include "types/gol_texture.h"
#include "types/surface/color.h"

class GolRenderDevice;

// An image cut into a grid of textures (tiles) small enough for the render device: tile sizes
// come from the device's limits per bit depth; the subclass owns the tiles.
struct TiledSurface {
    /* 0x00 */ s32* tileWidths;  // one per tile column (rowCount entries)
    /* 0x04 */ s32* tileHeights; // one per tile row (colCount entries)
    /* 0x08 */ GolSurfaceFormat format;
    /* 0x20 */ GolRenderDevice* device;
    /* 0x24 */ ColorRGBA colorKey;
    /* 0x28 */ u32 rowCount;
    /* 0x2C */ u32 colCount;
    /* 0x30 */ u32 totalWidth;
    /* 0x34 */ u32 totalHeight;
    /* 0x38 */ s32 flags;
    /* 0x3C */ u16 texFlags; // copied to each tile's GolTexture::flags
    /* 0x3E */ GolTexture_Track name;
    /* 0x46 */ ColorRGBA unk46;
    /* 0x4A */ u8 pad4A[2];
    /* 0x4C */ // vptr

    TiledSurface() asm("__12TiledSurface");
    virtual void vfunc1() = 0;                              // allocates tileWidths
    virtual void vfunc2() = 0;                              // allocates tileHeights
    virtual void vfunc3() = 0;                              // allocates the tiles
    virtual void vfunc4(u32 row, u32 col, GolSurfaceFormat* format) = 0; // sets up one tile
    virtual void vfunc5() asm("func_80019E60");             // loads the image named `name`
    virtual ~TiledSurface();
    virtual void vfunc7() asm("func_8001AEA4");             // resets the fields
    virtual GolTexture* vfunc8(u32 row, u32 col) = 0;       // the tile at (row, col)

    void func_8001A008() asm("func_8001A008");
    void func_8001A470() asm("func_8001A470");
    void func_8001AC14() asm("func_8001AC14");
    u32 func_8001ADA0(u32 min, u32 max, u32 left) asm("func_8001ADA0");
    u32 func_8001AE20(u32 n) asm("func_8001AE20");
    void func_8001AE54() asm("func_8001AE54");
    void func_8001AF64(ColorRGBA* dst) asm("func_8001AF64");
    void func_8001AF7C(ColorRGBA* src) asm("func_8001AF7C");
    void func_8001AF94(u32 row, u32 col, s32* w, s32* h) asm("func_8001AF94");
    void func_8001AFC4() asm("func_8001AFC4");
    void func_8001AFF0() asm("func_8001AFF0");
    void func_8001B008() asm("func_8001B008");
    void func_8001B020() asm("func_8001B020");
    void func_8001B034() asm("func_8001B034");
    void func_8001B04C() asm("func_8001B04C");
    s32 func_8001B064() asm("func_8001B064");
    s32 func_8001B070() asm("func_8001B070");
    s32 func_8001B07C() asm("func_8001B07C");
    s32 func_8001B088() asm("func_8001B088");
    s32 func_8001B094() asm("func_8001B094");
    s32 func_8001B0A0() asm("func_8001B0A0");
    s32 func_8001B0B0() asm("func_8001B0B0");
    void func_8001B0BC(char* dst) asm("func_8001B0BC");
    s32 func_8001B0E4() asm("func_8001B0E4");
    GolSurfaceFormat* func_8001B0F0() asm("func_8001B0F0");
    u32 func_8001B0F8() asm("func_8001B0F8");
    u32 func_8001B11C() asm("func_8001B11C");
    u32 func_8001B140() asm("func_8001B140");
    u32 func_8001B14C() asm("func_8001B14C");
    u32 func_8001B158() asm("func_8001B158");
    u32 func_8001B164() asm("func_8001B164");
    void func_8001B170() asm("func_8001B170");
    void func_8001B180() asm("func_8001B180");
    void func_8001B194() asm("func_8001B194");
    void func_8001B1A8(ColorRGBA* dst) asm("func_8001B1A8");
    s32 func_8001B1C0() asm("func_8001B1C0");
    void func_8001B1D0(GolRenderDevice* dev) asm("func_8001B1D0");
    void func_8001B1D8(GolTexture_Track* src) asm("func_8001B1D8");
    void func_8001B200(ColorRGBA* src) asm("func_8001B200");
    void func_8001B220(u16 v) asm("func_8001B220");
};
SIZE_ASSERT(TiledSurface, 0x50);

struct Unk_800037A8;

// tu_2DC10's TiledSurface: owns its tiles (Unk_800037A8, a GolTexture) as one array.
struct Unk_80002A78 : TiledSurface {
    /* 0x50 */ Unk_800037A8* tiles;

    Unk_80002A78() asm("__12Unk_80002A78");
    ~Unk_80002A78();
    void vfunc1() asm("func_8002DE34");
    void vfunc2() asm("func_8002DDD0");
    void vfunc3() asm("func_8002DCD0");
    void vfunc4(u32 row, u32 col, GolSurfaceFormat* format) asm("func_8002DC40");
    void vfunc7() asm("func_8002DE98");
    GolTexture* vfunc8(u32 row, u32 col) asm("func_8002DBC8");
};
SIZE_ASSERT(Unk_80002A78, 0x54);

#endif
