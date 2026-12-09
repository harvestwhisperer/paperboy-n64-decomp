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
u32 TiledSurface::pickTileSize(u32 min, u32 max, u32 left) {
    if (min < 4) {
        min = 4;
    }
    if (left < min) {
        return min;
    }
    if (max < left) {
        return max;
    }
    u32 n = ::roundUpPow2(left);
    if (left < n - min) {
        n >>= 1;
        if (n < min) {
            n = min;
        }
    }
    return n;
}

u32 TiledSurface::roundUpPow2(u32 n) {
    return ::roundUpPow2(n);
}

void TiledSurface::clear() {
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
    color.r = 0xFF;
    color.g = 0xFF;
    color.b = 0xFF;
    color.a = 0xFF;
    tileWidths = NULL;
    tileHeights = NULL;
}

void TiledSurface::reset() {
    clear();
}

TiledSurface::~TiledSurface() {
    TiledSurface::reset();
}

TiledSurface::TiledSurface() {
    clear();
}

void TiledSurface::getColor(ColorRGBA* dst) {
    *dst = color;
}

void TiledSurface::setColor(ColorRGBA* src) {
    color = *src;
}

void TiledSurface::getTileSize(u32 row, u32 col, s32* w, s32* h) {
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

s32 TiledSurface::isLoaded() {
    return flags & 1;
}

void TiledSurface::getName(char* dst) {
    strncpy(dst, (char*)&name, 8);
}

s32 TiledSurface::getFlags() {
    return flags;
}

GolSurfaceFormat* TiledSurface::getFormat() {
    return &format;
}

u32 TiledSurface::getAvgTileHeight() {
    u32 n = colCount;
    return totalHeight / n;
}

u32 TiledSurface::getAvgTileWidth() {
    u32 n = rowCount;
    return totalWidth / n;
}

u32 TiledSurface::getTotalHeight() {
    return totalHeight;
}

u32 TiledSurface::getTotalWidth() {
    return totalWidth;
}

u32 TiledSurface::getColCount() {
    return colCount;
}

u32 TiledSurface::getRowCount() {
    return rowCount;
}

void TiledSurface::func_8001B170() {
    texFlags |= 4;
}

void TiledSurface::useTga() {
    texFlags = (texFlags & ~8) | 0x10;
}

void TiledSurface::useBmp() {
    texFlags = (texFlags & ~0x10) | 8;
}

void TiledSurface::getColorKey(ColorRGBA* dst) {
    *dst = colorKey;
}

s32 TiledSurface::isColorKeyed() {
    s32 keyed = texFlags & 0x20;
    return keyed != 0;
}

void TiledSurface::setDevice(GolRenderDevice* dev) {
    device = dev;
}

void TiledSurface::setName(GolResourceName* src) {
    name = *src;
}

void TiledSurface::setColorKey(ColorRGBA* src) {
    colorKey = *src;
    texFlags |= 0x800;
}

void TiledSurface::setTexFlags(u16 v) {
    texFlags = v;
}
