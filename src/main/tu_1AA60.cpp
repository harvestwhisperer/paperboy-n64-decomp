#include "common.h"
#include "types/surface/tiled_surface.h"
#include "types/render/gol_render_device.h"
#include "types/gol_img_file.h"
#include "src/main/tu_18120.h"
#include "src/main/tu_29B80.h"

// Loads the image file `name` (a .tga when texFlags & 0x10, else a .bmp) into the tiles.
void TiledSurface::vfunc5() {
    char fileName[9];
    GolSurfaceFormat pf;
    GolImgFile* file;

    *(GolTexture_Track*)fileName = name;
    fileName[8] = 0;
    if (texFlags & 0x10) {
        file = &D_80070508;
    } else {
        file = &D_8006F630;
    }
    file->vfunc3(fileName);
    pf = file->pixelFormat;
    device->vfunc4(&pf, &format, texFlags & 0x20);
    totalWidth = file->unk40;
    totalHeight = file->unk44;
    func_8001A008();
    if (texFlags & 0x20) {
        if (device->flags & 0x200) {
            file->unk9C = D_80002430;
        } else {
            file->unk9C = colorKey;
        }
        file->vfunc7(this, texFlags & 4, (u8*)&colorKey);
    } else {
        file->vfunc7(this, texFlags & 4, NULL);
    }
    file->vfunc4();
}

// Cuts the image into tiles within the device's size limits for this bit depth, then sets the
// tiles up.
#ifdef NON_MATCHING
void TiledSurface::func_8001A008() {  // differs: an argument for GolRenderDevice::vfunc66/67 (no parameter in the ROM); size in s4, not s5
    u32 minW;
    u32 minH;
    u32 maxH;
    s32 pow2;
    s32 square;
    u32 maxW;
    UNK unused;

    pow2 = device->vfunc66(unused);
    square = device->vfunc67(unused);
    if (square && pow2) {
        func_8001A470();
        return;
    }
    GolSurfaceFormat* pf = &format;
    minW = device->vfunc62(pf->bitDepth);
    maxW = device->vfunc63(pf->bitDepth);
    minH = device->vfunc64(pf->bitDepth);
    maxH = device->vfunc65(pf->bitDepth);
    u32 size = 0;
    if (!square) {
        if (pow2) {
            rowCount = (totalWidth - 1) / maxW + 1;
            colCount = (totalHeight - 1) / maxH + 1;
        } else {
            size = maxW;
            if (maxH < maxW) {
                size = maxH;
            }
            rowCount = (totalWidth - 1) / size + 1;
            colCount = (totalHeight - 1) / size + 1;
        }
    } else if (!pow2) {
        size = totalWidth;
        if (totalHeight < size) {
            size = totalHeight;
        }
        size = func_8001AE20(size);
        if (size < minH) {
            size = minH;
        }
        if (maxW < size) {
            size = maxW;
        }
        rowCount = (totalWidth - 1) / size + 1;
        colCount = (totalHeight - 1) / size + 1;
    }
    u32 x = 0;
    vfunc1();
    vfunc2();
    u32 xEnd = 0;
    vfunc3();
    for (u32 row = 0; row < rowCount; row++) {
        u32 w;
        if (square) {
            if (pow2) {
                w = func_8001ADA0(minW, maxW, totalWidth - x);
            } else {
                w = size;
            }
        } else if (!pow2) {
            w = size;
        } else {
            w = maxW;
            if (row == rowCount - 1) {
                w = totalWidth - xEnd;
            }
        }
        if (w < minW) {
            w = minW;
        }
        u32 y = 0;
        u32 yEnd = 0;
        u32 col;
        u32 h;
        for (col = 0; col < colCount; col++) {
            if (square) {
                if (pow2) {
                    h = func_8001ADA0(minW, maxW, totalHeight - y);
                } else {
                    h = size;
                }
            } else if (!pow2) {
                h = size;
            } else if (col == colCount - 1) {
                h = totalHeight - yEnd;
            } else {
                h = maxH;
            }
            if (h < minH) {
                h = minH;
            }
            if (square) {
                w = func_8001AE20(w);
                h = func_8001AE20(h);
            }
            if (!pow2 && w != h) {
                if (h < w) {
                    h = w;
                } else {
                    w = h;
                }
            }
            if (col == 0) {
                tileWidths[row] = w;
            }
            y += h;
            if (row == 0) {
                tileHeights[col] = h;
            }
            yEnd += maxH;
        }
        x += w;
        xEnd += maxW;
    }
    func_8001AC14();
    flags |= 0x281;
}

#else
INCLUDE_ASM("src/main/tu_1AA60", func_8001A008);
#endif

// For devices that need square power-of-two tiles: cuts the shorter side first, then picks
// each tile of the other side from the sizes 1/8x..8x the first side's tiles share.
#ifdef NON_MATCHING
void TiledSurface::func_8001A470() {  // differs: register allocation of the loop counters
    u32 sizes[7];
    s32 shared[7];
    u32 pos;
    u32 i;
    u32 j;
    u32 k;
    u32 n;
    u32 size;
    u32 best;
    u32 bestDiff;
    s32 diff;

    GolSurfaceFormat* pf = &format;
    u32 minW = device->vfunc62(pf->bitDepth);
    u32 maxW = device->vfunc63(pf->bitDepth);
    u32 minH = device->vfunc64(pf->bitDepth);
    u32 maxH = device->vfunc65(pf->bitDepth);
    if (totalWidth < totalHeight) {
        pos = 0;
        rowCount = 0;
        while (pos < totalWidth) {
            pos += func_8001ADA0(minW, maxW, totalWidth - pos);
            rowCount++;
        }
        vfunc1();
        i = 0;
        pos = 0;
        while (pos < totalWidth) {
            tileWidths[i] = func_8001ADA0(minW, maxW, totalWidth - pos);
            pos += tileWidths[i];
            i++;
        }
        for (j = 0; j < rowCount; j++) {
            for (n = 0; n < 7; n++) {
                shared[n] = 0;
            }
            for (k = 0; k < 7; k++) {
                if (k < 3) {
                    size = (u32)tileWidths[j] >> (3 - k);
                } else {
                    size = tileWidths[j] << (k - 3);
                }
                if (j == 0) {
                    sizes[k] = size;
                    shared[k] = 1;
                } else {
                    for (n = 0; n < 7; n++) {
                        if (size == sizes[n]) {
                            shared[n] = 1;
                        }
                    }
                }
            }
            for (n = 0; n < 7; n++) {
                if (!shared[n]) {
                    sizes[n] = 0;
                }
            }
        }
        k = 0;
        while (sizes[k] == 0) {
            if (++k >= 7) {
                break;
            }
        }
        pos = 0;
        colCount = 0;
        while (pos < totalHeight) {
            size = func_8001ADA0(minH, maxH, totalHeight - pos);
            best = 7;
            bestDiff = ~0;
            for (k = 0; k < 7; k++) {
                diff = sizes[k] - size;
                if (diff < 0) {
                    diff = -diff;
                }
                if (sizes[k] != 0 && (u32)diff < bestDiff) {
                    best = k;
                    bestDiff = diff;
                }
            }
            pos += sizes[best];
            colCount++;
        }
        vfunc2();
        i = 0;
        pos = 0;
        while (pos < totalHeight) {
            size = func_8001ADA0(minH, maxH, totalHeight - pos);
            best = 7;
            bestDiff = ~0;
            for (k = 0; k < 7; k++) {
                diff = sizes[k] - size;
                if (diff < 0) {
                    diff = -diff;
                }
                if (sizes[k] != 0 && (u32)diff < bestDiff) {
                    best = k;
                    bestDiff = diff;
                }
            }
            tileHeights[i] = sizes[best];
            pos += sizes[best];
            i++;
        }
    } else {
        pos = 0;
        colCount = 0;
        while (pos < totalHeight) {
            pos += func_8001ADA0(minH, maxH, totalHeight - pos);
            colCount++;
        }
        vfunc2();
        i = 0;
        pos = 0;
        while (pos < totalHeight) {
            tileHeights[i] = func_8001ADA0(minH, maxH, totalHeight - pos);
            pos += tileHeights[i];
            i++;
        }
        for (j = 0; j < colCount; j++) {
            for (n = 0; n < 7; n++) {
                shared[n] = 0;
            }
            for (k = 0; k < 7; k++) {
                if (k < 3) {
                    size = (u32)tileHeights[j] >> (3 - k);
                } else {
                    size = tileHeights[j] << (k - 3);
                }
                if (j == 0) {
                    sizes[k] = size;
                    shared[k] = 1;
                } else {
                    for (n = 0; n < 7; n++) {
                        if (size == sizes[n]) {
                            shared[n] = 1;
                        }
                    }
                }
            }
            for (n = 0; n < 7; n++) {
                if (!shared[n]) {
                    sizes[n] = 0;
                }
            }
        }
        k = 0;
        while (sizes[k] == 0) {
            if (++k >= 7) {
                break;
            }
        }
        pos = 0;
        rowCount = 0;
        while (pos < totalWidth) {
            size = func_8001ADA0(minW, maxW, totalWidth - pos);
            best = 7;
            bestDiff = ~0;
            for (k = 0; k < 7; k++) {
                diff = sizes[k] - size;
                if (diff < 0) {
                    diff = -diff;
                }
                if (sizes[k] != 0 && (u32)diff < bestDiff) {
                    best = k;
                    bestDiff = diff;
                }
            }
            pos += sizes[best];
            rowCount++;
        }
        vfunc1();
        i = 0;
        pos = 0;
        while (pos < totalWidth) {
            size = func_8001ADA0(minW, maxW, totalWidth - pos);
            best = 7;
            bestDiff = ~0;
            for (k = 0; k < 7; k++) {
                diff = sizes[k] - size;
                if (diff < 0) {
                    diff = -diff;
                }
                if (sizes[k] != 0 && (u32)diff < bestDiff) {
                    best = k;
                    bestDiff = diff;
                }
            }
            tileWidths[i] = sizes[best];
            pos += sizes[best];
            i++;
        }
    }
    vfunc3();
    func_8001AC14();
    flags |= 0x281;
}

#else
INCLUDE_ASM("src/main/tu_1AA60", func_8001A470);
#endif

// Sets up every tile not yet set up, with this surface's format, flags and colour key.
void TiledSurface::func_8001AC14() {
    for (u32 row = 0; row < rowCount; row++) {
        for (u32 col = 0; col < colCount; col++) {
            GolTexture* tile = vfunc8(row, col);
            if (tile->unk22 & 1) {
                continue;
            }
            u16 fl = texFlags;
            if (device->vfunc68()) {
                fl |= 0x40;
            }
            if ((fl & 0x20) && (device->flags & 0x200)) {
                fl |= 0x80;
            }
            tile->flags = fl;
            tile->unk34 = 0;
            tile->unk30 = colorKey;
            tile->unk30.a = 0;
            tile->flags |= 0x800;
            vfunc4(row, col, &format);
        }
    }
}

INCLUDE_ASM("src/main/tu_1AA60", func_8001AD40);

INCLUDE_ASM("src/main/tu_1AA60", func_8001AD6C);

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

#ifdef NON_MATCHING
TiledSurface::~TiledSurface() {  // differs: none; its atlas row is still func_8001AEC0
    TiledSurface::vfunc7();
}
#else
INCLUDE_ASM("src/main/tu_1AA60", func_8001AEC0);
// The compiler's names for the destructor and the vtable (D_800015D0) until the atlas has them.
asm(".globl _._12TiledSurface\n.set _._12TiledSurface, func_8001AEC0\n"
    ".set D_800015D0, _vt.12TiledSurface");
#endif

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
