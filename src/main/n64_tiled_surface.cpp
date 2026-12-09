#include "common.h"
#include "types/surface/tiled_surface.h"
#include "types/n64_texture.h"
#include "types/render/gol_render_device.h"
#include "types/n64_display_list.h"
#include "types/n64_palette.h"
#include "src/main/n64_tiled_surface.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

INCLUDE_RODATA("src/main/n64_tiled_surface", D_80002A60);

// Draws the source rectangle `area` (texels) of the tiled image `src` into the screen rectangle
// `dst`, clipped to `clip` (else the render target), as one texture rectangle per tile in view:
// the render state as N64Font::beginDraw has it (no perspective, point filtering, flat shading;
// the colour unk46 modulates the texture unless flag 0x10 draws it as is; the alpha test with
// texFlags 0x20), the first tile's palette, then each tile's texture load and texrect scaled
// by the screen/texel ratio. Only while the surface is shown (flags & 8).
#ifdef NON_MATCHING
void N64TiledSurface_DrawRegion(void* src, N64RenderContext* ctx, N64DisplayList* dl, f32 a3, GolRect* dst, GolRect* area, GolRect* clip) {  // differs: draft
    TiledSurface* ts = (TiledSurface*)src;
    f32 cx0, cy0, cx1, cy1;
    f32 sx0, sy0, sx1, sy1;
    f32 dx0, dy0, dx1, dy1;
    f32 tx0, ty0, tx1, ty1;
    Gfx* gfx;
    Gfx* start;

    if (!(ts->flags & 8)) {
        return;
    }
    u16 width = ctx->getSurface()->unk26;
    u16 height = ctx->getSurface()->unk28;
    cx0 = 0.0f;
    cy0 = 0.0f;
    cx1 = width;
    cy1 = height;
    if (clip != NULL) {
        if (clip->unk0 > 0) {
            cx0 = clip->unk0;
        }
        if (clip->unk4 > 0) {
            cy0 = clip->unk4;
        }
        if (clip->unk8 < width) {
            cx1 = clip->unk8;
        }
        if (clip->unkC < height) {
            cy1 = clip->unkC;
        }
        if (cx1 <= cx0 || cy1 <= cy0) {
            return;
        }
    }
    if (dst->unk0 >= dst->unk8 || dst->unk4 >= dst->unkC) {
        return;
    }
    dx0 = dst->unk0;
    dy0 = dst->unk4;
    dx1 = dst->unk8;
    dy1 = dst->unkC;
    if (cx1 < dx0 || cy1 < dy0 || dx1 <= cx0 || dy1 <= cy0) {
        return;
    }
    if (area->unk0 >= area->unk8 || area->unk4 >= area->unkC) {
        return;
    }
    sx0 = area->unk0;
    sy0 = area->unk4;
    sx1 = area->unk8;
    sy1 = area->unkC;
    f32 scaleX = (dx1 - dx0) / (sx1 - sx0);
    f32 stepX = 1.0f / scaleX;
    f32 scaleY = (dy1 - dy0) / (sy1 - sy0);
    f32 stepY = 1.0f / scaleY;
    f32 x0 = dx0;
    f32 y0 = dy0;
    if (cx0 - dx0 > 0.0f) {
        x0 = cx0;
        sx0 += (cx0 - dx0) * stepX;
    }
    if (cy0 - dy0 > 0.0f) {
        y0 = cy0;
        sy0 += (cy0 - dy0) * stepY;
    }
    if (cx1 - dx1 < 0.0f) {
        sx1 += (cx1 - dx1) * stepX;
    }
    if (cy1 - dy1 < 0.0f) {
        sy1 += (cy1 - dy1) * stepY;
    }
    if (!dl->reserve(&gfx, ts->rowCount * ts->colCount * 19 + 40)) {
        return;
    }
    start = gfx;
    GolTexture* first = ts->getTile(0, 0);
    u32 state = ctx->unk130;
    gDPPipeSync(gfx++);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    if (!(state & 0x800)) {
        gDPSetTextureFilter(gfx++, G_TF_POINT);
        state |= 0x800;
        state &= ~0x400;
    }
    if ((ts->flags & 2) && !(state & 2)) {
        gSPClearGeometryMode(gfx++, G_SHADING_SMOOTH);
        state |= 2;
        state &= ~4;
    } else if ((ts->flags & 4) && !(state & 4)) {
        gSPSetGeometryMode(gfx++, G_SHADING_SMOOTH);
        state |= 4;
        state &= ~2;
    }
    if (ts->flags & 0x10) {
        if (ts->texFlags & 0x20) {
            gDPSetCombine(gfx++, 0xFFFFFF, 0xFFFCF279);
        } else {
            gDPSetCombine(gfx++, 0xFFFFFF, 0xFFFCF87C);
        }
        state |= 0x10;
        state &= ~0x20;
    } else {
        if (ts->texFlags & 0x20) {
            gDPSetCombineMode(gfx++, G_CC_MODULATERGBA_PRIM, G_CC_MODULATERGBA_PRIM);
        } else {
            gDPSetCombineMode(gfx++, G_CC_MODULATERGB_PRIM, G_CC_MODULATERGB_PRIM);
        }
        state &= ~0x30;
        gDPSetPrimColor(gfx++, 0, 0, ts->color.r, ts->color.g, ts->color.b, ts->color.a);
    }
    if (first->flags & 0x20) {
        gDPSetAlphaCompare(gfx++, G_AC_THRESHOLD);
        if (ctx->flags & 0x40) {
            gDPSetRenderMode(gfx++, G_RM_AA_TEX_EDGE, G_RM_NOOP2);
        } else {
            gDPSetRenderMode(gfx++, G_RM_TEX_EDGE, G_RM_NOOP2);
        }
        gDPSetBlendColor(gfx++, 0, 0, 0, 0);
        state |= 0x2240;
        state &= ~0x1180;
        ctx->unk140 = 0;
    } else {
        if (state & 0x40) {
            gDPSetAlphaCompare(gfx++, G_AC_NONE);
        }
        if (ctx->flags & 0x40) {
            if (ctx->flags & 0x20) {
                gDPSetRenderMode(gfx++, G_RM_AA_ZB_OPA_SURF, G_RM_NOOP2);
            } else {
                gDPSetRenderMode(gfx++, G_RM_AA_OPA_SURF, G_RM_NOOP2);
            }
        } else if (ctx->flags & 0x20) {
            gDPSetRenderMode(gfx++, G_RM_ZB_OPA_SURF, G_RM_NOOP2);
        } else {
            gDPSetRenderMode(gfx++, G_RM_OPA_SURF, G_RM_NOOP2);
        }
        state |= 0x2280;
        state &= ~0x1140;
    }
    if (!(state & 8)) {
        gSPTexture(gfx++, 1, 1, 0, G_TX_RENDERTILE, G_ON);
        state |= 8;
    }
    ctx->unk130 = state;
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
    s32 dsdx = (s32)(stepX * 1024.0f) << 16;
    s32 dtdy = (s32)(stepY * 1024.0f) & 0xFFFF;
    f32 tileX = 0.0f;
    for (u32 row = 0; row < ts->rowCount; row++) {
        f32 tileY = 0.0f;
        s32 w = ts->tileWidths[row];
        f32 tileX1 = tileX + w;
        for (u32 col = 0; col < ts->colCount; col++) {
            s32 h = ts->tileHeights[col];
            f32 tileY1 = tileY + h;
            if (tileX < sx1 && sx0 < tileX1 && tileY < sy1 && sy0 < tileY1) {
                tx0 = tileX;
                ty0 = tileY;
                tx1 = tileX1;
                ty1 = tileY1;
                if (tileX < sx0) {
                    tx0 = sx0;
                }
                if (sx1 < tileX1) {
                    tx1 = sx1;
                }
                if (tileY < sy0) {
                    ty0 = sy0;
                }
                if (sy1 < tileY1) {
                    ty1 = sy1;
                }
                f32 s = (tx0 - tileX) * 32.0f;
                ctx->emitTextureLoad(&gfx, ts->getTile(row, col));
                gSPTextureRectangle(gfx++, (s32)((x0 + (tx0 - sx0) * scaleX) * 4.0f) & 0xFFF,
                                    (s32)((y0 + (ty0 - sy0) * scaleY) * 4.0f) & 0xFFF,
                                    (s32)((x0 + (tx1 - sx0) * scaleX) * 4.0f) & 0xFFF,
                                    (s32)((y0 + (ty1 - sy0) * scaleY) * 4.0f) & 0xFFF, G_TX_RENDERTILE,
                                    (s32)s, (s32)((ty0 - tileY) * 32.0f), dsdx >> 16, dtdy);
            }
            tileY = tileY1;
        }
        tileX = tileX1;
    }
    gDPPipeSync(gfx++);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    dl->commit(gfx - start);
    ctx->unk14C = NULL;
}
#else
INCLUDE_ASM("src/main/n64_tiled_surface", N64TiledSurface_DrawRegion);
#endif

// Sets the heap the tiles and size arrays are allocated from.
void N64TiledSurface_SetHeapId(s32 heapId) {
    gTiledSurfaceHeapId = heapId;
}

GolTexture* N64TiledSurface::getTile(u32 row, u32 col) {
    return &this->tiles[row * this->colCount + col];
}

// Draws the whole image (N64TiledSurface_DrawRegion with the image's own rectangle as the source).
void N64TiledSurface_Draw(void* src, N64RenderContext* ctx, N64DisplayList* dl, f32 a3, GolRect* a4, GolRect* a5) {
    GolRect whole;

    whole.unk0 = 0;
    whole.unk4 = 0;
    whole.unk8 = ((TiledSurface*)src)->totalWidth;
    whole.unkC = ((TiledSurface*)src)->totalHeight;
    N64TiledSurface_DrawRegion(src, ctx, dl, a3, a4, &whole, a5);
}

static inline void tileDims(TiledSurface* ts, u32 row, u32 col, s32* w, s32* h) {
    *w = ts->tileWidths[row];
    *h = ts->tileHeights[col];
}

// Sets up tile (row, col) in the device's format, at its size.
void N64TiledSurface::setupTile(u32 row, u32 col, GolSurfaceFormat* format) {
    s32 w;
    s32 h;

    tileDims(this, row, col, &w, &h);
    this->tiles[row * this->colCount + col].create(this->device, format, w, h);
}

// Allocates the tiles, one per row and column.
void N64TiledSurface::allocTiles() {
    Heap_PushId(gTiledSurfaceHeapId);
    this->tiles = new N64Texture[this->rowCount * this->colCount];
    Heap_PopId();
    if (this->tiles == NULL) {
        __assert(D_80002A60, NULL, 0, NULL);
    }
}

// Allocates the tile heights, one per column.
void N64TiledSurface::allocTileHeights() {
    Heap_PushId(gTiledSurfaceHeapId);
    this->tileHeights = new s32[this->colCount];
    Heap_PopId();
    if (this->tileHeights == NULL) {
        __assert(D_80002A60, NULL, 0, NULL);
    }
}

// Allocates the tile widths, one per row.
void N64TiledSurface::allocTileWidths() {
    Heap_PushId(gTiledSurfaceHeapId);
    this->tileWidths = new s32[this->rowCount];
    Heap_PopId();
    if (this->tileWidths == NULL) {
        __assert(D_80002A60, NULL, 0, NULL);
    }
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

N64TiledSurface::~N64TiledSurface() {
    this->reset();
}

N64TiledSurface::N64TiledSurface() {
    this->tileWidths = NULL;
    this->tileHeights = NULL;
    this->tiles = NULL;
}
