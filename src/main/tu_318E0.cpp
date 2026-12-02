#include "common.h"
#include "PR/os.h"
#include "PR/sched.h"
#include "ultra_gu.h"
#include "types/render/gol_render_device.h"
#include "types/render/draw_state.h"
#include "types/gol_model_entity.h"
#include "types/scene/gol_billboard.h"
#include "types/camera/n64_camera.h"
#include "types/unk_80002C58.h"
#include "types/gol_stream.h"
#include "src/main/tu_318E0.h"
#include "src/main/tu_18120.h"
#include "src/main/tu_2A930.h"
#include "src/main/tu_2DC10.h"
#include "src/main/tu_38440.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_7FE0.h"
#include "src/main/tu_E2C0.h"
#include "src/seg2/tu_E5AB0.h"

INCLUDE_ASM("src/main/tu_318E0", func_80030CE0);

INCLUDE_ASM("src/main/tu_318E0", func_80030E88);

INCLUDE_ASM("src/main/tu_318E0", func_80031170);

INCLUDE_ASM("src/main/tu_318E0", func_800316E4);

INCLUDE_ASM("src/main/tu_318E0", func_80031A0C);

INCLUDE_ASM("src/main/tu_318E0", func_80031B58);

INCLUDE_ASM("src/main/tu_318E0", func_80031D18);

INCLUDE_ASM("src/main/tu_318E0", func_80031FFC);

INCLUDE_ASM("src/main/tu_318E0", func_8003284C);

INCLUDE_RODATA("src/main/tu_318E0", D_80002DA8);

INCLUDE_ASM("src/main/tu_318E0", func_80032CD0);

INCLUDE_ASM("src/main/tu_318E0", func_80032FC0);

INCLUDE_ASM("src/main/tu_318E0", func_80033098);

INCLUDE_ASM("src/main/tu_318E0", func_80033528);

INCLUDE_ASM("src/main/tu_318E0", func_80033FD8);

INCLUDE_ASM("src/main/tu_318E0", func_800341F0);

INCLUDE_ASM("src/main/tu_318E0", func_8003471C);

INCLUDE_ASM("src/main/tu_318E0", func_80034884);

INCLUDE_ASM("src/main/tu_318E0", func_800349E4);

INCLUDE_RODATA("src/main/tu_318E0", _vt.16N64RenderContext);

INCLUDE_ASM("src/main/tu_318E0", func_80034B58);

INCLUDE_ASM("src/main/tu_318E0", func_80034F64);

#if defined(VERSION_PAL) && !defined(NON_MATCHING)
INCLUDE_ASM("src/main/tu_318E0", func_80036108);
#else
// Waits for the scheduler's pre-NMI message, then stops task submission and file reads.
void func_80036108(void*) {  // differs (pal): the ROM puts its 1.0f literal after the vtable
    OSScMsg* msg;
    while (TRUE) {
        osRecvMesg(&D_800ADB10, (OSMesg*)&msg, OS_MESG_BLOCK);
        if (msg->type == OS_SC_PRE_NMI_MSG) {
#if defined(VERSION_PAL)
            osViBlack(TRUE);
#endif
            D_80072C28 = 0;
            RomFile::func_80048A30();
#if defined(VERSION_PAL)
            osViSetYScale(1.0f);
            while (osAfterPreNMI() != 0) {
            }
#endif
        }
    }
}
#endif

void N64RenderContext::func_80036158() {
    Gfx* gfx;
    if (this->dl[this->frame].reserve(&gfx, 20)) {
        Gfx* start = gfx;
        this->unk10F8 = 0;
        this->unk10FC = 0;
        gSPClearGeometryMode(gfx++, G_LIGHTING);
        this->dl[this->frame].func_8002BC14(gfx - start);
    }
}

void N64RenderContext::func_800361E8() {
    Gfx* gfx;
    if (this->dl[this->frame].reserve(&gfx, 20)) {
        Gfx* start = gfx;
        this->unk10F8 = 1;
        this->unk10FC = 0;
        gSPSetGeometryMode(gfx++, G_LIGHTING);
        this->dl[this->frame].func_8002BC14(gfx - start);
    }
}

void N64RenderContext::vfunc12(ColorRGBA* color) {
    GolRenderDevice::vfunc12(color);
    this->unk2D40 = *color;
}

void N64RenderContext::vfunc47() {
    this->unk150 = 0;
}

void N64RenderContext::vfunc46(s32 a, s32 b) {
    this->unk138 = a;
    this->unk150 = 1;
}

void N64RenderContext::func_800362D8(s32 a, s32 b) {
    this->unkCC8.unk14 = a;
    this->unkCC8.unk18 = b;
    if (this->unk10F0 != 0) {
        this->unkCA8->vfunc4(&this->unkCC8);
    }
}

void N64RenderContext::func_8003631C(s32 bone) {
    this->unk10EC = (Mat4f*)&((GolTransform*)this->unk10E4->vfunc7(bone))->unk50;
}

void N64RenderContext::func_80036360(s32 v) {
    this->unkCAC.unk8 = v;
    this->unkCC8.unk8 = v;
}

void N64RenderContext::vfunc39(GolModelEntity* entity, Unk_80033FD8* cb, s32 idx) {
    this->unk10F0 = 1;
    this->vfunc37(entity, cb, idx);
}

void N64RenderContext::vfunc61() {
    OSMesg msg;
    if (this->unk154 & 1) {
        this->unk154 |= 8;
        return;
    }
    while (this->tasksPending != 0) {
        do {
            osRecvMesg(&this->doneQueue, &msg, OS_MESG_BLOCK);
        } while (msg != &this->doneMsg);
        this->tasksPending--;
    }
}

void N64RenderContext::vfunc33() {
}

void N64RenderContext::vfunc32(void* src, f32 a2, s32 x, s32 y, s32 w, s32 h) {
    Rect16970 rect;
    this->func_80034884();
    rect.unk0 = x;
    rect.unk4 = y;
    rect.unk8 = x + w;
    rect.unkC = y + h;
    func_8002DBF8(src, this, &this->dl[this->frame], a2, &rect, NULL);
    this->func_8003471C();
}

void N64RenderContext::vfunc31(void* src, f32 a2, s32 x, s32 y, s32 w, s32 h, s32 x2, s32 y2, s32 w2, s32 h2) {
    Rect16970 r1;
    Rect16970 r2;
    this->func_80034884();
    r1.unk0 = x;
    r1.unk4 = y;
    r1.unk8 = x + w;
    r1.unkC = y + h;
    r2.unk0 = x2;
    r2.unk4 = y2;
    r2.unk8 = x2 + w2;
    r2.unkC = y2 + h2;
    func_8002D010(src, this, &this->dl[this->frame], a2, &r1, &r2, NULL);
    this->func_8003471C();
}

void N64RenderContext::vfunc30(void* src, f32 a2, Rect16970* a3, Rect16970* a4) {
    this->func_80034884();
    func_8002DBF8(src, this, &this->dl[this->frame], a2, a3, a4);
    this->func_8003471C();
}

void N64RenderContext::vfunc29(void* src, f32 a2, Rect16970* a3, Rect16970* a4, Rect16970* a5) {
    this->func_80034884();
    func_8002D010(src, this, &this->dl[this->frame], a2, a3, a4, a5);
    this->func_8003471C();
}

void N64RenderContext::vfunc28(void* a1, GolFontBase* font, UNK a3, UNK a4, f32 a5, f32 a6, UNK a7, UNK a8) {
    this->func_80034884();
    func_800187B0(font, a1, this, a3, a4, a5, a6, a7, a8);
    this->func_8003471C();
}

void N64RenderContext::vfunc27(void* a1, GolFontBase* font, UNK a3, UNK a4, f32 a5, f32 a6, UNK a7, UNK a8) {
    this->func_80034884();
    func_800190B8(font, a1, this, a3, a4, a5, a6, a7, a8);
    this->func_8003471C();
}

void N64RenderContext::vfunc26(void* a1, GolFontBase* font, UNK a3, UNK a4, f32 a5, f32 a6, UNK a7, UNK a8) {
    this->func_80034884();
    func_80019250(font, a1, this, a3, a4, a5, a6, a7, a8);
    this->func_8003471C();
}

s32 N64RenderContext::vfunc67(s32) {
    return 1;
}

s32 N64RenderContext::vfunc66(s32) {
    return 0;
}

s32 N64RenderContext::vfunc65(s32 fmt) {
    if ((u32)fmt < 8) {
        return 0x40;
    }
    return 0x20;
}

s32 N64RenderContext::vfunc64(s32) {
    return 4;
}

s32 N64RenderContext::vfunc63(s32 fmt) {
    if ((u32)fmt < 8) {
        return 0x40;
    }
    return 0x20;
}

s32 N64RenderContext::vfunc62(s32) {
    return 4;
}

void N64RenderContext::vfunc58() {
    Gfx* gfx;
    if ((this->zbuffer.unk22 & 1) && this->dl[this->frame].reserve(&gfx, 45)) {
        Gfx* start = gfx;
        gSPClearGeometryMode(gfx++, G_ZBUFFER);
        this->flags &= ~0x20;
        this->unk130 |= 0x100;
        this->func_80034F64(&this->material, &gfx);
        this->dl[this->frame].func_8002BC14(gfx - start);
    }
}

GolSurface* N64RenderContext::vfunc6() {
    return this->surface;
}

void N64RenderContext::vfunc52() {
}

INCLUDE_ASM("src/main/tu_318E0", func_80036A68);

void N64RenderContext::vfunc2() {
    this->vfunc61();
    if (this->flags & 2) {
        this->zbuffer.func_8003B2B0();
    }
}

void N64RenderContext::func_80036AEC(s32 on) {
    Gfx* gfx;
    if ((this->zbuffer.unk22 & 1) && this->dl[this->frame].reserve(&gfx, 45)) {
        Gfx* start = gfx;
        if (on) {
            gSPSetGeometryMode(gfx++, G_ZBUFFER);
            this->flags |= 0x20;
        } else {
            gSPClearGeometryMode(gfx++, G_ZBUFFER);
            this->flags &= ~0x20;
        }
        this->unk130 |= 0x100;
        this->func_80034F64(&this->material, &gfx);
        this->dl[this->frame].func_8002BC14(gfx - start);
    }
}

void func_80036BF4(s32 v) {
    D_80072C20 = v;
}

void N64RenderContext::vfunc8(ColorRGBA* color) {
    this->unk200 = *color;
}

// Starts a frame (unless one is open): resets the display list and waits until at most one
// task is in flight, then sets up the frame (func_80031FFC).
static inline void N64RenderContext_beginFrame(N64RenderContext* ctx, s32 flags, GolSurface* target,
                                               GolCameraBase* camera, ColorRGBA* clearColor) {
    if (!(ctx->unk154 & 1)) {
        (ctx->frame + ctx->dl)->count = 0;
        ctx->unk154 = 1;
        if (flags & 2) {
            ctx->unk154 = 7;
        }
        if (ctx->tasksPending >= 2) {
            OSMesg msg;
            do {
                osRecvMesg(&ctx->doneQueue, &msg, OS_MESG_BLOCK);
            } while (msg != &ctx->doneMsg);
            ctx->tasksPending--;
        }
    }
    ctx->func_80031FFC(flags, target, camera, clearColor);
}

void N64RenderContext::vfunc23(s32 flags) {
    func_8002A9C8(this->unk8, this->frame);
    this->unk48 = this->unk8->frustum;
    if (this->unk154 & 1) {
        this->func_80031FFC(flags, this->surface, this->unk8, &this->unk200);
    } else {
        GolSurface* target = this->surface;
        GolCameraBase* camera = this->unk8;
        ColorRGBA* color;
        (this->frame + this->dl)->count = 0;
        this->unk154 = 1;
        color = &this->unk200;
        if (flags & 2) {
            this->unk154 = 7;
        }
        if (this->tasksPending >= 2) {
            OSMesg msg;
            do {
                osRecvMesg(&this->doneQueue, &msg, OS_MESG_BLOCK);
            } while (msg != &this->doneMsg);
            this->tasksPending--;
        }
        this->func_80031FFC(flags, target, camera, color);
    }
}

void N64RenderContext::func_80036D84(s32 flags, GolSurface* target, GolCameraBase* camera, ColorRGBA* clearColor) {
    N64RenderContext_beginFrame(this, flags, target, camera, clearColor);
}

void N64RenderContext::func_80036E64() {
    if (this->tasksPending >= 2) {
        OSMesg msg;
        do {
            osRecvMesg(&this->doneQueue, &msg, OS_MESG_BLOCK);
        } while (msg != &this->doneMsg);
        this->tasksPending--;
    }
}

void N64RenderContext::vfunc53() {
    this->unk154 |= 4;
}

void N64RenderContext::vfunc54() {
    this->unk154 &= ~4;
}

void N64RenderContext::vfunc56() {
    Gfx* gfx;
    if (this->dl[this->frame].reserve(&gfx, 10)) {
        Gfx* start = gfx;
        gDPSetColorDither(gfx++, G_CD_DISABLE);
        this->dl[this->frame].func_8002BC14(gfx - start);
    }
}

void N64RenderContext::vfunc55() {
    Gfx* gfx;
    if (this->dl[this->frame].reserve(&gfx, 10)) {
        Gfx* start = gfx;
        gDPSetColorDither(gfx++, G_CD_BAYER);
        this->dl[this->frame].func_8002BC14(gfx - start);
    }
}

void N64RenderContext::func_80037000(GolCameraBase* camera) {
    Gfx* gfx;
    if (!this->dl[this->frame].reserve(&gfx, 10)) {
        camera->vfunc11();
        this->unk48 = camera->frustum;
    } else {
        Gfx* start = gfx;
        this->func_80031D18(&gfx, (N64Camera*)camera);
        this->dl[this->frame].func_8002BC14(gfx - start);
    }
}

void N64RenderContext::vfunc24() {
    GolCameraBase* camera = this->unk8;
    Gfx* gfx;
    if (!this->dl[this->frame].reserve(&gfx, 10)) {
        camera->vfunc11();
        this->unk48 = camera->frustum;
    } else {
        Gfx* start = gfx;
        this->func_80031D18(&gfx, (N64Camera*)camera);
        this->dl[this->frame].func_8002BC14(gfx - start);
    }
}

void N64RenderContext::func_80037208(Mtx* m) {
    Gfx* gfx;
    if (this->dl[this->frame].reserve(&gfx, 10)) {
        Gfx* start = gfx;
        gSPMatrix(gfx++, OS_K0_TO_PHYSICAL(m), G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
        this->dl[this->frame].func_8002BC14(gfx - start);
    }
}

void N64RenderContext::func_800372A4() {
    this->dl[1].clear();
    this->dl[0].clear();
}

void N64RenderContext::func_800372D4() {
    this->dl[0].open((s32)this, D_80072C2C);
    this->dl[1].open((s32)this, D_80072C2C);
}

void N64RenderContext::vfunc7() {
    if (this->unk8 != NULL) {
        func_8002AB80(this->unk8, NULL);
        this->unk8 = NULL;
    }
    this->func_800372A4();
    this->material.func_8002EB00();
    this->func_80024F30();
    this->func_80030CE0();
}

void N64RenderContext::func_80037378(GolModelEntity* entity, s32 idx) {
    Mat4f* m = &this->mtxF;
    entity->func_800243D0(m, idx);
    m->m[3][0] = entity->translation.x;
    m->m[3][1] = entity->translation.y;
    m->m[3][2] = entity->translation.z;
}

void N64RenderContext::vfunc44(GolModelEntity* entity, GolWorldEntity_FrustumResult* result) {
    if (result->result != 0) {
        if (result->result == 2) {
            this->dl[this->frame].disableClipping();
        } else {
            this->dl[this->frame].enableClipping();
        }
        this->func_80031170(entity, &this->dl[this->frame], result->pad);
    }
}

void N64RenderContext::vfunc35(GolModelEntity* entity) {
    GolWorldEntity_FrustumResult result;
    entity->vfunc6((Vec3f*)&this->unk48, &result);
    if (result.result != 0) {
        if (result.result == 2) {
            this->dl[this->frame].disableClipping();
        } else {
            this->dl[this->frame].enableClipping();
        }
        this->func_80031170(entity, &this->dl[this->frame], result.pad);
    }
}

void N64RenderContext::vfunc9(GolCameraBase* camera) {
    if (this->unk8 != NULL) {
        func_8002AB80(this->unk8, NULL);
    }
    this->unk8 = camera;
    func_8002AB80(camera, this);
}

GolCommonDrawState* N64RenderContext::vfunc5() {
    return this->drawState;
}

void func_80037598(s32 v) {
    D_80072C2C = v;
}

INCLUDE_ASM("src/main/tu_318E0", _._16N64RenderContext);

INCLUDE_RODATA("src/main/tu_318E0", D_80003018);

INCLUDE_RODATA("src/main/tu_318E0", D_80003028);

INCLUDE_ASM("src/main/tu_318E0", __16N64RenderContext);

void N64RenderContext::func_800376D4(s32 v) {
    this->unk13C = v;
}

void N64RenderContext::func_800376DC(s32 v) {
    this->unk140 = v;
}

void N64RenderContext::func_800376E4(s32 v) {
    this->unk148 = v;
}

void N64RenderContext::func_800376EC(s32 v) {
    this->unk144 = v;
}

s32 N64RenderContext::func_800376F4() {
    return this->unk13C;
}

s32 N64RenderContext::func_80037700() {
    return this->unk140;
}

s32 N64RenderContext::func_8003770C() {
    return this->unk148;
}

s32 N64RenderContext::func_80037718() {
    return this->unk144;
}

void N64RenderContext::func_80037724(u32 v) {
    this->unk130 = v;
}

u32 N64RenderContext::func_8003772C() {
    return this->unk130;
}

void N64RenderContext::func_80037738(s32 v) {
    this->unk14C = v;
}

s32 N64RenderContext::func_80037740() {
    return this->unk14C;
}

void N64RenderContext::func_8003774C(s32 v) {
    this->unkCC8.unk10 = v;
}

Unk_8002BD80* N64RenderContext::func_80037754() {
    return &this->dl[this->frame];
}

s32 N64RenderContext::func_80037770() {
    return this->frame;
}

void N64RenderContext::func_8003777C(FrustumData* frustum) {
    this->unk48 = *frustum;
}

Mtx* N64RenderContext::func_800377CC() {
    if (++this->unkCA0 >= 32) {
        this->unkCA0 = 0;
    }
    return &this->unk3A0[this->unkCA0];
}

Vp* N64RenderContext::func_800377F8() {
    if (++this->unkCA4 >= 16) {
        this->unkCA4 = 0;
    }
    return &this->unkBA0[this->unkCA4];
}

INCLUDE_ASM("src/main/tu_318E0", func_80037824);
