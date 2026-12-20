#include "common.h"
#include "types/surface/tiled_surface.h"
#include "types/render/gol_render_device.h"
#include "types/gol_img_file.h"
#include "src/main/tiled_surface.h"
#include "src/main/gol_font_base.h"
#include "src/main/gol_texture.h"

// Built -O3 (Makefile O3_SRCS): the functions small enough to inline are deferred to the end of the
// TU and emitted in reverse order of definition, after the image readers' static constructor and
// destructor; the others come out in place. So the source order of the small ones is the reverse
// of the ROM's.

// The readers of the two image formats.
GolBmpFile gBmpReader;
GolTgaFile gTgaReader;

void TiledSurface::setTexFlags(u16 v) {
    texFlags = v;
}

void TiledSurface::setColorKey(ColorRGBA* src) {
    colorKey = *src;
    texFlags |= TEXTURE_COLOR_KEY_SET;
}

void TiledSurface::setName(GolResourceName* src) {
    name = *src;
}

void TiledSurface::setDevice(GolRenderDevice* dev) {
    device = dev;
}

s32 TiledSurface::isColorKeyed() {
    s32 keyed = texFlags & TEXTURE_COLOR_KEYED;
    return keyed != 0;
}

void TiledSurface::getColorKey(ColorRGBA* dst) {
    *dst = colorKey;
}

void TiledSurface::useBmp() {
    texFlags = (texFlags & ~TEXTURE_TGA) | TEXTURE_BMP;
}

void TiledSurface::useTga() {
    texFlags = (texFlags & ~TEXTURE_BMP) | TEXTURE_TGA;
}

void TiledSurface::setFlipped() {
    texFlags |= TEXTURE_FLIPPED;
}

u32 TiledSurface::getColCount() {
    return colCount;
}

u32 TiledSurface::getRowCount() {
    return rowCount;
}

u32 TiledSurface::getTotalWidth() {
    return totalWidth;
}

u32 TiledSurface::getTotalHeight() {
    return totalHeight;
}

u32 TiledSurface::getAvgTileWidth() {
    u32 n = colCount;
    return totalWidth / n;
}

u32 TiledSurface::getAvgTileHeight() {
    u32 n = rowCount;
    return totalHeight / n;
}

GolSurfaceFormat* TiledSurface::getFormat() {
    return &format;
}

s32 TiledSurface::getFlags() {
    return flags;
}

void TiledSurface::getName(char* dst) {
    strncpy(dst, (char*)&name, 8);
}

s32 TiledSurface::isLoaded() {
    return flags & MATERIAL_LOADED;
}

s32 TiledSurface::isUnshaded() {
    return (flags & (MATERIAL_FLAT | MATERIAL_SMOOTH)) == 0;
}

s32 TiledSurface::isFlatShaded() {
    return flags & MATERIAL_FLAT;
}

s32 TiledSurface::isSmoothShaded() {
    return flags & MATERIAL_SMOOTH;
}

s32 TiledSurface::isTextured() {
    return flags & MATERIAL_TEXTURED;
}

s32 TiledSurface::isDecal() {
    return flags & MATERIAL_DECAL;
}

s32 TiledSurface::isModulated() {
    return flags & MATERIAL_MODULATE;
}

void TiledSurface::setFlatShaded() {
    flags = (flags & ~MATERIAL_SMOOTH) | MATERIAL_FLAT;
}

void TiledSurface::setSmoothShaded() {
    flags = (flags & ~MATERIAL_FLAT) | MATERIAL_SMOOTH;
}

void TiledSurface::setUnshaded() {
    flags &= ~(MATERIAL_FLAT | MATERIAL_SMOOTH);
}

void TiledSurface::setDecal() {
    flags = (flags & ~MATERIAL_MODULATE) | MATERIAL_DECAL;
}

void TiledSurface::setModulated() {
    flags = (flags & ~MATERIAL_DECAL) | MATERIAL_MODULATE;
}

void TiledSurface::setTextured() {
    flags = (flags & ~(MATERIAL_FLAT | MATERIAL_SMOOTH)) | MATERIAL_TEXTURED;
    if (!(flags & (MATERIAL_DECAL | MATERIAL_MODULATE))) {
        flags |= MATERIAL_DECAL;
    }
}

void TiledSurface::getTileSize(u32 col, u32 row, s32* w, s32* h) {
    *w = tileWidths[col];
    *h = tileHeights[row];
}

void TiledSurface::setColor(ColorRGBA* src) {
    color = *src;
}

void TiledSurface::getColor(ColorRGBA* dst) {
    *dst = color;
}

TiledSurface::TiledSurface() {
    clear();
}

TiledSurface::~TiledSurface() {
    TiledSurface::reset();
}

void TiledSurface::reset() {
    clear();
}

void TiledSurface::clear() {
    flags = MATERIAL_FLAT | MATERIAL_MODULATE;
    device = NULL;
    colCount = 0;
    rowCount = 0;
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

// Loads the image file `name` (a .tga when texFlags & TEXTURE_TGA, else a .bmp) into the tiles.
void TiledSurface::load() {
    char fileName[9];
    GolSurfaceFormat pf;
    GolImgFile* file;

    *(GolResourceName*)fileName = name;
    fileName[8] = 0;
    if (texFlags & TEXTURE_TGA) {
        file = &gTgaReader;
    } else {
        file = &gBmpReader;
    }
    file->open(fileName);
    pf = file->pixelFormat;
    device->findFormat(&pf, &format, texFlags & TEXTURE_COLOR_KEYED);
    totalWidth = file->width;
    totalHeight = file->height;
    computeGrid();
    if (texFlags & TEXTURE_COLOR_KEYED) {
        if (device->flags & RENDERDEV_COLOR_KEY_ALPHA) {
            file->keyReplaceColor = gZeroColorKey;
        } else {
            file->keyReplaceColor = colorKey;
        }
        file->readToTiledSurface(this, texFlags & TEXTURE_FLIPPED, (u8*)&colorKey);
    } else {
        file->readToTiledSurface(this, texFlags & TEXTURE_FLIPPED, NULL);
    }
    file->close();
}

// Cuts the image into tiles within the device's size limits for this bit depth, then sets the
// tiles up.
void TiledSurface::computeGrid() {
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
            colCount = (totalWidth - 1) / maxW + 1;
            rowCount = (totalHeight - 1) / maxH + 1;
        } else {
            size = maxW;
            if (maxH < maxW) {
                size = maxH;
            }
            colCount = (totalWidth - 1) / size + 1;
            rowCount = (totalHeight - 1) / size + 1;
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
        colCount = (totalWidth - 1) / size + 1;
        rowCount = (totalHeight - 1) / size + 1;
    }
    u32 x = 0;
    allocTileWidths();
    allocTileHeights();
    u32 col = 0;
    allocTiles();
    for (; col < colCount; col++) {
        u32 w;
        if (square && pow2) {
            w = pickTileSize(minW, maxW, totalWidth - x);
        } else if (!pow2) {
            w = size;
        } else if (col == colCount - 1) {
            w = totalWidth - col * maxW;
        } else {
            w = maxW;
        }
        if (w < minW) {
            w = minW;
        }
        u32 y = 0;
        u32 row;
        u32 h;
        for (row = 0; row < rowCount; row++) {
            if (square && pow2) {
                h = pickTileSize(minW, maxW, totalHeight - y);
            } else if (!pow2) {
                h = size;
            } else if (row == rowCount - 1) {
                h = totalHeight - row * maxH;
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
            if (row == 0) {
                tileWidths[col] = w;
            }
            y += h;
            if (col == 0) {
                tileHeights[row] = h;
            }
        }
        x += w;
    }
    setupTiles();
    flags |= MATERIAL_LOADED | MATERIAL_NO_ALPHA_TEST | MATERIAL_NO_BLEND;
}

// For devices that need square power-of-two tiles: cuts the shorter side first, then picks
// each tile of the other side from the sizes 1/8x..8x the first side's tiles share.
void TiledSurface::computeGridPow2() {
    u32 sizes[7];
    s32 shared[7];
    u32 pos;
    u32 i;
    u32 j; // the tile whose sizes are compared; then the index of the closest shared size
    u32 k; // the shift of the size; then the closest size's difference
    u32 n;
    u32 size;
    s32 diff;

    GolSurfaceFormat* pf = &format;
    u32 minW = device->getMinTextureWidth(pf->bitDepth);
    u32 maxW = device->getMaxTextureWidth(pf->bitDepth);
    u32 minH = device->getMinTextureHeight(pf->bitDepth);
    u32 maxH = device->getMaxTextureHeight(pf->bitDepth);
    if (totalWidth < totalHeight) {
        pos = 0;
        colCount = 0;
        while (pos < totalWidth) {
            pos += pickTileSize(minW, maxW, totalWidth - pos);
            colCount++;
        }
        allocTileWidths();
        i = 0;
        pos = 0;
        while (pos < totalWidth) {
            tileWidths[i] = pickTileSize(minW, maxW, totalWidth - pos);
            pos += tileWidths[i];
            i++;
        }
        for (j = 0; j < colCount; j++) {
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
        n = 0;
        while (sizes[n] == 0) {
            if (++n >= 7) {
                break;
            }
        }
        pos = 0;
        rowCount = 0;
        while (pos < totalHeight) {
            size = pickTileSize(minH, maxH, totalHeight - pos);
            j = 7;
            k = ~0;
            for (n = 0; n < 7; n++) {
                diff = sizes[n] - size;
                if (diff < 0) {
                    diff = -diff;
                }
                if (sizes[n] != 0 && (u32)diff < k) {
                    j = n;
                    k = diff;
                }
            }
            pos += sizes[j];
            rowCount++;
        }
        allocTileHeights();
        i = 0;
        pos = 0;
        while (pos < totalHeight) {
            size = pickTileSize(minH, maxH, totalHeight - pos);
            j = 7;
            k = ~0;
            for (n = 0; n < 7; n++) {
                diff = sizes[n] - size;
                if (diff < 0) {
                    diff = -diff;
                }
                if (sizes[n] != 0 && (u32)diff < k) {
                    j = n;
                    k = diff;
                }
            }
            tileHeights[i] = sizes[j];
            pos += sizes[j];
            i++;
        }
    } else {
        pos = 0;
        rowCount = 0;
        while (pos < totalHeight) {
            pos += pickTileSize(minH, maxH, totalHeight - pos);
            rowCount++;
        }
        allocTileHeights();
        i = 0;
        pos = 0;
        while (pos < totalHeight) {
            tileHeights[i] = pickTileSize(minH, maxH, totalHeight - pos);
            pos += tileHeights[i];
            i++;
        }
        for (j = 0; j < rowCount; j++) {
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
        n = 0;
        while (sizes[n] == 0) {
            if (++n >= 7) {
                break;
            }
        }
        pos = 0;
        colCount = 0;
        while (pos < totalWidth) {
            size = pickTileSize(minW, maxW, totalWidth - pos);
            j = 7;
            k = ~0;
            for (n = 0; n < 7; n++) {
                diff = sizes[n] - size;
                if (diff < 0) {
                    diff = -diff;
                }
                if (sizes[n] != 0 && (u32)diff < k) {
                    j = n;
                    k = diff;
                }
            }
            pos += sizes[j];
            colCount++;
        }
        allocTileWidths();
        i = 0;
        pos = 0;
        while (pos < totalWidth) {
            size = pickTileSize(minW, maxW, totalWidth - pos);
            j = 7;
            k = ~0;
            for (n = 0; n < 7; n++) {
                diff = sizes[n] - size;
                if (diff < 0) {
                    diff = -diff;
                }
                if (sizes[n] != 0 && (u32)diff < k) {
                    j = n;
                    k = diff;
                }
            }
            tileWidths[i] = sizes[j];
            pos += sizes[j];
            i++;
        }
    }
    allocTiles();
    setupTiles();
    flags |= MATERIAL_LOADED | MATERIAL_NO_ALPHA_TEST | MATERIAL_NO_BLEND;
}

// Sets up every tile not yet set up, with this surface's format, flags and colour key.
void TiledSurface::setupTiles() {
    for (u32 col = 0; col < colCount; col++) {
        for (u32 row = 0; row < rowCount; row++) {
            GolTexture* tile = getTile(col, row);
            if (tile->surfaceFlags & SURFACE_ALLOCATED) {
                continue;
            }
            u16 fl = texFlags;
            if (device->vfunc68()) {
                fl |= TEXTURE_40;
            }
            if ((fl & TEXTURE_COLOR_KEYED) && (device->flags & RENDERDEV_COLOR_KEY_ALPHA)) {
                fl |= TEXTURE_COLOR_KEY_ALPHA;
            }
            tile->flags = fl;
            tile->param = 0;
            tile->colorKey = colorKey;
            tile->colorKey.a = 0;
            tile->flags |= TEXTURE_COLOR_KEY_SET;
            setupTile(col, row, &format);
        }
    }
}

// The smallest power of two not below n (n itself past 2^31).
u32 TiledSurface::roundUpPow2(u32 n) {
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
    u32 n = roundUpPow2(left);
    if (left < n - min) {
        n >>= 1;
        if (n < min) {
            n = min;
        }
    }
    return n;
}
