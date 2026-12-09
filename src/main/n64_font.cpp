#include "common.h"
#include "types/render/gol_render_device.h"
#include "types/n64_font.h"
#include "types/n64_display_list.h"
#include "src/main/gol_font_base.h"
#include "src/main/n64_render_context.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

// N64RenderContext fields used here (past GolRenderDevice; the class's layout is n64_render_context's):
// the cached RDP state bits, two state words and the display lists.
static inline u32* ctxRenderState(GolRenderDevice* ctx) {
    return (u32*)((u8*)ctx + 0x130);
}

static inline s32* ctxField140(GolRenderDevice* ctx) {
    return (s32*)((u8*)ctx + 0x140);
}

static inline s32* ctxField14C(GolRenderDevice* ctx) {
    return (s32*)((u8*)ctx + 0x14C);
}

static inline N64DisplayList* ctxDisplayList(GolRenderDevice* ctx) {
    return (N64DisplayList*)((u8*)ctx + 0x204) + *(s32*)((u8*)ctx + 0x308);
}

void N64Font::createStrips(GolRenderDevice* device, GolSurfaceFormat* format) {
    Heap_PushId(gFontHeap);
    this->surfaces = new N64Texture[this->unk00];
    Heap_PopId();
    if (this->surfaces == NULL)
        __assert("", NULL, 0, NULL);

    u32 i;
    for (i = 0; i < this->unk00 - 1; i++) {
        this->surfaces[i].create(device, format, this->unk04, this->unk08);
    }
    this->surfaces[this->unk00 - 1].create(device, format, this->unk0C, this->unk10);
}

void N64Font::beginDraw(GolRenderDevice* device, u32 numChars) {
    this->device = device;
    if (!ctxDisplayList(device)->reserve(&this->dlStart, this->unk00 * 19 + numChars * 3 + 40)) {
        this->dlStart = NULL;
        this->dl = NULL;
        return;
    }

    this->dl = this->dlStart;
    gDPPipeSync(this->dl++);
    gDPSetTexturePersp(this->dl++, G_TP_NONE);

    u32 state = *ctxRenderState(this->device);
    if (!(state & 0x800)) {
        gDPSetTextureFilter(this->dl++, G_TF_POINT);
        state |= 0x800;
        state &= ~0x400;
    }
    if (!(state & 2)) {
        gSPClearGeometryMode(this->dl++, G_SHADING_SMOOTH);
        state |= 2;
        state &= ~4;
    }
    if (this->flags & 0x20) {
        gDPSetCombineMode(this->dl++, G_CC_MODULATERGBA_PRIM, G_CC_MODULATERGBA_PRIM);
    } else {
        gDPSetCombineMode(this->dl++, G_CC_MODULATERGB_PRIM, G_CC_MODULATERGB_PRIM);
    }
    state &= ~0x30;
    gDPSetPrimColor(this->dl++, 0, 0, this->color.r, this->color.g, this->color.b, this->color.a);
    state |= 8;

    if (this->flags & 0x20) {
        gDPSetAlphaCompare(this->dl++, G_AC_THRESHOLD);
        if (device->flags & 0x40) {
            gDPSetRenderMode(this->dl++, G_RM_AA_TEX_EDGE, G_RM_NOOP2);
        } else {
            gDPSetRenderMode(this->dl++, G_RM_TEX_EDGE, G_RM_NOOP2);
        }
        gDPSetBlendColor(this->dl++, 0, 0, 0, 0);
        state |= 0x2240;
        state &= ~0x1180;
        *ctxField140(this->device) = 0;
    } else {
        if (state & 0x40) {
            gDPSetAlphaCompare(this->dl++, G_AC_NONE);
        }
        if (device->flags & 0x40) {
            if (device->flags & 0x20) {
                gDPSetRenderMode(this->dl++, G_RM_AA_ZB_OPA_SURF, G_RM_NOOP2);
            } else {
                gDPSetRenderMode(this->dl++, G_RM_AA_OPA_SURF, G_RM_NOOP2);
            }
        } else if (device->flags & 0x20) {
            gDPSetRenderMode(this->dl++, G_RM_ZB_OPA_SURF, G_RM_NOOP2);
        } else {
            gDPSetRenderMode(this->dl++, G_RM_OPA_SURF, G_RM_NOOP2);
        }
        state |= 0x2280;
        state &= ~0x1140;
    }
    *ctxRenderState(this->device) = state;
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

void N64Font::endDraw() {
    if (this->dlStart != NULL) {
        gDPPipeSync(this->dl++);
        gDPSetTexturePersp(this->dl++, G_TP_PERSP);
        ctxDisplayList(this->device)->commit(this->dl - this->dlStart);
        *ctxField14C(this->device) = 0;
    }
}

#ifdef NON_MATCHING
// differs: du/dv in t3/t4 swapped, three instructions scheduled differently
void N64Font::drawGlyph(GolRect* src, GolRect* dst) {
    if (this->dlStart != NULL) {
        s32 dv;
        s32 du;
        s32 x1 = dst->unk8;
        s32 x0 = dst->unk0;
        s32 s1 = src->unk8;
        s32 s = src->unk0;
        s32 t = src->unk4;
        f32 w = x1 - x0;
        du = (s1 - s) << 10;
        dv = (src->unkC - t) << 10;
        s32 y1 = dst->unkC;
        s32 y0 = dst->unk4;
        f32 h = y1 - y0;
        if (w <= 0.0f || h <= 0.0f) {
            return;
        }
        gSPTextureRectangle(this->dl++, x0 << 2, y0 << 2, x1 << 2, y1 << 2, G_TX_RENDERTILE, s << 5, t << 5,
                            (s32)(du / w), (s32)(dv / h));
    }
}
#else
INCLUDE_ASM("src/main/n64_font", drawGlyph__7N64FontP7GolRectT1);
#endif

GolSurface* N64Font::getStrip(s32 idx) {
    return &this->surfaces[idx];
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

N64Font::~N64Font() {
    this->free();
}

N64Font::N64Font() {
    this->surfaces = NULL;
    this->device = NULL;
    this->dlStart = NULL;
    this->dl = NULL;
}
