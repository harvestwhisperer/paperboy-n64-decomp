#ifndef TYPES_UNK_800BCE78_H
#define TYPES_UNK_800BCE78_H

#include "common.h"
#include "types/gol_name_table.h"
#include "types/gol_texture.h"
#include "types/surface/color.h"

class GolRenderDevice;
struct TiledSurface;

// An image database (".idb"): a name table of tiled images, read from a text or binary file
// (vfunc8) and kept in the render device's fourth resource list (GolRenderDevice::unk40,
// addTiledSet/removeTiledSet). The subclass owns the images: vfunc4 allocates `count` of them
// and vfunc9 returns one (n64_tiled_surface_set's N64TiledSurfaceSet, whose TiledSurfaces are N64TiledSurface).
class GolImageDatabase : public GolNameTable {
  public:
    /* 0x0C */ GolRenderDevice* device;
    /* 0x10 */ GolImageDatabase* next; // in the device's list
    /* 0x14 */ u32 count;

    GolImageDatabase();
    ~GolImageDatabase();
    void clear() asm("func_8012100C");                     // empties the table, leaves the list
    virtual void allocImages() = 0;                              // allocates `count` images
    virtual void unloadImages();
    virtual void reloadImages();
    virtual void createEmpty(GolRenderDevice* dev, u32 count); // `count` empty images
    virtual void load(GolRenderDevice* dev, const char* path, s32 binary); // reads a file
    virtual TiledSurface* getImage(u32 index) = 0;            // the image at `index`

    void func_8012110C() asm("func_8012110C");               // loads every image not loaded yet
    s32 hasImages();
    TiledSurface* findImage(const char* name);
    u32 getCount();
    void setColorKey(u32 index, ColorRGBA* colorKey);
    void setImageFlags(u32 index, u16 texFlags);
    void setImageName(u32 index, GolResourceName* name);
    GolImageDatabase* getNext();
    void setNext(GolImageDatabase* next);
};
SIZE_ASSERT(GolImageDatabase, 0x18);

#endif
