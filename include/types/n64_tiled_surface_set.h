#ifndef N64_TILED_SURFACE_SET_H
#define N64_TILED_SURFACE_SET_H

#include "common.h"
#include "types/gol_image_database.h"
#include "types/surface/tiled_surface.h"

// A set of tiled textures (n64_tiled_surface's N64TiledSurface), one of the render device's resource lists.
class N64TiledSurfaceSet : public GolImageDatabase {
  public:
    /* 0x18 */ N64TiledSurface* textures;

    N64TiledSurfaceSet();
    ~N64TiledSurfaceSet();
    void clear();                          // releases the textures (the key function)
    void allocSurfaces();                  // allocates them
    void release();                        // resets the loaded ones
    void restore();                        // loads them again
    TiledSurface* getSurface(u32 index);
};
SIZE_ASSERT(N64TiledSurfaceSet, 0x1C);

#endif
