#include "common.h"
#include "types/render/gol_render_device.h"
#include "types/n64_font.h"
#include "types/n64_display_list.h"
#include "src/main/gol_font_base.h"
#include "src/main/n64_render_context.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

static inline N64RenderContext* n64Context(GolRenderDevice* ctx) {
    return (N64RenderContext*)ctx;
}

static inline N64DisplayList* ctxDisplayList(GolRenderDevice* ctx) {
    return &n64Context(ctx)->dl[n64Context(ctx)->frame];
}

void N64Font::createStrips(GolRenderDevice* device, GolSurfaceFormat* format) {
    Heap_PushId(gFontHeap);
    this->surfaces = new N64Texture[this->stripCount];
    Heap_PopId();
    if (this->surfaces == NULL)
        __assert("", NULL, 0, NULL);

    u32 i;
    for (i = 0; i < this->stripCount - 1; i++) {
        this->surfaces[i].create(device, format, this->stripWidth, this->stripHeight);
    }
    this->surfaces[this->stripCount - 1].create(device, format, this->lastStripWidth, this->lastStripHeight);
}

void N64Font::beginDraw(GolRenderDevice* device, u32 numChars) {
    this->device = device;
    if (!ctxDisplayList(device)->reserve(&this->dlStart, this->stripCount * 19 + numChars * 3 + 40)) {
        this->dlStart = NULL;
        this->dl = NULL;
        return;
    }

    this->dl = this->dlStart;
    gDPPipeSync(this->dl++);
    gDPSetTexturePersp(this->dl++, G_TP_NONE);

    u32 state = n64Context(this->device)->stateFlags;
    if (!(state & MATERIAL_POINT)) {
        gDPSetTextureFilter(this->dl++, G_TF_POINT);
        state |= MATERIAL_POINT;
        state &= ~MATERIAL_BILINEAR;
    }
    if (!(state & MATERIAL_FLAT)) {
        gSPClearGeometryMode(this->dl++, G_SHADING_SMOOTH);
        state |= MATERIAL_FLAT;
        state &= ~MATERIAL_SMOOTH;
    }
    if (this->flags & TEXTURE_COLOR_KEYED) {
        gDPSetCombineMode(this->dl++, G_CC_MODULATERGBA_PRIM, G_CC_MODULATERGBA_PRIM);
    } else {
        gDPSetCombineMode(this->dl++, G_CC_MODULATERGB_PRIM, G_CC_MODULATERGB_PRIM);
    }
    state &= ~(MATERIAL_DECAL | MATERIAL_MODULATE);
    gDPSetPrimColor(this->dl++, 0, 0, this->color.r, this->color.g, this->color.b, this->color.a);
    state |= MATERIAL_TEXTURED;

    if (this->flags & TEXTURE_COLOR_KEYED) {
        gDPSetAlphaCompare(this->dl++, G_AC_THRESHOLD);
        if (device->flags & RENDERDEV_ANTI_ALIAS) {
            gDPSetRenderMode(this->dl++, G_RM_AA_TEX_EDGE, G_RM_NOOP2);
        } else {
            gDPSetRenderMode(this->dl++, G_RM_TEX_EDGE, G_RM_NOOP2);
        }
        gDPSetBlendColor(this->dl++, 0, 0, 0, 0);
        state |= MATERIAL_ALPHA_TEST | MATERIAL_NO_BLEND | MATERIAL_NO_FOG;
        state &= ~(MATERIAL_NO_ALPHA_TEST | MATERIAL_BLEND | MATERIAL_FOG);
        n64Context(this->device)->alphaRef = 0;
    } else {
        if (state & MATERIAL_ALPHA_TEST) {
            gDPSetAlphaCompare(this->dl++, G_AC_NONE);
        }
        if (device->flags & RENDERDEV_ANTI_ALIAS) {
            if (device->flags & RENDERDEV_ZBUFFER_ON) {
                gDPSetRenderMode(this->dl++, G_RM_AA_ZB_OPA_SURF, G_RM_NOOP2);
            } else {
                gDPSetRenderMode(this->dl++, G_RM_AA_OPA_SURF, G_RM_NOOP2);
            }
        } else if (device->flags & RENDERDEV_ZBUFFER_ON) {
            gDPSetRenderMode(this->dl++, G_RM_ZB_OPA_SURF, G_RM_NOOP2);
        } else {
            gDPSetRenderMode(this->dl++, G_RM_OPA_SURF, G_RM_NOOP2);
        }
        state |= MATERIAL_NO_ALPHA_TEST | MATERIAL_NO_BLEND | MATERIAL_NO_FOG;
        state &= ~(MATERIAL_ALPHA_TEST | MATERIAL_BLEND | MATERIAL_FOG);
    }
    n64Context(this->device)->stateFlags = state;
}

void N64Font::selectStrip(s32 idx) {
    if (this->dlStart != NULL) {
        N64Texture* surface = &this->surfaces[idx];
        gDPPipeSync(this->dl++);
        if (surface->hdr.paletteMask != 0) {
            gDPSetTextureLUT(this->dl++, G_TT_RGBA16);
            N64Palette* palette = (N64Palette*)surface->getPalette();
            if (surface->hdr.bitDepth == 4) {
                gDPLoadTLUT_pal16(this->dl++, 0, palette->data);
            } else {
                gDPLoadTLUT_pal256(this->dl++, palette->data);
            }
        } else {
            gDPSetTextureLUT(this->dl++, G_TT_NONE);
        }
        ((N64RenderContext*)this->device)->emitTextureLoad(&this->dl, surface);
    }
}

N64Font::N64Font() {
    this->surfaces = NULL;
    this->device = NULL;
    this->dlStart = NULL;
    this->dl = NULL;
}

N64Font::~N64Font() {
    this->free();
}

void N64Font::free() {
    if (this->surfaces != NULL) {
        delete[] this->surfaces;
        this->surfaces = NULL;
    }
    this->device = NULL;
    this->dlStart = NULL;
    this->dl = NULL;
    this->GolFontBase::free();
}

GolSurface* N64Font::getStrip(s32 idx) {
    return &this->surfaces[idx];
}

void N64Font::drawGlyph(GolRect* src, GolRect* dst) {
    if (this->dlStart != NULL) {
        s32 dv;
        s32 du;
        s32 x1 = dst->right;
        s32 x0 = dst->left;
        s32 s1 = src->right;
        s32 s = src->left;
        s32 t = src->top;
        f32 w = x1 - x0;
        du = (s1 - s) << 10;
        dv = (src->bottom - t) << 10;
        s32 y1 = dst->bottom;
        s32 y0 = dst->top;
        f32 h = y1 - y0;
        if (w <= 0.0f || h <= 0.0f) {
            return;
        }
        s32 dsdx = (s32)(du / w);
        s32 dtdy = (s32)(dv / h);
        s32 left = x0 << 2;
        s32 top = y0 << 2;
        s32 right = x1 << 2;
        s32 bottom = y1 << 2;
        gSPTextureRectangle(this->dl++, left, top, right, bottom, G_TX_RENDERTILE, s << 5, t << 5, dsdx, dtdy);
    }
}

void N64Font::endDraw() {
    if (this->dlStart != NULL) {
        gDPPipeSync(this->dl++);
        gDPSetTexturePersp(this->dl++, G_TP_PERSP);
        ctxDisplayList(this->device)->commit(this->dl - this->dlStart);
        n64Context(this->device)->currentTexture = 0;
    }
}
