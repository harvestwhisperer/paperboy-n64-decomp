#include "common.h"
#include "PR/os_vi.h"
#include "types/render/draw_state.h"
#include "src/main/n64_frame_buffer.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

s32 gFrameBufferHeapId = -1;

N64FrameBuffer::N64FrameBuffer() {
    this->unk38 = NULL;
}

N64FrameBuffer::~N64FrameBuffer() {
    this->release();
}

void N64FrameBuffer::allocate(GolDrawState* owner, s32 w, s32 h, u32 bpp) {
    N64DrawState* ctx = (N64DrawState*)owner;
    if (this->unk22 & 1) {
        this->release();
    }
    this->unk26 = w;
    this->unk22 = 1;
    this->unk30 = owner;
    this->unk28 = h;
    this->unk38 = NULL;
    this->hdr.maskRed = 0xF800;
    this->hdr.maskGreen = 0x7C0;
    this->hdr.maskBlue = 0x3E;
    this->unk20 = this->unk26 * bpp >> 3;
    this->hdr.maskAlpha = 1;
    this->hdr.bitDepth = 0x10;
    u32 size = this->unk20 * this->unk28;
    Heap_PushId(gFrameBufferHeapId);
    this->unk18 = new u8[size];
    Heap_PopId();
    if (!this->unk18) {
        __assert("", 0, 0, 0);
    }
    memset(this->unk18, 0, size);
    if (ctx->unkD03C != 0) {
        osViBlack(0);
        ctx->unkD03C = 0;
    }
    osViSwapBuffer(this->unk18);
    Heap_PushId(gFrameBufferHeapId);
    this->unk38 = new u8[size];
    Heap_PopId();
    if (!this->unk38) {
        __assert("", 0, 0, 0);
    }
}

void N64FrameBuffer::release() {
    if (this->unk38) {
        delete[] this->unk38;
        this->unk38 = NULL;
    }
    if (this->unk18) {
        delete[] this->unk18;
        this->unk18 = NULL;
    }
    this->unk26 = 0;
    this->unk28 = 0;
    this->unk20 = 0;
    this->GolDisplaySurface::release();
}

void N64FrameBuffer_SetHeapId(s32 v) {
    gFrameBufferHeapId = v;
}

void N64FrameBuffer::swapBuffers(s32) {
    u8* t = this->unk18;
    this->unk18 = this->unk38;
    this->unk38 = t;
}

void N64FrameBuffer::lock(u8** outAddr, s32* outPitch, s32 mode) {
    *outPitch = this->unk20;
    *outAddr = this->unk38;
    u16 v = this->unk22;
    this->unk22 = v | 2;
    if (mode & 1) {
        this->unk22 = v | 0xA;
    }
    if (mode & 2) {
        this->unk22 = this->unk22 | 0x10;
    }
}

void N64FrameBuffer::copyFrontToBack(void*, s16, s16, s32) {
    memcpy(this->unk38, this->unk18, this->unk20 * this->unk28);
}

void N64FrameBuffer::fillBuffers(u32 color) {
    u32* start = (u32*)this->unk18;
    u32* end = start + ((this->unk26 * this->unk28) >> 1);
    u32 doubleColor = (color << 16) | (color & 0xFFFF);
    while (start < end) {
        *start = doubleColor;
        start++;
    }
    start = (u32*)this->unk38;
    end = start + ((this->unk26 * this->unk28) >> 1);
    while (start < end) {
        *start = doubleColor;
        start++;
    }
}
