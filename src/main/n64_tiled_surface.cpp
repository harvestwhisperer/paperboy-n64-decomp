#include "common.h"
#include "types/surface/tiled_surface.h"
#include "types/n64_texture.h"
#include "types/render/gol_render_device.h"
#include "types/n64_display_list.h"
#include "types/n64_palette.h"
#include "src/main/n64_tiled_surface.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

s32 gTiledSurfaceHeapId = -1;

N64TiledSurface::N64TiledSurface() {
    this->tileWidths = NULL;
    this->tileHeights = NULL;
    this->tiles = NULL;
}

N64TiledSurface::~N64TiledSurface() {
    this->reset();
}

// Frees the tiles and the size arrays, then resets the base.
void N64TiledSurface::reset() {
    if (this->tiles != NULL) {
        delete[] this->tiles;
        this->tiles = NULL;
    }
    if (this->tileHeights != NULL) {
        delete[] this->tileHeights;
        this->tileHeights = NULL;
    }
    if (this->tileWidths != NULL) {
        delete[] this->tileWidths;
        this->tileWidths = NULL;
    }
    this->TiledSurface::reset();
}

// Allocates the tile widths, one per column.
void N64TiledSurface::allocTileWidths() {
    Heap_PushId(gTiledSurfaceHeapId);
    this->tileWidths = new s32[this->colCount];
    Heap_PopId();
    if (this->tileWidths == NULL) {
        __assert("", NULL, 0, NULL);
    }
}

// Allocates the tile heights, one per row.
void N64TiledSurface::allocTileHeights() {
    Heap_PushId(gTiledSurfaceHeapId);
    this->tileHeights = new s32[this->rowCount];
    Heap_PopId();
    if (this->tileHeights == NULL) {
        __assert("", NULL, 0, NULL);
    }
}

// Allocates the tiles, column by column.
void N64TiledSurface::allocTiles() {
    Heap_PushId(gTiledSurfaceHeapId);
    this->tiles = new N64Texture[this->colCount * this->rowCount];
    Heap_PopId();
    if (this->tiles == NULL) {
        __assert("", NULL, 0, NULL);
    }
}

// The size of tile (col, row).
static inline void tileDims(TiledSurface* ts, u32 col, u32 row, s32* w, s32* h) {
    *w = ts->tileWidths[col];
    *h = ts->tileHeights[row];
}

// Sets up tile (col, row) in the device's format, at its size.
void N64TiledSurface::setupTile(u32 col, u32 row, GolSurfaceFormat* format) {
    s32 w;
    s32 h;

    tileDims(this, col, row, &w, &h);
    this->tiles[col * this->rowCount + row].create(this->device, format, w, h);
}

// Draws the whole image (N64TiledSurface_DrawRegion with the image's own rectangle as the source).
void N64TiledSurface_Draw(void* src, N64RenderContext* ctx, N64DisplayList* dl, f32 a3, GolRect* a4, GolRect* a5) {
    GolRect whole;

    whole.left = 0;
    whole.top = 0;
    whole.right = ((TiledSurface*)src)->totalWidth;
    whole.bottom = ((TiledSurface*)src)->totalHeight;
    N64TiledSurface_DrawRegion(src, ctx, dl, a3, a4, &whole, a5);
}

GolTexture* N64TiledSurface::getTile(u32 col, u32 row) {
    return &this->tiles[col * this->rowCount + row];
}

// Sets the heap the tiles and size arrays are allocated from.
void N64TiledSurface_SetHeapId(s32 heapId) {
    gTiledSurfaceHeapId = heapId;
}

static inline u32 surfaceWidth(GolSurface* surface) {
    return surface->width;
}

static inline u32 surfaceHeight(GolSurface* surface) {
    return surface->height;
}

// Draws the source rectangle `area` (texels) of the tiled image `src` into the screen rectangle
// `dst`, clipped to `clip` (else the render target), as one texture rectangle per tile in view:
// the render state as N64Font::beginDraw has it (no perspective, point filtering, flat shading;
// `color` modulates the texture unless MATERIAL_DECAL draws it as is; the alpha test with
// TEXTURE_COLOR_KEYED), the first tile's palette, then each tile's texture load and texrect scaled
// by the screen/texel ratio. Only while the surface is textured (flag 8).
void N64TiledSurface_DrawRegion(void* src, N64RenderContext* ctx, N64DisplayList* dl, f32 a3, GolRect* dst, GolRect* area, GolRect* clip) {
    TiledSurface* ts = (TiledSurface*)src;
    f32 view[4];  // x0, y0, x1, y1 of the clip rectangle
    f32 from[4];  // of `area`
    f32 to[4];    // of `dst`
    f32 part[4];  // of the part of a tile in view
    Gfx* gfx;
    s32 w;
    s32 h;
    Gfx* start;
    f32 scaleX;
    f32 scaleY;
    f32 tileX1;
    f32 dx;
    f32 dy;

    if (!(ts->flags & MATERIAL_TEXTURED)) {
        return;
    }
    s32 width = surfaceWidth(ctx->getSurface());
    s32 height = surfaceHeight(ctx->getSurface());
    view[0] = 0.0f;
    view[1] = 0.0f;
    view[2] = width;
    view[3] = height;
    if (clip != NULL) {
        if (clip->left > 0) {
            view[0] = clip->left;
        }
        if (clip->top > 0) {
            view[1] = clip->top;
        }
        if (clip->right < width) {
            view[2] = clip->right;
        }
        if (clip->bottom < height) {
            view[3] = clip->bottom;
        }
        if (view[2] <= view[0] || view[3] <= view[1]) {
            return;
        }
    }
    if (dst->right <= dst->left || dst->bottom <= dst->top) {
        return;
    }
    to[0] = dst->left;
    to[1] = dst->top;
    to[2] = dst->right;
    to[3] = dst->bottom;
    if (view[2] < to[0] || view[3] < to[1] || to[2] <= view[0] || to[3] <= view[1]) {
        return;
    }
    if (area->right <= area->left || area->bottom <= area->top) {
        return;
    }
    from[0] = area->left;
    from[1] = area->top;
    from[2] = area->right;
    from[3] = area->bottom;
    scaleX = (to[2] - to[0]) / (from[2] - from[0]);
    scaleY = (to[3] - to[1]) / (from[3] - from[1]);
    f32 stepX = 1.0f / scaleX;
    f32 stepY = 1.0f / scaleY;
    s32 dsdx = (s32)(stepX * 1024.0f);
    s32 dtdy = (s32)(stepY * 1024.0f);
    dx = view[0] - to[0];
    if (dx > 0.0f) {
        from[0] += dx * stepX;
        to[0] = view[0];
    }
    dy = view[1] - to[1];
    if (dy > 0.0f) {
        from[1] += dy * stepY;
        to[1] = view[1];
    }
    dx = view[2] - to[2];
    if (dx < 0.0f) {
        from[2] += dx * stepX;
        to[2] = view[2];
    }
    dy = view[3] - to[3];
    if (dy < 0.0f) {
        from[3] += dy * stepY;
        to[3] = view[3];
    }
    if (!dl->reserve(&gfx, ts->colCount * ts->rowCount * 19 + 40)) {
        return;
    }
    start = gfx;
    GolTexture* first = ts->getTile(0, 0);
    u32 state = ctx->stateFlags;
    gDPPipeSync(gfx++);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    if (!(state & MATERIAL_POINT)) {
        gDPSetTextureFilter(gfx++, G_TF_POINT);
        state |= MATERIAL_POINT;
        state &= ~MATERIAL_BILINEAR;
    }
    if ((ts->flags & MATERIAL_FLAT) && !(state & MATERIAL_FLAT)) {
        gSPClearGeometryMode(gfx++, G_SHADING_SMOOTH);
        state |= MATERIAL_FLAT;
        state &= ~MATERIAL_SMOOTH;
    } else if ((ts->flags & MATERIAL_SMOOTH) && !(state & MATERIAL_SMOOTH)) {
        gSPSetGeometryMode(gfx++, G_SHADING_SMOOTH);
        state |= MATERIAL_SMOOTH;
        state &= ~MATERIAL_FLAT;
    }
    if (ts->flags & MATERIAL_DECAL) {
        if (ts->texFlags & TEXTURE_COLOR_KEYED) {
            gDPSetCombine(gfx++, 0xFFFFFF, 0xFFFCF279);
        } else {
            gDPSetCombine(gfx++, 0xFFFFFF, 0xFFFCF87C);
        }
        state |= MATERIAL_DECAL;
        state &= ~MATERIAL_MODULATE;
    } else {
        if (ts->texFlags & TEXTURE_COLOR_KEYED) {
            gDPSetCombineMode(gfx++, G_CC_MODULATERGBA_PRIM, G_CC_MODULATERGBA_PRIM);
        } else {
            gDPSetCombineMode(gfx++, G_CC_MODULATERGB_PRIM, G_CC_MODULATERGB_PRIM);
        }
        state &= ~(MATERIAL_DECAL | MATERIAL_MODULATE);
        gDPSetPrimColor(gfx++, 0, 0, ts->color.r, ts->color.g, ts->color.b, ts->color.a);
    }
    if (first->flags & TEXTURE_COLOR_KEYED) {
        gDPSetAlphaCompare(gfx++, G_AC_THRESHOLD);
        if (ctx->flags & RENDERDEV_ANTI_ALIAS) {
            gDPSetRenderMode(gfx++, G_RM_AA_TEX_EDGE, G_RM_NOOP2);
        } else {
            gDPSetRenderMode(gfx++, G_RM_TEX_EDGE, G_RM_NOOP2);
        }
        gDPSetBlendColor(gfx++, 0, 0, 0, 0);
        state |= MATERIAL_ALPHA_TEST | MATERIAL_NO_BLEND | MATERIAL_NO_FOG;
        state &= ~(MATERIAL_NO_ALPHA_TEST | MATERIAL_BLEND | MATERIAL_FOG);
        ctx->alphaRef = 0;
    } else {
        if (state & MATERIAL_ALPHA_TEST) {
            gDPSetAlphaCompare(gfx++, G_AC_NONE);
        }
        if (ctx->flags & RENDERDEV_ANTI_ALIAS) {
            if (ctx->flags & RENDERDEV_ZBUFFER_ON) {
                gDPSetRenderMode(gfx++, G_RM_AA_ZB_OPA_SURF, G_RM_NOOP2);
            } else {
                gDPSetRenderMode(gfx++, G_RM_AA_OPA_SURF, G_RM_NOOP2);
            }
        } else if (ctx->flags & RENDERDEV_ZBUFFER_ON) {
            gDPSetRenderMode(gfx++, G_RM_ZB_OPA_SURF, G_RM_NOOP2);
        } else {
            gDPSetRenderMode(gfx++, G_RM_OPA_SURF, G_RM_NOOP2);
        }
        state |= MATERIAL_NO_ALPHA_TEST | MATERIAL_NO_BLEND | MATERIAL_NO_FOG;
        state &= ~(MATERIAL_ALPHA_TEST | MATERIAL_BLEND | MATERIAL_FOG);
    }
    if (!(state & MATERIAL_TEXTURED)) {
        gSPTexture(gfx++, 1, 1, 0, G_TX_RENDERTILE, G_ON);
        state |= MATERIAL_TEXTURED;
    }
    ctx->stateFlags = state;
    if (first->hdr.paletteMask != 0) {
        gDPSetTextureLUT(gfx++, G_TT_RGBA16);
        N64Palette* palette = (N64Palette*)first->getPalette();
        if (first->hdr.bitDepth == 4) {
            gDPLoadTLUT_pal16(gfx++, 0, palette->data);
        } else {
            gDPLoadTLUT_pal256(gfx++, palette->data);
        }
    } else {
        gDPSetTextureLUT(gfx++, G_TT_NONE);
    }
    f32 tileX = 0.0f;
    for (u32 col = 0; col < ts->colCount; col++) {
        f32 tileY = 0.0f;
        for (u32 row = 0; row < ts->rowCount; row++) {
            tileDims(ts, col, row, &w, &h);
            tileX1 = tileX + w;
            f32 tileY1 = tileY + h;
            if (tileX < from[2] && from[0] < tileX1 && tileY < from[3] && from[1] < tileY1) {
                part[0] = tileX;
                part[1] = tileY;
                part[2] = tileX1;
                part[3] = tileY1;
                if (tileX < from[0]) {
                    part[0] = from[0];
                }
                if (from[2] < tileX1) {
                    part[2] = from[2];
                }
                if (tileY < from[1]) {
                    part[1] = from[1];
                }
                if (from[3] < tileY1) {
                    part[3] = from[3];
                }
                dx = part[0] - from[0];
                s32 left = (s32)((to[0] + dx * scaleX) * 4.0f);
                dy = part[1] - from[1];
                s32 top = (s32)((to[1] + dy * scaleY) * 4.0f);
                s32 texS = (s32)((part[0] - tileX) * 32.0f);
                s32 texT = (s32)((part[1] - tileY) * 32.0f);
                dx = part[2] - from[0];
                s32 right = (s32)((to[0] + dx * scaleX) * 4.0f);
                dy = part[3] - from[1];
                s32 bottom = (s32)((to[1] + dy * scaleY) * 4.0f);
                ctx->emitTextureLoad(&gfx, ts->getTile(col, row));
                gSPTextureRectangle(gfx++, left, top, right, bottom, G_TX_RENDERTILE, texS, texT, dsdx, dtdy);
            }
            tileY = tileY1;
        }
        tileX = tileX1;
    }
    gDPPipeSync(gfx++);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    dl->commit(gfx - start);
    ctx->currentTexture = NULL;
}
