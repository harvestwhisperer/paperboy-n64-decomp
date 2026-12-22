#include "common.h"
#include "types/n64_z_buffer.h"
#include "src/main/n64_zbuffer.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

s32 gZBufferHeapId = -1;

N64ZBuffer::N64ZBuffer() {
    this->attachedTo = NULL;
}

N64ZBuffer::~N64ZBuffer() {
    this->free();
}

void N64ZBuffer::setHeapId(s32 val) {
    gZBufferHeapId = val;
}

void N64ZBuffer::allocate(s32 unused, GolSurface* src) {
    this->surfaceFlags = SURFACE_ALLOCATED;
    this->width = src->width;
    this->pitch = this->width * 2;
    this->height = src->height;
    this->attachedTo = src;
    this->hdr.bitDepth = 16;
    u32 size = this->pitch * this->height;
    Heap_PushId(gZBufferHeapId);
    this->pixels = new u8[size];
    Heap_PopId();
    if (this->pixels == NULL) {
        __assert("", 0, 0, 0);
    }
}

void N64ZBuffer::free() {
    if (this->pixels != NULL) {
        delete[] this->pixels;
        this->pixels = NULL;
    }
    this->surfaceFlags = 0;
    this->width = 0;
    this->height = 0;
    this->pitch = 0;
    this->attachedTo = NULL;
}
