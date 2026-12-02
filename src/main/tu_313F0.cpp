#include "common.h"
#include "types/unk_80002CF8.h"
#include "src/main/tu_313F0.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_7FE0.h"

s32 D_80072C10 = -1;

void Unk_80002CF8::vfunc1(u8* dst, s32 start, u32 num) {
    ColorRGBA* colors = (ColorRGBA*)dst;
    u32 i = 0;
    if (num != 0) {
        do {
            colors[i].r = (data[i + start] & 0xF800) >> 8;

            u16 px = data[i + start];
            s32 g6 = px & 0x40;
            colors[i].g = ((px & 0x7C0) >> 3) | (g6 << 2) | (g6 << 1) | g6;

            u16 px2 = data[i + start];
            colors[i].a = 0;
            s32 bmask = px2 & 0x3E;
            s32 b1 = px2 & 0x2;
            colors[i].b = (bmask << 2) | (b1 << 2) | (b1 << 1) | b1;

            if (data[i + start] & 0x1) {
                colors[i].a = 0xFF;
            }
            i++;
        } while (i < num);
    }
}

u32 Unk_80002CF8::vfunc8() {
    return count;
}

u32 Unk_80002CF8::vfunc7() {
    return count;
}

s32 Unk_80002CF8::vfunc6() {
    return 0;
}

void Unk_80002CF8::func_800308D8(s32 val) {
    D_80072C10 = val;
}

s32 Unk_80002CF8::vfunc5(u8* rgba) {
    u16 pixel = ((rgba[0] & 0xF8) << 8) | ((rgba[1] & 0xF8) << 3) | ((rgba[2] & 0xF8) >> 2) | (rgba[3] >> 7);
    for (u32 i = 0; i < count; i++) {
        if (data[i] == pixel) {
            return i;
        }
    }
    return -1;
}

void Unk_80002CF8::vfunc4(GolPaletteBase* arg) {
    Unk_80002CF8* src = (Unk_80002CF8*)arg;
    u8 rgba[4];

    count = src->vfunc7();
    for (u32 i = 0; i < count; i++) {
        src->vfunc3(rgba, i);
        data[i] = ((rgba[0] & 0xF8) << 8) | ((rgba[1] & 0xF8) << 3) |
                  ((rgba[2] & 0xF8) >> 2) | (rgba[3] >> 7);
    }
}

void Unk_80002CF8::vfunc3(u8* dst, s32 index) {
    dst[0] = (data[index] & 0xF800) >> 8;

    u16 px = data[index];
    s32 g6 = px & 0x40;
    dst[1] = ((px & 0x7C0) >> 3) | (g6 << 2) | (g6 << 1) | g6;

    u16 px2 = data[index];
    dst[3] = 0;
    s32 bmask = px2 & 0x3E;
    s32 b1 = px2 & 0x2;
    dst[2] = (bmask << 2) | (b1 << 2) | (b1 << 1) | b1;

    if (data[index] & 0x1) {
        dst[3] = 0xFF;
    }
}

void Unk_80002CF8::vfunc2(ColorRGBA* colors, s32 start, u32 num) {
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

void Unk_80002CF8::func_80030B50() {
    count = 0;
    if (data != NULL) {
        delete[] data;
        data = NULL;
    }
}

void Unk_80002CF8::func_80030B88(GolSurfaceFormat* pf) {
    if (data != NULL) {
        func_80030B50();
    }

    u32 n = 1 << pf->bitDepth;
    count = n;
    func_8004B3BC(D_80072C10);
    data = new u16[count];
    func_8004B390();

    if (data == NULL) {
        func_800079A8("", 0, 0, 0);
    }

    for (u32 i = 0; i < count; i++) {
        data[i] = 0;
    }
}

Unk_80002CF8::~Unk_80002CF8() {
    func_80030B50();
}

Unk_80002CF8::Unk_80002CF8() {
    data = NULL;
    count = 0;
}

s32 Unk_80002CF8::func_80030CB0() {
    return D_80072C10;
}

u16* Unk_80002CF8::func_80030CC0() {
    return data;
}

s32 Unk_80002CF8::func_80030CCC() {
    return data != 0;
}
