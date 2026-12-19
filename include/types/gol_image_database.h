#ifndef TYPES_UNK_800BCE78_H
#define TYPES_UNK_800BCE78_H

#include "common.h"
#include "types/gol_name_table.h"
#include "types/gol_texture.h"
#include "types/surface/color.h"
#include "types/surface/tiled_surface.h"

class GolRenderDevice;

// An image database (".idb"): a name table of tiled images, read from a text or binary file
// (load) and kept in the render device's third resource list (GolRenderDevice::tiledSets,
// addTiledSet/removeTiledSet). The subclass owns the images: allocSurfaces allocates `count` of them
// and getSurface returns one (n64_tiled_surface_set's N64TiledSurfaceSet, whose TiledSurfaces are N64TiledSurface).
class GolImageDatabase : public GolNameTable {
  public:
    /* 0x0C */ GolRenderDevice* device;
    /* 0x10 */ GolImageDatabase* next; // in the device's list
    /* 0x14 */ u32 count;

    GolImageDatabase();
    ~GolImageDatabase();
    void clear() asm("func_8012100C");                     // empties the table, leaves the list
    virtual void allocSurfaces() = 0;                           // allocates `count` images
    virtual void release();
    virtual void restore();
    virtual void createEmpty(GolRenderDevice* dev, u32 count); // `count` empty images
    virtual void load(GolRenderDevice* dev, const char* path, s32 binary); // reads a file
    virtual TiledSurface* getSurface(u32 index) = 0;          // the image at `index`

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

inline void GolImageDatabase::setNext(GolImageDatabase* n) {
    next = n;
}

inline GolImageDatabase* GolImageDatabase::getNext() {
    return next;
}

inline void GolImageDatabase::setImageName(u32 index, GolResourceName* n) {
    getSurface(index)->name = *n;
}

inline void GolImageDatabase::setImageFlags(u32 index, u16 texFlags) {
    getSurface(index)->texFlags = texFlags;
}

inline void GolImageDatabase::setColorKey(u32 index, ColorRGBA* colorKey) {
    TiledSurface* image = getSurface(index);
    image->colorKey = *colorKey;
    image->texFlags |= 0x800;
}

inline u32 GolImageDatabase::getCount() {
    return count;
}

inline TiledSurface* GolImageDatabase::findImage(const char* name) {
    if (entries == NULL) {
        return NULL;
    }
    return (TiledSurface*)findByName(name);
}

inline s32 GolImageDatabase::hasImages() {
    return count != 0;
}

#endif
