#ifndef SURFACE_TILED_SURFACE_H
#define SURFACE_TILED_SURFACE_H

#include "common.h"
#include "types/gol_surface_format.h"
#include "types/gol_material.h"
#include "types/gol_texture.h"
#include "types/surface/color.h"

class GolRenderDevice;

// An image cut into a grid of textures (tiles) small enough for the render device: tile sizes
// come from the device's limits per bit depth; the subclass owns the tiles.
struct TiledSurface {
    /* 0x00 */ s32* tileWidths;  // one per tile column (colCount entries)
    /* 0x04 */ s32* tileHeights; // one per tile row (rowCount entries)
    /* 0x08 */ GolSurfaceFormat format;
    /* 0x20 */ GolRenderDevice* device;
    /* 0x24 */ ColorRGBA colorKey;
    /* 0x28 */ u32 colCount;
    /* 0x2C */ u32 rowCount;
    /* 0x30 */ u32 totalWidth;
    /* 0x34 */ u32 totalHeight;
    /* 0x38 */ s32 flags;
    /* 0x3C */ u16 texFlags; // copied to each tile's GolTexture::flags
    /* 0x3E */ GolResourceName name;
    /* 0x46 */ ColorRGBA color;
    /* 0x4A */ u8 pad4A[2];
    /* 0x4C */ // vptr

    TiledSurface() asm("__12TiledSurface");
    virtual void allocTileWidths() = 0;                              // allocates tileWidths
    virtual void allocTileHeights() = 0;                              // allocates tileHeights
    virtual void allocTiles() = 0;                              // allocates the tiles
    virtual void setupTile(u32 col, u32 row, GolSurfaceFormat* format) = 0; // sets up one tile
    virtual void load();             // loads the image named `name`
    virtual ~TiledSurface();
    virtual void reset();             // resets the fields
    virtual GolTexture* getTile(u32 col, u32 row) = 0;       // the tile at (col, row)

    void computeGrid();
    void computeGridPow2();
    void setupTiles();
    u32 pickTileSize(u32 min, u32 max, u32 left);
    u32 roundUpPow2(u32 n);
    void clear();
    void getColor(ColorRGBA* dst);
    void setColor(ColorRGBA* src);
    void getTileSize(u32 col, u32 row, s32* w, s32* h);
    void setTextured();
    void setModulated();
    void setDecal();
    void setUnshaded();
    void setSmoothShaded();
    void setFlatShaded();
    s32 isModulated();
    s32 isDecal();
    s32 isTextured();
    s32 isSmoothShaded();
    s32 isFlatShaded();
    s32 isUnshaded();
    s32 isLoaded();
    void getName(char* dst);
    s32 getFlags();
    GolSurfaceFormat* getFormat();
    u32 getAvgTileHeight();
    u32 getAvgTileWidth();
    u32 getTotalHeight();
    u32 getTotalWidth();
    u32 getRowCount();
    u32 getColCount();
    void setFlipped();
    void useTga();
    void useBmp();
    void getColorKey(ColorRGBA* dst);
    s32 isColorKeyed();
    void setDevice(GolRenderDevice* dev);
    void setName(GolResourceName* src);
    void setColorKey(ColorRGBA* src);
    void setTexFlags(u16 v);
};
SIZE_ASSERT(TiledSurface, 0x50);

struct N64Texture;

// n64_tiled_surface's TiledSurface: owns its tiles (N64Texture, a GolTexture) as one array.
struct N64TiledSurface : TiledSurface {
    /* 0x50 */ N64Texture* tiles;

    N64TiledSurface();
    ~N64TiledSurface();
    void allocTileWidths();
    void allocTileHeights();
    void allocTiles();
    void setupTile(u32 col, u32 row, GolSurfaceFormat* format);
    void reset();
    GolTexture* getTile(u32 col, u32 row);
};
SIZE_ASSERT(N64TiledSurface, 0x54);

#endif
