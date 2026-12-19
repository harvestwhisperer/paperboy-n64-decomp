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

// Built -O3 (Makefile O3_SRCS): the functions small enough to inline are deferred to the end of the
// TU and emitted in reverse order of definition: every function here is, so the source
// order is the reverse of the ROM's.

s32 gPlatformHeapId = -1;

// The draw state the platform embeds.
N64DrawState* N64Platform::getDrawState() {
    return &this->drawState;
}

// Slots 2-14 create the platform's objects with the platform heap; a failed allocation asserts.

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

// Slots 15-27 delete what slots 2-14 create, in the same order.

void N64Platform::destroyScene(N64Scene* obj) {
    if (obj != NULL) {
        delete obj;
    }
}

void N64Platform::destroyTextureSet(N64TextureSet* obj) {
    if (obj != NULL) {
        delete obj;
    }
}

void N64Platform::destroyMaterialSet(N64MaterialSet* obj) {
    if (obj != NULL) {
        delete obj;
    }
}

void N64Platform::destroyModel(N64Model* obj) {
    if (obj != NULL) {
        delete obj;
    }
}

void N64Platform::destroySkeleton(N64Skeleton* obj) {
    if (obj != NULL) {
        delete obj;
    }
}

void N64Platform::destroyBspTree(BspTree* obj) {
    if (obj != NULL) {
        delete obj;
    }
}

void N64Platform::destroyCamera(N64Camera* camera) {
    if (camera != NULL) {
        delete camera;
    }
}

void N64Platform::destroyOffscreenDevice(N64OffscreenDevice* obj) {
    if (obj != NULL) {
        delete obj;
    }
}

void N64Platform::destroyTiledSurface(N64TiledSurface* obj) {
    if (obj != NULL) {
        delete obj;
    }
}

void N64Platform::destroyFont(N64Font* obj) {
    if (obj != NULL) {
        delete obj;
    }
}

void N64Platform::destroyBillboard(N64Billboard* obj) {
    if (obj != NULL) {
        delete obj;
    }
}

void N64Platform::destroyTiledSurfaceSet(N64TiledSurfaceSet* obj) {
    if (obj != NULL) {
        delete obj;
    }
}

void N64Platform::destroyFontSet(N64FontSet* obj) {
    if (obj != NULL) {
        delete obj;
    }
}

void N64Platform_SetHeapId(s32 heapId) {
    gPlatformHeapId = heapId;
}
