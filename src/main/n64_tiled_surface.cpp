#include "common.h"
#include "types/surface/tiled_surface.h"
#include "types/n64_texture.h"
#include "src/main/n64_tiled_surface.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

INCLUDE_RODATA("src/main/n64_tiled_surface", D_80002A60);

INCLUDE_ASM("src/main/n64_tiled_surface", N64TiledSurface_DrawRegion);

// Sets the heap the tiles and size arrays are allocated from.
void N64TiledSurface_SetHeapId(s32 heapId) {
    gTiledSurfaceHeapId = heapId;
}

GolTexture* N64TiledSurface::getTile(u32 row, u32 col) {
    return &this->tiles[row * this->colCount + col];
}

// Draws the whole image (N64TiledSurface_DrawRegion with the image's own rectangle as the source).
void N64TiledSurface_Draw(void* src, N64RenderContext* ctx, N64DisplayList* dl, f32 a3, GolRect* a4, GolRect* a5) {
    GolRect whole;

    whole.unk0 = 0;
    whole.unk4 = 0;
    whole.unk8 = ((TiledSurface*)src)->totalWidth;
    whole.unkC = ((TiledSurface*)src)->totalHeight;
    N64TiledSurface_DrawRegion(src, ctx, dl, a3, a4, &whole, a5);
}

static inline void tileDims(TiledSurface* ts, u32 row, u32 col, s32* w, s32* h) {
    *w = ts->tileWidths[row];
    *h = ts->tileHeights[col];
}

// Sets up tile (row, col) in the device's format, at its size.
void N64TiledSurface::setupTile(u32 row, u32 col, GolSurfaceFormat* format) {
    s32 w;
    s32 h;

    tileDims(this, row, col, &w, &h);
    this->tiles[row * this->colCount + col].create(this->device, format, w, h);
}

// Allocates the tiles, one per row and column.
void N64TiledSurface::allocTiles() {
    Heap_PushId(gTiledSurfaceHeapId);
    this->tiles = new N64Texture[this->rowCount * this->colCount];
    Heap_PopId();
    if (this->tiles == NULL) {
        __assert(D_80002A60, NULL, 0, NULL);
    }
}

// Allocates the tile heights, one per column.
void N64TiledSurface::allocTileHeights() {
    Heap_PushId(gTiledSurfaceHeapId);
    this->tileHeights = new s32[this->colCount];
    Heap_PopId();
    if (this->tileHeights == NULL) {
        __assert(D_80002A60, NULL, 0, NULL);
    }
}

// Allocates the tile widths, one per row.
void N64TiledSurface::allocTileWidths() {
    Heap_PushId(gTiledSurfaceHeapId);
    this->tileWidths = new s32[this->rowCount];
    Heap_PopId();
    if (this->tileWidths == NULL) {
        __assert(D_80002A60, NULL, 0, NULL);
    }
}

// Frees the tiles and the size arrays, then resets the base.
void N64TiledSurface::reset() {
    if (this->tiles != NULL) {
        delete[] this->tiles;
        this->tiles = NULL;
    }
    if (this->tileHeights != NULL) {
        delete[] this->tileHeights;
        this->tileHeights = NULL;
    }
    if (this->tileWidths != NULL) {
        delete[] this->tileWidths;
        this->tileWidths = NULL;
    }
    this->TiledSurface::reset();
}

N64TiledSurface::~N64TiledSurface() {
    this->reset();
}

N64TiledSurface::N64TiledSurface() {
    this->tileWidths = NULL;
    this->tileHeights = NULL;
    this->tiles = NULL;
}
