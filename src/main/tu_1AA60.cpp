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

    pow2 = device->vfunc66();
    square = device->vfunc67();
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
