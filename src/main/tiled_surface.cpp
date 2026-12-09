#include "common.h"
#include "types/surface/tiled_surface.h"
#include "types/render/gol_render_device.h"
#include "types/gol_img_file.h"
#include "src/main/tiled_surface.h"
#include "src/main/gol_font_base.h"
#include "src/main/gol_texture.h"

// Loads the image file `name` (a .tga when texFlags & 0x10, else a .bmp) into the tiles.
void TiledSurface::load() {
    char fileName[9];
    GolSurfaceFormat pf;
    GolImgFile* file;

    *(GolResourceName*)fileName = name;
    fileName[8] = 0;
    if (texFlags & 0x10) {
        file = &gTgaReader;
    } else {
        file = &gBmpReader;
    }
    file->open(fileName);
    pf = file->pixelFormat;
    device->findFormat(&pf, &format, texFlags & 0x20);
    totalWidth = file->width;
    totalHeight = file->height;
    computeGrid();
    if (texFlags & 0x20) {
        if (device->flags & 0x200) {
            file->keyReplaceColor = gZeroColorKey;
        } else {
            file->keyReplaceColor = colorKey;
        }
        file->readToTiledSurface(this, texFlags & 4, (u8*)&colorKey);
    } else {
        file->readToTiledSurface(this, texFlags & 4, NULL);
    }
    file->close();
}

// Cuts the image into tiles within the device's size limits for this bit depth, then sets the
// tiles up.
#ifdef NON_MATCHING
void TiledSurface::computeGrid() {  // differs: size and the col * maxH induction variable swap s4/s5
    u32 minW;
    u32 minH;
    u32 maxH;
    s32 pow2;
    s32 square;
    u32 maxW;

    pow2 = device->needsPow2Textures();
    square = device->needsSquareTextures();
    if (square && pow2) {
        computeGridPow2();
        return;
    }
    GolSurfaceFormat* pf = &format;
    minW = device->getMinTextureWidth(pf->bitDepth);
    maxW = device->getMaxTextureWidth(pf->bitDepth);
    minH = device->getMinTextureHeight(pf->bitDepth);
    maxH = device->getMaxTextureHeight(pf->bitDepth);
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
        if (totalHeight < totalWidth) {
            size = totalHeight;
        } else {
            size = totalWidth;
        }
        size = roundUpPow2(size);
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
    allocTileWidths();
    allocTileHeights();
    u32 row = 0;
    allocTiles();
    for (; row < rowCount; row++) {
        u32 w;
        if (square) {
            if (pow2) {
                w = pickTileSize(minW, maxW, totalWidth - x);
            } else {
                w = size;
            }
        } else if (pow2 == 0) {
            w = size;
        } else if (row == rowCount - 1) {
            w = totalWidth - row * maxW;
        } else {
            w = maxW;
        }
        if (w < minW) {
            w = minW;
        }
        u32 y = 0;
        u32 col;
        u32 h;
        for (col = 0; col < colCount; col++) {
            if (square) {
                if (pow2) {
                    h = pickTileSize(minW, maxW, totalHeight - y);
                } else {
                    h = size;
                }
            } else if (!pow2) {
                h = size;
            } else if (col == colCount - 1) {
                h = totalHeight - col * maxH;
            } else {
                h = maxH;
            }
            if (h < minH) {
                h = minH;
            }
            if (square) {
                w = roundUpPow2(w);
                h = roundUpPow2(h);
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
        }
        x += w;
    }
    setupTiles();
    flags |= 0x281;
}

#else
INCLUDE_ASM("src/main/tiled_surface", computeGrid__12TiledSurface);
#endif

// For devices that need square power-of-two tiles: cuts the shorter side first, then picks
// each tile of the other side from the sizes 1/8x..8x the first side's tiles share.
#ifdef NON_MATCHING
void TiledSurface::computeGridPow2() {  // differs: register allocation of the loop counters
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
    u32 minW = device->getMinTextureWidth(pf->bitDepth);
    u32 maxW = device->getMaxTextureWidth(pf->bitDepth);
    u32 minH = device->getMinTextureHeight(pf->bitDepth);
    u32 maxH = device->getMaxTextureHeight(pf->bitDepth);
    if (totalWidth < totalHeight) {
        pos = 0;
        rowCount = 0;
        while (pos < totalWidth) {
            pos += pickTileSize(minW, maxW, totalWidth - pos);
            rowCount++;
        }
        allocTileWidths();
        i = 0;
        pos = 0;
        while (pos < totalWidth) {
            tileWidths[i] = pickTileSize(minW, maxW, totalWidth - pos);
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
            size = pickTileSize(minH, maxH, totalHeight - pos);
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
        allocTileHeights();
        i = 0;
        pos = 0;
        while (pos < totalHeight) {
            size = pickTileSize(minH, maxH, totalHeight - pos);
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
            pos += pickTileSize(minH, maxH, totalHeight - pos);
            colCount++;
        }
        allocTileHeights();
        i = 0;
        pos = 0;
        while (pos < totalHeight) {
            tileHeights[i] = pickTileSize(minH, maxH, totalHeight - pos);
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
            size = pickTileSize(minW, maxW, totalWidth - pos);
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
        allocTileWidths();
        i = 0;
        pos = 0;
        while (pos < totalWidth) {
            size = pickTileSize(minW, maxW, totalWidth - pos);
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
    allocTiles();
    setupTiles();
    flags |= 0x281;
}

#else
INCLUDE_ASM("src/main/tiled_surface", computeGridPow2__12TiledSurface);
#endif

// Sets up every tile not yet set up, with this surface's format, flags and colour key.
void TiledSurface::setupTiles() {
    for (u32 row = 0; row < rowCount; row++) {
        for (u32 col = 0; col < colCount; col++) {
            GolTexture* tile = getTile(row, col);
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
            tile->param = 0;
            tile->colorKey = colorKey;
            tile->colorKey.a = 0;
            tile->flags |= 0x800;
            setupTile(row, col, &format);
        }
    }
}

#ifdef NON_MATCHING
// The two global image readers; the compiler writes their static constructor and destructor.
// differs: -O2 emits _GLOBAL_.D before _GLOBAL_.I; under -O3 they come out in the ROM's order
// and code (docs/compiler.md, research/decomp/main_tiled_surface.md)
GolBmpFile gBmpReader;
GolTgaFile gTgaReader;
#else
INCLUDE_ASM("src/main/tiled_surface", _GLOBAL_.I.gBmpReader);

INCLUDE_ASM("src/main/tiled_surface", _GLOBAL_.D.gBmpReader);
#endif
