#include "common.h"
#include "types/n64_palette.h"
#include "src/main/n64_palette.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

s32 gN64PaletteHeapId = -1;

void N64Palette::getEntries(u8* dst, s32 start, u32 num) {
    ColorRGBA* colors = (ColorRGBA*)dst;
    u32 i = 0;
    if (num != 0) {
        do {
            colors[i].r = (data[i + start] & RGBA16_RED) >> 8;

            u16 px = data[i + start];
            s32 g6 = px & 0x40;
            colors[i].g = ((px & RGBA16_GREEN) >> 3) | (g6 << 2) | (g6 << 1) | g6;

            u16 px2 = data[i + start];
            colors[i].a = 0;
            s32 bmask = px2 & RGBA16_BLUE;
            s32 b1 = px2 & 0x2;
            colors[i].b = (bmask << 2) | (b1 << 2) | (b1 << 1) | b1;

            if (data[i + start] & RGBA16_ALPHA) {
                colors[i].a = 0xFF;
            }
            i++;
        } while (i < num);
    }
}

s32 N64Palette::hasData() {
    return data != 0;
}

u16* N64Palette::getData() {
    return data;
}

s32 N64Palette::getHeapId() {
    return gN64PaletteHeapId;
}

N64Palette::N64Palette() {
    data = NULL;
    count = 0;
}

N64Palette::~N64Palette() {
    free();
}

void N64Palette::allocate(GolSurfaceFormat* pf) {
    if (data != NULL) {
        free();
    }

    u32 n = 1 << pf->bitDepth;
    count = n;
    Heap_PushId(gN64PaletteHeapId);
    data = new u16[count];
    Heap_PopId();

    if (data == NULL) {
        __assert("", 0, 0, 0);
    }

    for (u32 i = 0; i < count; i++) {
        data[i] = 0;
    }
}

void N64Palette::free() {
    count = 0;
    if (data != NULL) {
        delete[] data;
        data = NULL;
    }
}

void N64Palette::setEntries(ColorRGBA* colors, s32 start, u32 num) {
    u32 i = 0;
    if (num != 0) {
        do {
            data[i + start] = ((colors[i].r & 0xF8) << 8) |
                              ((colors[i].g & 0xF8) << 3) |
                              ((colors[i].b & 0xF8) >> 2) | (colors[i].a >> 7);
            i++;
        } while (i < num);
    }
}

void N64Palette::getEntry(u8* dst, s32 index) {
    dst[0] = (data[index] & RGBA16_RED) >> 8;

    u16 px = data[index];
    s32 g6 = px & 0x40;
    dst[1] = ((px & RGBA16_GREEN) >> 3) | (g6 << 2) | (g6 << 1) | g6;

    u16 px2 = data[index];
    dst[3] = 0;
    s32 bmask = px2 & RGBA16_BLUE;
    s32 b1 = px2 & 0x2;
    dst[2] = (bmask << 2) | (b1 << 2) | (b1 << 1) | b1;

    if (data[index] & RGBA16_ALPHA) {
        dst[3] = 0xFF;
    }
}

void N64Palette::copyFrom(GolPaletteBase* arg) {
    N64Palette* src = (N64Palette*)arg;
    u8 rgba[4];

    count = src->getFreeCount();
    for (u32 i = 0; i < count; i++) {
        src->getEntry(rgba, i);
        data[i] = ((rgba[0] & 0xF8) << 8) | ((rgba[1] & 0xF8) << 3) |
                  ((rgba[2] & 0xF8) >> 2) | (rgba[3] >> 7);
    }
}

s32 N64Palette::findColor(u8* rgba) {
    u16 pixel = ((rgba[0] & 0xF8) << 8) | ((rgba[1] & 0xF8) << 3) | ((rgba[2] & 0xF8) >> 2) | (rgba[3] >> 7);
    for (u32 i = 0; i < count; i++) {
        if (data[i] == pixel) {
            return i;
        }
    }
    return -1;
}

void N64Palette::setHeapId(s32 val) {
    gN64PaletteHeapId = val;
}

s32 N64Palette::getFirstFree() {
    return 0;
}

u32 N64Palette::getFreeCount() {
    return count;
}

u32 N64Palette::getCount() {
    return count;
}
