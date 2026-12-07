#include "common.h"
#include "types/n64_tiled_surface_set.h"
#include "src/main/n64_tiled_surface_set.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"
#include "src/seg2/gol_image_database.h"

// Sets the heap the texture arrays are allocated from.
void N64TiledSurfaceSet_SetHeapId(s32 heapId) {
    gTiledSurfaceSetHeapId = heapId;
}

UNK N64TiledSurfaceSet::restore() {
    func_8012110C(this);
}

UNK N64TiledSurfaceSet::release() {
    if (count != 0) {
        for (u32 i = 0; i < count; i++) {
            TiledSurface* t = (N64TiledSurface*)(i * sizeof(N64TiledSurface) + (u32)textures);
            if (t->flags & 1) {
                t->reset();
            }
        }
    }
}

N64TiledSurface* N64TiledSurfaceSet::getSurface(u32 index) {
    return &textures[index];
}

void N64TiledSurfaceSet::clear() {
    if (textures != NULL) {
        delete[] textures;
        textures = NULL;
    }
    func_8012100C(this);
}

void N64TiledSurfaceSet::allocSurfaces() {
    Heap_PushId(gTiledSurfaceSetHeapId);
    textures = new N64TiledSurface[count];
    Heap_PopId();
    if (textures == NULL) {
        __assert("", NULL, 0, NULL);
    }
}

#ifdef NON_MATCHING
N64TiledSurfaceSet::~N64TiledSurfaceSet() {  // differs: the base destructor is the seg2 class's _._16GolImageDatabase
    N64TiledSurfaceSet::clear();
}

N64TiledSurfaceSet::N64TiledSurfaceSet() {  // differs: the base constructor is the seg2 class's __16GolImageDatabase
    textures = NULL;
}
#else
INCLUDE_ASM("src/main/n64_tiled_surface_set", _._18N64TiledSurfaceSet);

INCLUDE_ASM("src/main/n64_tiled_surface_set", __18N64TiledSurfaceSet);
#endif
