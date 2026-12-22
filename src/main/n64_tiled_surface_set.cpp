#include "common.h"
#include "types/n64_tiled_surface_set.h"
#include "src/main/n64_tiled_surface_set.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

// Built -O3 (Makefile O3_SRCS): every function here is small enough to inline, so they are deferred to
// the end of the TU and emitted in reverse order of definition: the source order is the reverse of
// the ROM's.

// The heap the texture arrays are allocated from.
s32 gTiledSurfaceSetHeapId = -1;

N64TiledSurfaceSet::N64TiledSurfaceSet() {
    textures = NULL;
}

N64TiledSurfaceSet::~N64TiledSurfaceSet() {
    N64TiledSurfaceSet::clear();
}

void N64TiledSurfaceSet::allocSurfaces() {
    Heap_PushId(gTiledSurfaceSetHeapId);
    textures = new N64TiledSurface[count];
    Heap_PopId();
    if (textures == NULL) {
        __assert("", NULL, 0, NULL);
    }
}

void N64TiledSurfaceSet::clear() {
    if (textures != NULL) {
        delete[] textures;
        textures = NULL;
    }
    GolImageDatabase::clear();
}

TiledSurface* N64TiledSurfaceSet::getSurface(u32 index) {
    return &textures[index];
}

void N64TiledSurfaceSet::release() {
    if (count != 0) {
        for (u32 i = 0; i < count; i++) {
            TiledSurface* t = (N64TiledSurface*)(i * sizeof(N64TiledSurface) + (u32)textures);
            if (t->flags & MATERIAL_LOADED) {
                t->reset();
            }
        }
    }
}

void N64TiledSurfaceSet::restore() {
    this->loadImages();
}

void N64TiledSurfaceSet_SetHeapId(s32 heapId) {
    gTiledSurfaceSetHeapId = heapId;
}
