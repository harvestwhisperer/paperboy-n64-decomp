#include "common.h"
#include "types/gol_texture_palette.h"
#include "src/main/gol_texture_palette.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

s32 gTexturePaletteHeapId = -1;

void GolTexturePalette::setHeapId(s32 heap) {
    gTexturePaletteHeapId = heap;
}

u32 GolTexturePalette::getCount() {
    return count;
}

u32 GolTexturePalette::getFreeCount() {
    return count;
}

s32 GolTexturePalette::getFirstFree() {
    return 0;
}

s32 GolTexturePalette::findColor(u8* bytes) {
    ColorRGBA* color = (ColorRGBA*)bytes;
    for (u32 i = 0; i < count; i++) {
        if (data[i].r != color->r)
            continue;
        if (data[i].g != color->g)
            continue;
        if (data[i].b != color->b)
            continue;
        if (data[i].a != color->a)
            continue;
        return i;
    }
    return -1;
}

void GolTexturePalette::copyFrom(GolPaletteBase* src) {
    s32 num = src->getFreeCount();
    src->getEntries((u8*)data, 0, num);
}

void GolTexturePalette::getEntry(u8* bytes, s32 index) {
    ColorRGBA* dst = (ColorRGBA*)bytes;
    dst->r = data[index].r;
    dst->g = data[index].g;
    dst->b = data[index].b;
    dst->a = data[index].a;
}

void GolTexturePalette::setEntries(ColorRGBA* colors, s32 start, u32 num) {
    ColorRGBA* src = (ColorRGBA*)colors;
    for (u32 i = 0; i < num; i++) {
        data[i + start].r = src[i].r;
        data[i + start].g = src[i].g;
        data[i + start].b = src[i].b;
        data[i + start].a = src[i].a;
    }
}

void GolTexturePalette::getEntries(u8* bytes, s32 start, u32 num) {
    ColorRGBA* dst = (ColorRGBA*)bytes;
    for (u32 i = 0; i < num; i++) {
        dst[i].r = data[i + start].r;
        dst[i].g = data[i + start].g;
        dst[i].b = data[i + start].b;
        dst[i].a = data[i + start].a;
    }
}

void GolTexturePalette::free() {
    count = 0;
    if (data != NULL) {
        delete[] data;
        data = NULL;
    }
}

void GolTexturePalette::allocate(GolSurfaceFormat* pf) {
    if (data != NULL) {
        free();
    }
    count = 1 << pf->bitDepth;
    Heap_PushId(gTexturePaletteHeapId);
    data = new ColorRGBA[count];
    Heap_PopId();
    if (data == NULL) {
        __assert("", 0, 0, 0);
    }
    for (u32 i = 0; i < count; i++) {
        data[i].r = 0;
        data[i].g = 0;
        data[i].b = 0;
        data[i].a = 0;
    }
}

GolTexturePalette::~GolTexturePalette() {
    free();
}

GolTexturePalette::GolTexturePalette() {
    data = NULL;
    count = 0;
}

ColorRGBA* GolTexturePalette::getData() {
    return data;
}

s32 GolTexturePalette::hasData() {
    return data != NULL;
}
