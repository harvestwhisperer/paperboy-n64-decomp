#include "common.h"
#include "types/app.h"
#include "types/camera/n64_camera.h"
#include "types/scene/n64_skeleton.h"
#include "types/scene/n64_billboard.h"
#include "types/render/n64_offscreen_device.h"
#include "types/surface/tiled_surface.h"
#include "types/n64_scene.h"
#include "types/n64_texture_set.h"
#include "types/n64_material_set.h"
#include "types/n64_model.h"
#include "types/bsp_tree.h"
#include "types/n64_font.h"
#include "types/n64_tiled_surface_set.h"
#include "types/n64_font_set.h"
#include "src/main/n64_platform.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

// N64Billboard's vtable: n64_billboard emits it (its key function), at the end of its .rodata.
INCLUDE_RODATA("src/main/n64_platform", _vt.12N64Billboard);

void N64Platform_SetHeapId(s32 heapId) {
    gPlatformHeapId = heapId;
}

// Slots 15-27 delete what slots 2-14 create, in the same order.

void N64Platform::destroyFontSet(N64FontSet* obj) {
    if (obj != NULL) {
        delete obj;
    }
}

void N64Platform::destroyTiledSurfaceSet(N64TiledSurfaceSet* obj) {
    if (obj != NULL) {
        delete obj;
    }
}

void N64Platform::destroyBillboard(N64Billboard* obj) {
    if (obj != NULL) {
        delete obj;
    }
}

void N64Platform::destroyFont(N64Font* obj) {
    if (obj != NULL) {
        delete obj;
    }
}

void N64Platform::destroyTiledSurface(N64TiledSurface* obj) {
    if (obj != NULL) {
        delete obj;
    }
}

void N64Platform::destroyOffscreenDevice(N64OffscreenDevice* obj) {
    if (obj != NULL) {
        delete obj;
    }
}

void N64Platform::destroyCamera(N64Camera* camera) {
    if (camera != NULL) {
        delete camera;
    }
}

void N64Platform::destroyBspTree(BspTree* obj) {
    if (obj != NULL) {
        delete obj;
    }
}

void N64Platform::destroySkeleton(N64Skeleton* obj) {
    if (obj != NULL) {
        delete obj;
    }
}

void N64Platform::destroyModel(N64Model* obj) {
    if (obj != NULL) {
        delete obj;
    }
}

void N64Platform::destroyMaterialSet(N64MaterialSet* obj) {
    if (obj != NULL) {
        delete obj;
    }
}

void N64Platform::destroyTextureSet(N64TextureSet* obj) {
    if (obj != NULL) {
        delete obj;
    }
}

void N64Platform::destroyScene(N64Scene* obj) {
    if (obj != NULL) {
        delete obj;
    }
}

// Slots 2-14 create the platform's objects with the platform heap; a failed allocation asserts.

N64FontSet* N64Platform::createFontSet() {
    N64FontSet* obj;

    Heap_PushId(gPlatformHeapId);
    obj = new N64FontSet;
    Heap_PopId();
    if (obj == NULL) {
        __assert("", 0, 0, 0);
    }
    return obj;
}

N64TiledSurfaceSet* N64Platform::createTiledSurfaceSet() {
    N64TiledSurfaceSet* obj;

    Heap_PushId(gPlatformHeapId);
    obj = new N64TiledSurfaceSet;
    Heap_PopId();
    if (obj == NULL) {
        __assert("", 0, 0, 0);
    }
    return obj;
}

N64Billboard* N64Platform::createBillboard() {
    N64Billboard* obj;

    Heap_PushId(gPlatformHeapId);
    obj = new N64Billboard;
    Heap_PopId();
    if (obj == NULL) {
        __assert("", 0, 0, 0);
    }
    return obj;
}

N64Font* N64Platform::createFont() {
    N64Font* obj;

    Heap_PushId(gPlatformHeapId);
    obj = new N64Font;
    Heap_PopId();
    if (obj == NULL) {
        __assert("", 0, 0, 0);
    }
    return obj;
}

N64TiledSurface* N64Platform::createTiledSurface() {
    N64TiledSurface* obj;

    Heap_PushId(gPlatformHeapId);
    obj = new N64TiledSurface;
    Heap_PopId();
    if (obj == NULL) {
        __assert("", 0, 0, 0);
    }
    return obj;
}

N64OffscreenDevice* N64Platform::createOffscreenDevice() {
    N64OffscreenDevice* obj;

    Heap_PushId(gPlatformHeapId);
    obj = new N64OffscreenDevice;
    Heap_PopId();
    if (obj == NULL) {
        __assert("", 0, 0, 0);
    }
    return obj;
}

N64Camera* N64Platform::createCamera() {
    N64Camera* camera;

    Heap_PushId(gPlatformHeapId);
    camera = new N64Camera;
    Heap_PopId();
    if (camera == NULL) {
        __assert("", 0, 0, 0);
    }
    return camera;
}

BspTree* N64Platform::createBspTree() {
    BspTree* obj;

    Heap_PushId(gPlatformHeapId);
    obj = new BspTree;
    Heap_PopId();
    if (obj == NULL) {
        __assert("", 0, 0, 0);
    }
    return obj;
}

N64Skeleton* N64Platform::createSkeleton() {
    N64Skeleton* obj;

    Heap_PushId(gPlatformHeapId);
    obj = new N64Skeleton;
    Heap_PopId();
    if (obj == NULL) {
        __assert("", 0, 0, 0);
    }
    return obj;
}

N64Model* N64Platform::createModel() {
    N64Model* obj;

    Heap_PushId(gPlatformHeapId);
    obj = new N64Model;
    Heap_PopId();
    if (obj == NULL) {
        __assert("", 0, 0, 0);
    }
    return obj;
}

N64MaterialSet* N64Platform::createMaterialSet() {
    N64MaterialSet* obj;

    Heap_PushId(gPlatformHeapId);
    obj = new N64MaterialSet;
    Heap_PopId();
    if (obj == NULL) {
        __assert("", 0, 0, 0);
    }
    return obj;
}

N64TextureSet* N64Platform::createTextureSet() {
    N64TextureSet* obj;

    Heap_PushId(gPlatformHeapId);
    obj = new N64TextureSet;
    Heap_PopId();
    if (obj == NULL) {
        __assert("", 0, 0, 0);
    }
    return obj;
}

N64Scene* N64Platform::createScene() {
    N64Scene* obj;

    Heap_PushId(gPlatformHeapId);
    obj = new N64Scene;
    Heap_PopId();
    if (obj == NULL) {
        __assert("", 0, 0, 0);
    }
    return obj;
}

#ifndef NON_MATCHING
__asm__(".pushsection .rodata\n    .balign 8\n.popsection\n"); // the vtable's alignment (the compiler's .align 3)
INCLUDE_RODATA("src/main/n64_platform", _vt.11N64Platform);
#endif

#ifdef NON_MATCHING
// The draw state the platform embeds.
// differs: none; it is the key function, so it emits the vtable and the implicit destructors,
// which gen_c --check cannot see as defined while _vt.12N64Billboard (n64_billboard's) is a stub here
N64DrawState* N64Platform::getDrawState() {
    return &this->drawState;
}
#else
INCLUDE_ASM("src/main/n64_platform", getDrawState__11N64Platform);
#endif

#ifndef NON_MATCHING
INCLUDE_RODATA("src/main/n64_platform", D_80003360);
#endif

#ifndef NON_MATCHING
INCLUDE_ASM("src/main/n64_platform", _._11N64Platform);
#endif

#ifndef NON_MATCHING
INCLUDE_ASM("src/main/n64_platform", func_8003947C);
#endif
