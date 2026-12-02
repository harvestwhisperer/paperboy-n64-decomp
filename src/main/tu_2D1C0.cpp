#include "common.h"
#include "types/render/gol_render_device.h"
#include "types/unk_80002A08.h"
#include "types/unk_8002BD80.h"
#include "src/main/tu_18120.h"
#include "src/main/tu_318E0.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_7FE0.h"

// N64RenderContext fields used here (past GolRenderDevice; the class's layout is tu_318E0's):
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

static inline Unk_8002BD80* ctxDisplayList(GolRenderDevice* ctx) {
    return (Unk_8002BD80*)((u8*)ctx + 0x204) + *(s32*)((u8*)ctx + 0x308);
}

void Unk_80002A08::vfunc2(GolRenderDevice* device, GolSurfaceFormat* format) {
    func_8004B3BC(D_8006F620);
    this->surfaces = new Unk_800037A8[this->unk00];
    func_8004B390();
    if (this->surfaces == NULL)
        __assert("", NULL, 0, NULL);

    u32 i;
    for (i = 0; i < this->unk00 - 1; i++) {
        this->surfaces[i].vfunc14(device, format, this->unk04, this->unk08);
    }
    this->surfaces[this->unk00 - 1].vfunc14(device, format, this->unk0C, this->unk10);
}

void Unk_80002A08::vfunc4(GolRenderDevice* device, u32 numChars) {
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
    if (this->unk28 & 0x20) {
        gDPSetCombineMode(this->dl++, G_CC_MODULATERGBA_PRIM, G_CC_MODULATERGBA_PRIM);
    } else {
        gDPSetCombineMode(this->dl++, G_CC_MODULATERGB_PRIM, G_CC_MODULATERGB_PRIM);
    }
    state &= ~0x30;
    gDPSetPrimColor(this->dl++, 0, 0, this->unk38.r, this->unk38.g, this->unk38.b, this->unk38.a);
    state |= 8;

    if (this->unk28 & 0x20) {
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

void Unk_80002A08::vfunc5(s32 idx) {
    if (this->dlStart != NULL) {
        Unk_800037A8* surface = &this->surfaces[idx];
        gDPPipeSync(this->dl++);
        if (surface->hdr.paletteMask != 0) {
            gDPSetTextureLUT(this->dl++, G_TT_RGBA16);
            Unk_80002CF8* palette = (Unk_80002CF8*)surface->vfunc8();
            if (surface->hdr.bitDepth == 4) {
                gDPLoadTLUT_pal16(this->dl++, 0, palette->data);
            } else {
                gDPLoadTLUT_pal256(this->dl++, palette->data);
            }
        } else {
            gDPSetTextureLUT(this->dl++, G_TT_NONE);
        }
        ((N64RenderContext*)this->device)->func_80033528(&this->dl, surface);
    }
}

void Unk_80002A08::vfunc7() {
    if (this->dlStart != NULL) {
        gDPPipeSync(this->dl++);
        gDPSetTexturePersp(this->dl++, G_TP_PERSP);
        ctxDisplayList(this->device)->func_8002BC14(this->dl - this->dlStart);
        *ctxField14C(this->device) = 0;
    }
}

#ifdef NON_MATCHING
// differs: du/dv in t3/t4 swapped, three instructions scheduled differently
void Unk_80002A08::vfunc6(Rect16970* src, Rect16970* dst) {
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
INCLUDE_ASM("src/main/tu_2D1C0", func_8002CD78);
#endif

GolSurface* Unk_80002A08::vfunc3(s32 idx) {
    return &this->surfaces[idx];
}

void Unk_80002A08::vfunc9() {
    if (this->surfaces != NULL) {
        delete[] this->surfaces;
        this->surfaces = NULL;
    }
    this->device = NULL;
    this->dlStart = NULL;
    this->dl = NULL;
    this->GolFontBase::vfunc9();
}

Unk_80002A08::~Unk_80002A08() {
    this->vfunc9();
}

Unk_80002A08::Unk_80002A08() {
    this->surfaces = NULL;
    this->device = NULL;
    this->dlStart = NULL;
    this->dl = NULL;
}
