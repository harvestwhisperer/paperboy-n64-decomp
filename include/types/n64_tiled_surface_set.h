#ifndef N64_TILED_SURFACE_SET_H
#define N64_TILED_SURFACE_SET_H

#include "common.h"
#include "types/render/gol_render_device.h"
#include "types/surface/tiled_surface.h"

// A set of tiled textures (n64_tiled_surface's N64TiledSurface), one of the render device's resource lists
// (GolTiledSurfaceSet). The seg2 base (vtable _vt.16GolImageDatabase, gol_image_database) is only partly modelled by
// GolTiledSurfaceSet: it also owns `count`, slot 3 is func_8012100C and slots 7/8 are defined
// (createEmpty, load); the overrides below with their labels stand in for them.
struct N64TiledSurfaceSet : GolTiledSurfaceSet {
    /* 0x14 */ u32 count;
    /* 0x18 */ N64TiledSurface* textures;

    N64TiledSurfaceSet();
    void clear();             // releases the textures (the key function)
    ~N64TiledSurfaceSet();
    void allocSurfaces();             // allocates them
    UNK release();              // resets the loaded ones (returns nothing)
    UNK restore();
    UNK setup() asm("createEmpty__16GolImageDatabaseP15GolRenderDeviceUl"); // the base's: (device, count)
    void load(GolRenderDevice* device, const char* path, s32 binary) asm("load__16GolImageDatabaseP15GolRenderDevicePCcl"); // the base's
    virtual N64TiledSurface* getSurface(u32 index);
};
SIZE_ASSERT(N64TiledSurfaceSet, 0x1C);

#endif
