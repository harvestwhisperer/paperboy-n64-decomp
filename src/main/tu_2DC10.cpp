#include "common.h"
#include "types/surface/tiled_surface.h"
#include "types/unk_800037A8.h"
#include "src/main/tu_2DC10.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_7FE0.h"

INCLUDE_RODATA("src/main/tu_2DC10", D_80002A60);

INCLUDE_ASM("src/main/tu_2DC10", func_8002D010);

// Sets the heap the tiles and size arrays are allocated from.
void func_8002DBBC(s32 heapId) {
    D_80072BE0 = heapId;
}

GolTexture* Unk_80002A78::vfunc8(u32 row, u32 col) {
    return &this->tiles[row * this->colCount + col];
}

// Draws the whole image (func_8002D010 with the image's own rectangle as the source).
void func_8002DBF8(void* src, N64RenderContext* ctx, Unk_8002BD80* dl, f32 a3, Rect16970* a4, Rect16970* a5) {
    Rect16970 whole;

    whole.unk0 = 0;
    whole.unk4 = 0;
    whole.unk8 = ((TiledSurface*)src)->totalWidth;
    whole.unkC = ((TiledSurface*)src)->totalHeight;
    func_8002D010(src, ctx, dl, a3, a4, &whole, a5);
}

static inline void tileDims(TiledSurface* ts, u32 row, u32 col, s32* w, s32* h) {
    *w = ts->tileWidths[row];
    *h = ts->tileHeights[col];
}

// Sets up tile (row, col) in the device's format, at its size.
void Unk_80002A78::vfunc4(u32 row, u32 col, GolSurfaceFormat* format) {
    s32 w;
    s32 h;

    tileDims(this, row, col, &w, &h);
    this->tiles[row * this->colCount + col].vfunc14(this->device, format, w, h);
}

// Allocates the tiles, one per row and column.
void Unk_80002A78::vfunc3() {
    func_8004B3BC(D_80072BE0);
    this->tiles = new Unk_800037A8[this->rowCount * this->colCount];
    func_8004B390();
    if (this->tiles == NULL) {
        __assert(D_80002A60, NULL, 0, NULL);
    }
}

// Allocates the tile heights, one per column.
void Unk_80002A78::vfunc2() {
    func_8004B3BC(D_80072BE0);
    this->tileHeights = new s32[this->colCount];
    func_8004B390();
    if (this->tileHeights == NULL) {
        __assert(D_80002A60, NULL, 0, NULL);
    }
}

#ifdef NON_MATCHING
// Allocates the tile widths, one per row.
void Unk_80002A78::vfunc1() {  // differs: matches, but defining the key function emits the vtable (D_80002A78)
    func_8004B3BC(D_80072BE0);
    this->tileWidths = new s32[this->rowCount];
    func_8004B390();
    if (this->tileWidths == NULL) {
        __assert(D_80002A60, NULL, 0, NULL);
    }
}
#else
INCLUDE_ASM("src/main/tu_2DC10", func_8002DE34);
#endif

// Frees the tiles and the size arrays, then resets the base.
void Unk_80002A78::vfunc7() {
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
    this->TiledSurface::vfunc7();
}

#ifndef NON_MATCHING
INCLUDE_RODATA("src/main/tu_2DC10", D_80002A78);
#endif

#ifdef NON_MATCHING
Unk_80002A78::~Unk_80002A78() {  // differs: matches as _._12Unk_80002A78 (vtable _vt.12Unk_80002A78)
    this->vfunc7();
}

Unk_80002A78::Unk_80002A78() {  // differs: matches with the vtable named _vt.12Unk_80002A78
    this->tileWidths = NULL;
    this->tileHeights = NULL;
    this->tiles = NULL;
}
#else
INCLUDE_ASM("src/main/tu_2DC10", func_8002DF60);

INCLUDE_ASM("src/main/tu_2DC10", func_8002DFA8);
#endif
