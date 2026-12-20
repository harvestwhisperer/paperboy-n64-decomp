#include "common.h"
#include "types/render/gol_render_device.h"
#include "types/n64_texture_set.h"
#include "src/main/n64_texture_set.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

s32 gTextureSetHeapId = -1;

N64TextureSet::N64TextureSet() {
    this->textures = NULL;
}

N64TextureSet::~N64TextureSet() {
    this->clear();
}

void N64TextureSet::allocTextures() {
    Heap_PushId(gTextureSetHeapId);
    this->textures = new N64Texture[this->count];
    Heap_PopId();
    if (this->textures == NULL)
        __assert("", NULL, 0, NULL);
}

void N64TextureSet::release() {
    u32 i = 0;
    if (this->device != NULL) {
        for (; i < this->count; i++) {
            if (this->textures[i].surfaceFlags & SURFACE_ALLOCATED) {
                N64Texture* tex = &this->textures[i];
                tex->destroy();
            }
        }
    }
}

void N64TextureSet::restore() {
    this->loadImages();
}

void N64TextureSet::clear() {
    if (this->textures != NULL) {
        delete[] this->textures;
        this->textures = NULL;
    }
    this->GolTextureSet::clear();
}

void N64TextureSet_SetHeapId(s32 heap) {
    gTextureSetHeapId = heap;
}

GolTexture* N64TextureSet::getTexture(s32 idx) {
    return &this->textures[idx];
}

void N64TextureSet::createTexture(s32 idx, GolSurfaceFormat* format, s32 width, s32 height) {
    this->textures[idx].create(this->device, format, width, height);
}
