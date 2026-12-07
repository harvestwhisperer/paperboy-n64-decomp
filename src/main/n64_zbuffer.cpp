#include "common.h"
#include "types/n64_z_buffer.h"
#include "src/main/n64_zbuffer.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

s32 gZBufferHeapId = -1;

void N64ZBuffer::free() {
    if (this->unk18 != NULL) {
        delete[] this->unk18;
        this->unk18 = NULL;
    }
    this->unk22 = 0;
    this->unk26 = 0;
    this->unk28 = 0;
    this->unk20 = 0;
    this->unk30 = NULL;
}

void N64ZBuffer::allocate(s32 unused, GolSurface* src) {
    this->unk22 = 1;
    this->unk26 = src->unk26;
    this->unk20 = this->unk26 * 2;
    this->unk28 = src->unk28;
    this->unk30 = src;
    this->hdr.bitDepth = 0x10;
    u32 size = this->unk20 * this->unk28;
    Heap_PushId(gZBufferHeapId);
    this->unk18 = new u8[size];
    Heap_PopId();
    if (this->unk18 == NULL) {
        __assert("", 0, 0, 0);
    }
}

void N64ZBuffer::setHeapId(s32 val) {
    gZBufferHeapId = val;
}

N64ZBuffer::~N64ZBuffer() {
    this->free();
}

N64ZBuffer::N64ZBuffer() {
    this->unk30 = NULL;
}
