#include "common.h"
#include "types/surface/tiled_surface.h"
#include "types/render/gol_render_device.h"

// The smallest power of two not below n (n itself past 2^31).
static inline u32 roundUpPow2(u32 n) {
    s32 bits = 32;
    u32 p = 1;
    for (s32 i = 0; i < bits; i++) {
        if (p >= n) {
            return p;
        }
        p *= 2;
    }
    return n;
}

// A tile size for `left` pixels: `left` rounded up to a power of two within [min, max], or
// the power of two below when rounding up overshoots by `min` or more.
u32 TiledSurface::func_8001ADA0(u32 min, u32 max, u32 left) {
    if (min < 4) {
        min = 4;
    }
    if (left < min) {
        return min;
    }
    if (max < left) {
        return max;
    }
    u32 n = roundUpPow2(left);
    if (left < n - min) {
        n >>= 1;
        if (n < min) {
            n = min;
        }
    }
    return n;
}

u32 TiledSurface::func_8001AE20(u32 n) {
    return roundUpPow2(n);
}

void TiledSurface::func_8001AE54() {
    flags = 0x22;
    device = NULL;
    rowCount = 0;
    colCount = 0;
    totalWidth = 0;
    totalHeight = 0;
    texFlags = 0;
    colorKey.r = 0;
    colorKey.g = 0;
    colorKey.b = 0;
    colorKey.a = 0xFF;
    unk46.r = 0xFF;
    unk46.g = 0xFF;
    unk46.b = 0xFF;
    unk46.a = 0xFF;
    tileWidths = NULL;
    tileHeights = NULL;
}

void TiledSurface::vfunc7() {
    func_8001AE54();
}

TiledSurface::~TiledSurface() {
    TiledSurface::vfunc7();
}

TiledSurface::TiledSurface() {
    func_8001AE54();
}

void TiledSurface::func_8001AF64(ColorRGBA* dst) {
    *dst = unk46;
}

void TiledSurface::func_8001AF7C(ColorRGBA* src) {
    unk46 = *src;
}

void TiledSurface::func_8001AF94(u32 row, u32 col, s32* w, s32* h) {
    *w = tileWidths[row];
    *h = tileHeights[col];
}

void TiledSurface::func_8001AFC4() {
    flags = (flags & ~6) | 8;
    if (!(flags & 0x30)) {
        flags |= 0x10;
    }
}

void TiledSurface::func_8001AFF0() {
    flags = (flags & ~0x10) | 0x20;
}

void TiledSurface::func_8001B008() {
    flags = (flags & ~0x20) | 0x10;
}

void TiledSurface::func_8001B020() {
    flags &= ~6;
}

void TiledSurface::func_8001B034() {
    flags = (flags & ~2) | 4;
}

void TiledSurface::func_8001B04C() {
    flags = (flags & ~4) | 2;
}

s32 TiledSurface::func_8001B064() {
    return flags & 0x20;
}

s32 TiledSurface::func_8001B070() {
    return flags & 0x10;
}

s32 TiledSurface::func_8001B07C() {
    return flags & 8;
}

s32 TiledSurface::func_8001B088() {
    return flags & 4;
}

s32 TiledSurface::func_8001B094() {
    return flags & 2;
}

s32 TiledSurface::func_8001B0A0() {
    return (flags & 6) == 0;
}

s32 TiledSurface::func_8001B0B0() {
    return flags & 1;
}

void TiledSurface::func_8001B0BC(char* dst) {
    strncpy(dst, (char*)&name, 8);
}

s32 TiledSurface::func_8001B0E4() {
    return flags;
}

GolSurfaceFormat* TiledSurface::func_8001B0F0() {
    return &format;
}

u32 TiledSurface::func_8001B0F8() {
    u32 n = colCount;
    return totalHeight / n;
}

u32 TiledSurface::func_8001B11C() {
    u32 n = rowCount;
    return totalWidth / n;
}

u32 TiledSurface::func_8001B140() {
    return totalHeight;
}

u32 TiledSurface::func_8001B14C() {
    return totalWidth;
}

u32 TiledSurface::func_8001B158() {
    return colCount;
}

u32 TiledSurface::func_8001B164() {
    return rowCount;
}

void TiledSurface::func_8001B170() {
    texFlags |= 4;
}

void TiledSurface::func_8001B180() {
    texFlags = (texFlags & ~8) | 0x10;
}

void TiledSurface::func_8001B194() {
    texFlags = (texFlags & ~0x10) | 8;
}

void TiledSurface::func_8001B1A8(ColorRGBA* dst) {
    *dst = colorKey;
}

s32 TiledSurface::func_8001B1C0() {
    s32 keyed = texFlags & 0x20;
    return keyed != 0;
}

void TiledSurface::func_8001B1D0(GolRenderDevice* dev) {
    device = dev;
}

void TiledSurface::func_8001B1D8(GolTexture_Track* src) {
    name = *src;
}

void TiledSurface::func_8001B200(ColorRGBA* src) {
    colorKey = *src;
    texFlags |= 0x800;
}

void TiledSurface::func_8001B220(u16 v) {
    texFlags = v;
}
