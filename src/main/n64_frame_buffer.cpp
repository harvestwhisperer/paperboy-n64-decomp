#include "common.h"
#include "PR/os_vi.h"
#include "types/render/draw_state.h"
#include "src/main/n64_frame_buffer.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

s32 gFrameBufferHeapId = -1;

N64FrameBuffer::N64FrameBuffer() {
    this->backBuffer = NULL;
}

N64FrameBuffer::~N64FrameBuffer() {
    this->release();
}

void N64FrameBuffer::allocate(GolDrawState* owner, s32 w, s32 h, u32 bpp) {
    N64DrawState* ctx = (N64DrawState*)owner;
    if (this->surfaceFlags & 1) {
        this->release();
    }
    this->width = w;
    this->surfaceFlags = 1;
    this->drawState = owner;
    this->height = h;
    this->backBuffer = NULL;
    this->hdr.maskRed = 0xF800;
    this->hdr.maskGreen = 0x7C0;
    this->hdr.maskBlue = 0x3E;
    this->pitch = this->width * bpp >> 3;
    this->hdr.maskAlpha = 1;
    this->hdr.bitDepth = 0x10;
    u32 size = this->pitch * this->height;
    Heap_PushId(gFrameBufferHeapId);
    this->pixels = new u8[size];
    Heap_PopId();
    if (!this->pixels) {
        __assert("", 0, 0, 0);
    }
    memset(this->pixels, 0, size);
    if (ctx->unblankOnSwap != 0) {
        osViBlack(0);
        ctx->unblankOnSwap = 0;
    }
    osViSwapBuffer(this->pixels);
    Heap_PushId(gFrameBufferHeapId);
    this->backBuffer = new u8[size];
    Heap_PopId();
    if (!this->backBuffer) {
        __assert("", 0, 0, 0);
    }
}

void N64FrameBuffer::release() {
    if (this->backBuffer) {
        delete[] this->backBuffer;
        this->backBuffer = NULL;
    }
    if (this->pixels) {
        delete[] this->pixels;
        this->pixels = NULL;
    }
    this->width = 0;
    this->height = 0;
    this->pitch = 0;
    this->GolDisplaySurface::release();
}

void N64FrameBuffer_SetHeapId(s32 v) {
    gFrameBufferHeapId = v;
}

void N64FrameBuffer::swapBuffers(s32) {
    u8* t = this->pixels;
    this->pixels = this->backBuffer;
    this->backBuffer = t;
}

void N64FrameBuffer::lock(u8** outAddr, s32* outPitch, s32 mode) {
    *outPitch = this->pitch;
    *outAddr = this->backBuffer;
    u16 v = this->surfaceFlags;
    this->surfaceFlags = v | 2;
    if (mode & 1) {
        this->surfaceFlags = v | 0xA;
    }
    if (mode & 2) {
        this->surfaceFlags = this->surfaceFlags | 0x10;
    }
}

void N64FrameBuffer::copyFrontToBack(void*, s16, s16, s32) {
    memcpy(this->backBuffer, this->pixels, this->pitch * this->height);
}

void N64FrameBuffer::fillBuffers(u32 color) {
    u32* start = (u32*)this->pixels;
    u32* end = start + ((this->width * this->height) >> 1);
    u32 doubleColor = (color << 16) | (color & 0xFFFF);
    while (start < end) {
        *start = doubleColor;
        start++;
    }
    start = (u32*)this->backBuffer;
    end = start + ((this->width * this->height) >> 1);
    while (start < end) {
        *start = doubleColor;
        start++;
    }
}
