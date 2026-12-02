#include "common.h"
#include "ultra_gu.h"
#include "PR/os.h"
#include "PR/ucode.h"
#include "types/render/gol_render_device.h"
#include "types/render/draw_state.h"
#include "types/gol_model_entity.h"
#include "types/scene/gol_billboard.h"
#include "types/camera/n64_camera.h"
#include "types/unk_80002C58.h"
#include "types/gol_stream.h"
#include "types/gol_texture_palette.h"
#include "src/main/tu_318E0.h"
#include "src/main/tu_18120.h"
#include "src/main/tu_2A930.h"
#include "src/main/tu_2DC10.h"
#include "src/main/tu_38440.h"
#include "src/main/tu_38BD0.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_7FE0.h"
#include "src/main/tu_E2C0.h"
#include "src/seg2/tu_E5AB0.h"

void N64RenderContext::func_80030CE0() {
    this->unk150 = 0;
    this->unk130 = 0;
    this->unk14C = 0;
    this->unk134 = -1;
    this->unk138 = -1;
    this->unk13C = 0;
    this->unk140 = 0;
    this->unk144 = 0;
    this->unk148 = 0;
    this->unk154 = 0;
    this->drawState = NULL;
    this->surface = NULL;
    memset(&this->unkCAC, 0, sizeof(Unk_80033FD8_Batch));
    memset(&this->unkCC8, 0, sizeof(Unk_80033FD8_Batch));
    this->unkCAC.ctx = this;
    this->unkCAC.verts = this->unkCE4;
    this->unkCC8.ctx = this;
    this->unkCC8.verts = this->unkCE4;
    this->unkCA8 = NULL;
    this->unk10E4 = NULL;
    this->unk10E8 = NULL;
    this->unk10EC = NULL;
    this->unk10F0 = 0;
    this->flags = 0;
    this->tasksPending = 0;
    this->cmdQueue = NULL;
    this->frame = 0;
    this->unk10F4 = 1.0f;
    memset(this->mtx, 0, sizeof(this->mtx));
    memset(this->unk348, 0, sizeof(this->unk348));
    this->mtxCount = 0;
    this->unkCA0 = 0;
    this->unkCA4 = 0;
    this->unk10F8 = 0;
    this->unk10FC = 0;
    this->unk1138 = 0;
    memset(this->unk1140, 0, sizeof(this->unk1140));
    memset(&this->unk1100, 0, sizeof(this->unk1100));
    this->mtxF.m[0][0] = 1.0f;
    this->mtxF.m[0][1] = 0.0f;
    this->mtxF.m[0][2] = 0.0f;
    this->mtxF.m[0][3] = 0.0f;
    this->mtxF.m[1][0] = 0.0f;
    this->mtxF.m[1][1] = 1.0f;
    this->mtxF.m[1][2] = 0.0f;
    this->mtxF.m[1][3] = 0.0f;
    this->mtxF.m[2][0] = 0.0f;
    this->mtxF.m[2][1] = 0.0f;
    this->mtxF.m[2][2] = 1.0f;
    this->mtxF.m[2][3] = 0.0f;
    this->mtxF.m[3][0] = 0.0f;
    this->mtxF.m[3][1] = 0.0f;
    this->mtxF.m[3][2] = 0.0f;
    this->mtxF.m[3][3] = 1.0f;
    guOrtho(&D_80072C30, -5.0f, 5.0f, -5.0f, 5.0f, 1.0f, 10.0f, 1.0f);
    D_80072C2C = 0x1E000;
}

// guMtxF2L with the column loop unrolled: float matrix to the RSP's fixed-point Mtx.
static inline void N64RenderContext_mtxF2L(N64RenderContext* ctx, Mtx* m) {
    u32* ai = (u32*)&m->m[0][0];
    u32* af = (u32*)&m->m[2][0];
    s32 i = 0;
    do {
        f32* row = ctx->mtxF.m[i];
        s32 e1 = (s32)(row[0] * 65536.0f);
        s32 e2 = (s32)(row[1] * 65536.0f);
        *ai = (e1 & 0xFFFF0000) | ((u32)e2 >> 16);
        *af = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
        e1 = (s32)(row[2] * 65536.0f);
        e2 = (s32)(row[3] * 65536.0f);
        ai++;
        af++;
        *ai = (e1 & 0xFFFF0000) | ((u32)e2 >> 16);
        ai++;
        *af = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
        af++;
        i++;
    } while (i < 4);
}

#ifdef NON_MATCHING
void N64RenderContext::vfunc43(GolModelEntity* entity, f32 f1, f32 f2) {  // differs: the skeleton call keeps `override` in $s5 where the ROM copies it to $s0
    GolWorldEntity_FrustumResult result;
    entity->vfunc6((Vec3f*)&this->unk48, &result);
    if (result.result == 0) {
        return;
    }
    if (result.result == 2) {
        this->dl[this->frame].disableClipping();
    } else {
        this->dl[this->frame].enableClipping();
    }
    if (this->mtxCount >= 640) {
        this->mtxCount = 0;
    }
    Mtx* m = &this->mtx[this->mtxCount++];
    this->func_80037378(entity, result.pad);
    N64RenderContext_mtxF2L(this, m);
    Unk_80002C58* model = (Unk_80002C58*)entity->anim[result.pad];
    GolModelBase* override = entity->overrideAnim[result.pad];
    this->unk10E4 = (Unk_80002AC8*)entity->vfunc23(result.pad);
    if (this->unk10E4 != NULL) {
        if (this->mtxCount + this->unk10E4->unk10 > 640) {
            this->mtxCount = 0;
        }
        u32 first = this->mtxCount;
        this->mtxCount = first + this->unk10E4->unk10;
        entity->vfunc24(result.pad);
        Mtx* bones = &this->mtx[first];
        func_80037840(this->unk10E4, &this->mtxF, bones);
        model->func_8002F868(this, &this->dl[this->frame], m, bones, this->unk10E4->unk10, override, f1, f2);
        return;
    }
    model->func_8002EE10(this, &this->dl[this->frame], m, override, f1, f2);
}
#else
INCLUDE_ASM("src/main/tu_318E0", func_80030E88);
#endif

// Whether a model's vertex array is camera-facing (types 2 and 3).
static inline s32 N64RenderContext_isBillboard(GolModelBase* model) {
    s32 result = FALSE;
    u16 type = model->unkC->unk2;
    if (type == 2) {
        result = TRUE;
    } else if (type == 3) {
        result = TRUE;
    }
    return result;
}

// libultra's guMtxF2L: float matrix to the RSP's fixed-point Mtx.
static inline void N64RenderContext_guMtxF2L(f32 mf[4][4], Mtx* m) {
    s32* ai = (s32*)&m->m[0][0];
    s32* af = (s32*)&m->m[2][0];
    s32 i = 0;
    do {
        s32 j = 0;
        do {
            s32 e1 = (s32)(mf[i][j * 2] * 65536.0f);
            s32 e2 = (s32)(mf[i][j * 2 + 1] * 65536.0f);
            *(ai++) = (e1 & 0xFFFF0000) | ((e2 >> 16) & 0xFFFF);
            *(af++) = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
            j++;
        } while (j < 2);
        i++;
    } while (i < 4);
}

#ifdef NON_MATCHING
void N64RenderContext::func_80031170(GolModelEntity* entity, Unk_8002BD80* dl, s32 idx) {  // differs: register allocation and scheduling throughout (0x554 vs 0x574 bytes)
    GolCameraBase* camera = NULL;
    s32 billboard;
    Vec3f pos;
    if (this->mtxCount >= 640) {
        this->mtxCount = 0;
    }
    billboard = FALSE;
    Mtx* m = &this->mtx[this->mtxCount++];
    Unk_80002C58* model = (Unk_80002C58*)entity->anim[idx];
    if (N64RenderContext_isBillboard(model) && (this->flags & 0x8000)) {
        billboard = TRUE;
    }
    if (billboard) {
        entity->func_800224FC(&this->mtxF);
        entity->vfunc2(&pos);
        camera = this->unk8;
        this->mtxF.m[3][0] = pos.x;
        this->mtxF.m[3][1] = pos.y;
        if (++this->unkCA0 >= 32) {
            this->unkCA0 = 0;
        }
        this->mtxF.m[3][2] = pos.z;
        Mtx* proj = &this->unk3A0[this->unkCA0];
        func_8002A3F8(camera, proj, entity->scale * entity->anim[idx]->unk40, &pos);
        this->func_80037208(proj);
    } else {
        entity->func_800243D0(&this->mtxF, idx);
        this->mtxF.m[3][0] = entity->translation.x;
        this->mtxF.m[3][1] = entity->translation.y;
        this->mtxF.m[3][2] = entity->translation.z;
    }
    N64RenderContext_mtxF2L(this, m);
    if (this->unk10F8 != billboard) {
        if (billboard) {
            this->func_800361E8();
        } else {
            this->func_80036158();
            camera = this->unk8;
            if (++this->unkCA0 >= 32) {
                this->unkCA0 = 0;
            }
            Mtx* proj = &this->unk3A0[this->unkCA0];
            N64RenderContext_guMtxF2L(((N64Camera*)camera)->projection.m, proj);
            this->func_80037208(proj);
        }
    }
    GolModelBase* override = entity->overrideAnim[idx];
    Unk_80002AC8* skeleton = (Unk_80002AC8*)entity->vfunc23(idx);
    if (skeleton != NULL) {
        entity->vfunc24(idx);
        if (this->mtxCount + skeleton->unk10 > 640) {
            this->mtxCount = 0;
        }
        u32 first = this->mtxCount;
        Mtx* bones = &this->mtx[first];
        this->mtxCount = first + skeleton->unk10;
        if (billboard) {
            f32 scale = entity->scale * entity->anim[idx]->unk40;
            func_800379A0(skeleton, &this->mtxF, bones, scale);
            if (this->mtxCount + skeleton->unk10 > 640) {
                this->mtxCount = 0;
            }
            u32 first2 = this->mtxCount;
            Mtx* bones2 = &this->mtx[first2];
            Mtx* out = bones2;
            this->mtxCount = first2 + skeleton->unk10;
            GolTransform* bone = skeleton->bones;
            GolTransform* end = bone + skeleton->unk10;
            while (bone < end) {
                pos.x = bone->unk80;
                pos.y = bone->unk84;
                pos.z = bone->unk88;
                func_8002A3F8(camera, out, scale, &pos);
                bone++;
                out++;
            }
            model->func_8002F530(this, dl, m, bones, bones2, skeleton->unk10, override);
            return;
        }
        func_80037840(skeleton, &this->mtxF, bones);
        model->func_8002F21C(this, dl, m, bones, skeleton->unk10, override);
        return;
    }
    model->func_8002EB50(this, dl, m, override);
}
#else
INCLUDE_ASM("src/main/tu_318E0", func_80031170);
#endif

#ifdef NON_MATCHING
void N64RenderContext::vfunc36(Unk_800316E4* entity) {  // differs: $a0/$v1 swapped in the billboard tests; the front/back flag is computed with srl/xori
    GolWorldEntity_FrustumResult result;
    Unk_8011DC28_Node* lists[2];
    entity->vfunc6((Vec3f*)&this->unk48, &result);
    if (result.result == 0) {
        return;
    }
    void* tree = entity->unk84[result.pad];
    func_8011DC28(tree, &this->unk48, (void**)&lists[0], (void**)&lists[1]);
    if (this->mtxCount >= 640) {
        this->mtxCount = 0;
    }
    Mtx* m = &this->mtx[this->mtxCount++];
    Mat4f* mf = &this->mtxF;
    entity->func_800243D0(mf, result.pad);
    mf->m[3][0] = entity->translation.x;
    mf->m[3][1] = entity->translation.y;
    mf->m[3][2] = entity->translation.z;
    N64RenderContext_mtxF2L(this, m);
    Unk_80002C58* model = (Unk_80002C58*)entity->anim[result.pad];
    if (this->unk10F8 != N64RenderContext_isBillboard(model)) {
        if (N64RenderContext_isBillboard(model)) {
            this->func_800361E8();
        } else {
            this->func_80036158();
        }
    }
    if (model->unk54 == 0) {
        model->func_800300CC(tree);
    }
    GolModelBase* override = entity->overrideAnim[result.pad];
    s32 back = 0;
    Unk_8011DC28_Node* node;
    s32 front = FALSE;
    if (this->flags & 0x20) {
        front = !(this->flags & 0x80);
    }
    if (front) {
        node = lists[0];
    } else {
        node = lists[1];
        back = 1;
    }
    while (node != NULL) {
        if (node->unk1A == 0) {
            this->dl[this->frame].disableClipping();
        } else {
            this->dl[this->frame].enableClipping();
        }
        model->func_8002FCB4(this, &this->dl[this->frame], m, override, node);
        node = node->next[back];
    }
}
#else
INCLUDE_ASM("src/main/tu_318E0", func_800316E4);
#endif

void N64RenderContext::vfunc45(GolBillboard* billboard) {
    GolWorldEntity_FrustumResult result;
    Vec3f pos;
    Vec3f dir;
    billboard->vfunc6((Vec3f*)&this->unk48, &result);
    if (result.result == 0) {
        return;
    }
    if (this->mtxCount >= 640) {
        this->mtxCount = 0;
    }
    Mtx* m = &this->mtx[this->mtxCount++];
    this->unk8->node->vfunc8(&pos.x, &dir.x);
    dir.x = -dir.x;
    dir.y = -dir.y;
    dir.z = -dir.z;
    if (result.result == 2) {
        this->dl[this->frame].disableClipping();
    } else {
        this->dl[this->frame].enableClipping();
    }
    func_800383C0(billboard, this, &this->dl[this->frame], &pos, &dir, m);
}

void N64RenderContext::func_80031B58(Unk_800025D0* drawState, Unk_80002918* surface, s32 useZBuffer, s32) {
    if (this->flags & 1) {
        this->vfunc7();
    }
    this->drawState = drawState;
    this->surface = surface;
    this->unk8 = NULL;
    this->tasksPending = 0;
    this->frame = 0;
    this->doneMsg.type = OS_SC_DONE_MSG;
    this->drawState->func_80010A6C(this);
    osCreateMesgQueue(&this->doneQueue, this->doneMsgBuf, ARRAY_COUNT(this->doneMsgBuf));
    this->cmdQueue = osScGetCmdQ(&this->drawState->scheduler);
    this->func_800372D4();
    if (useZBuffer) {
        this->zbuffer.func_8003B2FC((s32)this->drawState, this->surface);
        this->flags |= 0x22;
    }
    s32 flags = this->flags;
    this->flags = flags | 0x101;
    if (this->drawState->unkC & 8) {
        this->flags = flags | 0x141;
    }
    this->func_80032CD0();
    this->material.func_8002EB08();
    if (D_80072C24 == 0) {
        osCreateMesgQueue(&D_800ADB10, D_800ADB30, ARRAY_COUNT(D_800ADB30));
        memset(&D_800AE120, 0, sizeof(D_800AE120));
        osCreateMesgQueue(&D_800ADB10, D_800ADB30, ARRAY_COUNT(D_800ADB30));
        osScAddClient(&this->drawState->scheduler, &D_800AE120, &D_800ADB10);
        // The stack pointer given is the base of the stack, not its top.
        osCreateThread(&D_800ADB70, 0x3E, func_80036108, this, D_800ADD20, 0x29);
        osStartThread(&D_800ADB70);
        D_80072C24 = 1;
    }
}

void N64RenderContext::func_80031D18(Gfx** pgfx, N64Camera* camera) {
    Gfx* gfx = *pgfx;
    s32 i;
    s32 j;
    camera->vfunc11();
    this->unk48 = camera->frustum;

    if (++this->unkCA4 >= 16) {
        this->unkCA4 = 0;
    }
    Vp* vp = &this->unkBA0[this->unkCA4];
    *vp = camera->viewport;
    gSPViewport(gfx++, OS_K0_TO_PHYSICAL(vp));

    if (++this->unkCA0 >= 32) {
        this->unkCA0 = 0;
    }
    Mtx* m = &this->unk3A0[this->unkCA0];
    s32* ai = (s32*)&m->m[0][0];
    s32* af = (s32*)&m->m[2][0];
    i = 0;
    do {
        j = 0;
        do {
            s32 e1 = FTOFIX32(camera->projection.m[i][j * 2]);
            s32 e2 = FTOFIX32(camera->projection.m[i][j * 2 + 1]);
            *(ai++) = (e1 & 0xFFFF0000) | ((e2 >> 16) & 0xFFFF);
            *(af++) = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
            j++;
        } while (j < 2);
        i++;
    } while (i < 4);
    gSPMatrix(gfx++, OS_K0_TO_PHYSICAL(m), G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPPerspNormalize(gfx++, camera->perspNorm);
    gDPPipeSync(gfx++);
    Viewport sc = camera->GolCameraBase::viewport;
    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, sc.x, sc.y, sc.w, sc.h);
    *pgfx = gfx;
}

// The surface's size as unsigned words.
static inline u32 Surface_width(GolSurface* s) {
    return s->unk26;
}

static inline u32 Surface_height(GolSurface* s) {
    return s->unk28;
}

void N64RenderContext::func_80031FFC(s32 flags, GolSurface* target, GolCameraBase* camera, ColorRGBA* clearColor) {
    Gfx* gfx;
    u8* addr;
    s32 pitch;
    if (!this->dl[this->frame].reserve(&gfx, 0x60)) {
        return;
    }
    Gfx* start = gfx;
    Unk_80003A08* zbuffer = &this->zbuffer;

    // Point the depth image at the z-buffer and clear it.
    if (zbuffer->unk22 & 1) {
        zbuffer->GolSurface::vfunc2(&addr, &pitch, 3);
        gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 0, 0, Surface_width(zbuffer), Surface_height(zbuffer));
        gDPSetDepthImage(gfx++, OS_K0_TO_PHYSICAL(addr));
        gDPPipeSync(gfx++);
        if (flags & 5) {
            gDPSetRenderMode(gfx++, G_RM_OPA_SURF, G_RM_NOOP2);
            gDPSetCycleType(gfx++, G_CYC_FILL);
            gDPSetColorImage(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_16b, zbuffer->unk26, OS_K0_TO_PHYSICAL(addr));
            gDPSetFillColor(gfx++, GPACK_ZDZ(G_MAXFBZ, 0) << 16 | GPACK_ZDZ(G_MAXFBZ, 0));
            gDPFillRectangle(gfx++, 0, 0, zbuffer->unk26 - 1, zbuffer->unk28 - 1);
            gDPPipeSync(gfx++);
        }
        zbuffer->GolSurface::vfunc3();
    }

    // Draw into the target, cleared to clearColor on flag 1.
    target->vfunc2(&addr, &pitch, 3);
    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 0, 0, Surface_width(target), Surface_height(target));
    if (target->hdr.bitDepth == 16) {
        gDPSetColorImage(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_16b, target->unk26, OS_K0_TO_PHYSICAL(addr));
    } else {
        gDPSetColorImage(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_32b, target->unk26, OS_K0_TO_PHYSICAL(addr));
    }
    gDPPipeSync(gfx++);
    if (flags & 1) {
        gDPSetRenderMode(gfx++, G_RM_OPA_SURF, G_RM_NOOP2);
        gDPSetCycleType(gfx++, G_CYC_FILL);
        gDPSetFillColor(gfx++, GPACK_RGBA5551(clearColor->r, clearColor->g, clearColor->b, clearColor->a) << 16 |
                                   GPACK_RGBA5551(clearColor->r, clearColor->g, clearColor->b, clearColor->a));
        gDPFillRectangle(gfx++, 0, 0, target->unk26 - 1, target->unk28 - 1);
    }
    target->vfunc3();

    // RSP state.
    gSPSegment(gfx++, 0, 0);
    gSPClearGeometryMode(gfx++, G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                                    G_TEXTURE_GEN_LINEAR | G_LOD);
    if (this->zbuffer.unk22 & 1) {
        gSPSetGeometryMode(gfx++, G_ZBUFFER);
    } else {
        gSPClearGeometryMode(gfx++, G_ZBUFFER);
    }
    if ((this->frame + this->dl)->clipping) {
        gSPSetGeometryMode(gfx++, G_CLIPPING);
    } else {
        gSPClearGeometryMode(gfx++, G_CLIPPING);
    }
    gSPSetGeometryMode(gfx++, G_SHADE | G_CULL_BACK | G_SHADING_SMOOTH);
    gSPTexture(gfx++, 0, 0, 0, G_TX_RENDERTILE, G_OFF);
    gSPClipRatio(gfx++, FRUSTRATIO_1);
    this->func_80031D18(&gfx, (N64Camera*)camera);

    // RDP state, and the render-state caches.
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPPipelineMode(gfx++, G_PM_NPRIMITIVE);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    gDPSetTextureDetail(gfx++, G_TD_CLAMP);
    gDPSetTextureLOD(gfx++, G_TL_TILE);
    gDPSetTextureLUT(gfx++, G_TT_NONE);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gDPSetTextureConvert(gfx++, G_TC_FILT);
    gDPSetCombineMode(gfx++, G_CC_SHADE, G_CC_SHADE);
    gDPSetDepthSource(gfx++, G_ZS_PIXEL);
    gDPSetColorDither(gfx++, G_CD_BAYER);
    gDPSetAlphaDither(gfx++, G_AD_DISABLE);
    this->unk130 = 0x50A694;
    this->unk144 = 0;
    this->unk148 = 0;
    this->unk14C = 0;
    this->unk134 = -1;
    this->unk150 = 0;
    this->unk10F8 = 0;
    this->unk10FC = 0;
    if (this->drawState->unkC & 8) {
        if (this->zbuffer.unk22 & 1) {
            gDPSetRenderMode(gfx++, G_RM_AA_ZB_OPA_SURF, G_RM_NOOP2);
        } else {
            gDPSetRenderMode(gfx++, G_RM_AA_OPA_SURF, G_RM_NOOP2);
        }
    } else if (this->zbuffer.unk22 & 1) {
        gDPSetRenderMode(gfx++, G_RM_ZB_OPA_SURF, G_RM_NOOP2);
    } else {
        gDPSetRenderMode(gfx++, G_RM_OPA_SURF, G_RM_NOOP2);
    }
    gDPSetCombineKey(gfx++, G_CK_NONE);
    gDPSetAlphaCompare(gfx++, G_AC_NONE);
    gDPPipeSync(gfx++);
    this->dl[this->frame].func_8002BC14(gfx - start);
}

void N64RenderContext::vfunc60() {
    u8* framebuffer;
    s32 pitch;
    if (!(this->unk154 & 1)) {
        return;
    }
    this->dl[this->frame].close(1);
    this->task[this->frame].list.t.type = M_GFXTASK;
    this->task[this->frame].list.t.flags = OS_TASK_LOADABLE;
    this->task[this->frame].list.t.ucode_boot = (u64*)rspbootTextStart;
    this->task[this->frame].list.t.ucode_boot_size = (u32)rspbootTextEnd - (u32)rspbootTextStart;
    this->task[this->frame].list.t.ucode = (u64*)gspF3DEX2_NoN_fifoTextStart;
    this->task[this->frame].list.t.ucode_size = (u32)gspF3DEX2_NoN_fifoTextEnd - (u32)gspF3DEX2_NoN_fifoTextStart;
    this->task[this->frame].list.t.ucode_data = (u64*)gspF3DEX2_NoN_fifoDataStart;
    this->task[this->frame].list.t.ucode_data_size = (u32)gspF3DEX2_NoN_fifoDataEnd - (u32)gspF3DEX2_NoN_fifoDataStart;
    this->task[this->frame].list.t.dram_stack = D_8008CB10;
    this->task[this->frame].list.t.dram_stack_size = SP_DRAM_STACK_SIZE8;
    Gfx* buf = (this->frame + this->dl)->buffer;
    this->task[this->frame].list.t.data_ptr = (u64*)buf;
    u32 n = (this->frame + this->dl)->count;
    this->task[this->frame].list.t.data_size = n * sizeof(Gfx);
    this->task[this->frame].list.t.output_buff = D_8008CF10;
    this->task[this->frame].list.t.output_buff_size = D_8008CF10 + ARRAY_COUNT(D_8008CF10);
    this->task[this->frame].list.t.yield_data_ptr = D_800ACF10;
    this->task[this->frame].list.t.yield_data_size = OS_YIELD_DATA_SIZE;
    this->task[this->frame].next = NULL;
    this->task[this->frame].flags = OS_SC_NEEDS_RSP | OS_SC_NEEDS_RDP | OS_SC_LAST_TASK | OS_SC_SWAPBUFFER;
    this->surface->vfunc2(&framebuffer, &pitch, 3);
    this->task[this->frame].framebuffer = framebuffer;
    this->surface->vfunc3();
    this->task[this->frame].msgQ = &this->doneQueue;
    this->task[this->frame].msg = &this->doneMsg;
    if (D_80072C28 != 0) {
        osSendMesg(this->cmdQueue, &this->task[this->frame], OS_MESG_BLOCK);
    } else {
        this->vfunc61();
        Unk_80002918* front = (Unk_80002918*)this->drawState->unk10;
        while (TRUE) {
            front->func_8002BDA0(0);
        }
    }
    this->frame = (this->frame + 1) & 1;
    this->tasksPending++;
    this->unk154 &= ~7;
    if (this->unk154 & 8) {
        this->unk154 &= ~8;
        this->vfunc61();
    }
}


void N64RenderContext::func_80032CD0() {
    this->unk2C = 9;
    func_8004B3BC(D_80072C20);
    this->unk30 = new GolSurfaceFormat[this->unk2C];
    func_8004B390();
    if (this->unk30 == NULL) {
        __assert("", NULL, 0, NULL);
    }
    // I4
    this->unk30[0].maskRed = 0;
    this->unk30[0].maskGreen = 0;
    this->unk30[0].maskBlue = 0;
    this->unk30[0].maskAlpha = 0;
    this->unk30[0].unk10 = 0xF;
    this->unk30[0].paletteMask = 0;
    this->unk30[0].bitDepth = 4;
    // I8
    this->unk30[1].maskRed = 0;
    this->unk30[1].maskGreen = 0;
    this->unk30[1].maskBlue = 0;
    this->unk30[1].maskAlpha = 0;
    this->unk30[1].unk10 = 0xFF;
    this->unk30[1].paletteMask = 0;
    this->unk30[1].bitDepth = 8;
    // IA4
    this->unk30[2].maskRed = 0;
    this->unk30[2].maskGreen = 0;
    this->unk30[2].maskBlue = 0;
    this->unk30[2].maskAlpha = 1;
    this->unk30[2].unk10 = 0xE;
    this->unk30[2].paletteMask = 0;
    this->unk30[2].bitDepth = 4;
    // IA8
    this->unk30[3].maskRed = 0;
    this->unk30[3].maskGreen = 0;
    this->unk30[3].maskBlue = 0;
    this->unk30[3].maskAlpha = 0xF;
    this->unk30[3].unk10 = 0xF0;
    this->unk30[3].paletteMask = 0;
    this->unk30[3].bitDepth = 8;
    // IA16
    this->unk30[4].maskRed = 0;
    this->unk30[4].maskGreen = 0;
    this->unk30[4].maskBlue = 0;
    this->unk30[4].maskAlpha = 0xFF;
    this->unk30[4].unk10 = 0xFF00;
    this->unk30[4].paletteMask = 0;
    this->unk30[4].bitDepth = 16;
    // RGBA16 (5551)
    this->unk30[5].maskRed = 0xF800;
    this->unk30[5].maskGreen = 0x7C0;
    this->unk30[5].maskBlue = 0x3E;
    this->unk30[5].maskAlpha = 1;
    this->unk30[5].unk10 = 0;
    this->unk30[5].paletteMask = 0;
    this->unk30[5].bitDepth = 16;
    // RGBA32
    this->unk30[6].maskRed = 0xFF000000;
    this->unk30[6].maskGreen = 0xFF0000;
    this->unk30[6].maskBlue = 0xFF00;
    this->unk30[6].maskAlpha = 0xFF;
    this->unk30[6].unk10 = 0;
    this->unk30[6].paletteMask = 0;
    this->unk30[6].bitDepth = 32;
    // CI4
    this->unk30[7].maskRed = 0;
    this->unk30[7].maskGreen = 0;
    this->unk30[7].maskBlue = 0;
    this->unk30[7].maskAlpha = 0;
    this->unk30[7].unk10 = 0;
    this->unk30[7].paletteMask = 0xF;
    this->unk30[7].bitDepth = 4;
    // CI8
    this->unk30[8].maskRed = 0;
    this->unk30[8].maskGreen = 0;
    this->unk30[8].maskBlue = 0;
    this->unk30[8].maskAlpha = 0;
    this->unk30[8].unk10 = 0;
    this->unk30[8].paletteMask = 0xFF;
    this->unk30[8].bitDepth = 8;
}

void N64RenderContext::vfunc57() {
    Gfx* gfx;
    if ((this->zbuffer.unk22 & 1) && this->dl[this->frame].reserve(&gfx, 45)) {
        Gfx* start = gfx;
        gSPSetGeometryMode(gfx++, G_ZBUFFER);
        this->flags |= 0x20;
        this->unk130 |= 0x100;
        this->func_80034F64(&this->material, &gfx);
        this->dl[this->frame].func_8002BC14(gfx - start);
    }
}

#ifdef NON_MATCHING
// Draws one screen-space triangle with the material's texture (this->material when NULL): forces
// the ortho matrix, loads three vertices and overwrites their screen position, depth, texture
// coordinates and colour.
void N64RenderContext::vfunc34(Unk_80033098* v0, Unk_80033098* v1, Unk_80033098* v2, GolMaterial* material) {  // differs: register allocation only (the display list pointer, the scale factors, ST temporaries)
    Gfx* start;
    Gfx* gfx;
    this->func_80034884();
    Unk_8002BD80* dl;
    if (!(dl = &this->dl[this->frame])->reserve(&start, 70)) {
        start = NULL;
        gfx = NULL;
        this->func_8003471C();
    } else {
        gfx = start;
        gSPForceMatrix(gfx++, OS_K0_TO_PHYSICAL(&D_80072C30));
        gSPVertex(gfx++, this->unk348, 3, 0);
        GolMaterial* mat = material;
        if (mat == NULL) {
            mat = &this->material;
        }
        this->func_80034F64(mat, &gfx);
        u32 xy;
        u32 st;
        u32 rgba;
        s32 sScale = 0x10000;
        s32 tScale = 0x10000;
        GolSurface* tex = (GolSurface*)mat->linked;
        if (tex != NULL) {
            sScale = tex->unk26 << 9;
            tScale = tex->unk28 << 9;
        }
        xy = ((s32)(v0->x * 4.0f) << 16) | (s32)(v0->y * 4.0f);
        gSPModifyVertex(gfx++, 0, G_MWO_POINT_XYSCREEN, xy);
        gSPModifyVertex(gfx++, 0, G_MWO_POINT_ZSCREEN, 5000);
        st = (((u32)((s16)(v0->s * 128.0f * 32.0f) * sScale) >> 16) << 16) |
             ((u32)((s16)(v0->t * 128.0f * 32.0f) * tScale) >> 16);
        gSPModifyVertex(gfx++, 0, G_MWO_POINT_ST, st);
        rgba = (v0->color.r << 24) | (v0->color.g << 16) | (v0->color.b << 8) | v0->color.a;
        gSPModifyVertex(gfx++, 0, G_MWO_POINT_RGBA, rgba);
        xy = ((s32)(v1->x * 4.0f) << 16) | (s32)(v1->y * 4.0f);
        gSPModifyVertex(gfx++, 1, G_MWO_POINT_XYSCREEN, xy);
        gSPModifyVertex(gfx++, 1, G_MWO_POINT_ZSCREEN, 5000);
        st = (((u32)((s16)(v1->s * 128.0f * 32.0f) * sScale) >> 16) << 16) |
             ((u32)((s16)(v1->t * 128.0f * 32.0f) * tScale) >> 16);
        gSPModifyVertex(gfx++, 1, G_MWO_POINT_ST, st);
        rgba = (v1->color.r << 24) | (v1->color.g << 16) | (v1->color.b << 8) | v1->color.a;
        gSPModifyVertex(gfx++, 1, G_MWO_POINT_RGBA, rgba);
        xy = ((s32)(v2->x * 4.0f) << 16) | (s32)(v2->y * 4.0f);
        gSPModifyVertex(gfx++, 2, G_MWO_POINT_XYSCREEN, xy);
        gSPModifyVertex(gfx++, 2, G_MWO_POINT_ZSCREEN, 5000);
        st = (((u32)((s16)(v2->s * 128.0f * 32.0f) * sScale) >> 16) << 16) |
             ((u32)((s16)(v2->t * 128.0f * 32.0f) * tScale) >> 16);
        gSPModifyVertex(gfx++, 2, G_MWO_POINT_ST, st);
        rgba = (v2->color.r << 24) | (v2->color.g << 16) | (v2->color.b << 8) | v2->color.a;
        gSPModifyVertex(gfx++, 2, G_MWO_POINT_RGBA, rgba);
        gSP1Triangle(gfx++, 1, 0, 2, 0);
        dl->func_8002BC14(gfx - start);
        this->func_8003471C();
    }
}
#else
INCLUDE_ASM("src/main/tu_318E0", func_80033098);
#endif

#ifdef NON_MATCHING
// Appends to *pgfx the load of tex into texture memory as tile 0, in the RDP format its pixel
// format gives: colour-indexed (4 or 8 bit), intensity-alpha (4/8/16 bit) or intensity (4/8 bit),
// otherwise RGBA (16 or 32 bit). Clamped in s and t.
void N64RenderContext::func_80033528(Gfx** pgfx, GolSurface* tex) {  // differs: the load-block word: the ROM folds MIN(lrs, 0x7FF) and the dxt divisor into branch arms (0x6C bytes longer); registers
    u8* addr;
    s32 pitch;
    Gfx* gfx = *pgfx;
    tex->vfunc2(&addr, &pitch, 3);
    if (tex->hdr.paletteMask != 0) {
        if (tex->hdr.bitDepth == 4) {
            gDPLoadTextureBlock_4b(gfx++, addr, G_IM_FMT_CI, (u32)tex->unk26, (u32)tex->unk28, 0, G_TX_CLAMP, G_TX_CLAMP,
                                   G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        } else {
            gDPLoadTextureBlock(gfx++, addr, G_IM_FMT_CI, G_IM_SIZ_8b, (u32)tex->unk26, (u32)tex->unk28, 0, G_TX_CLAMP,
                                G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        }
    } else if (tex->hdr.unk10 != 0) {
        if (tex->hdr.maskAlpha != 0) {
            switch (tex->hdr.bitDepth) {
                case 4:
                    gDPLoadTextureBlock_4b(gfx++, addr, G_IM_FMT_IA, (u32)tex->unk26, (u32)tex->unk28, 0, G_TX_CLAMP,
                                           G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                    break;
                case 16:
                    gDPLoadTextureBlock(gfx++, addr, G_IM_FMT_IA, G_IM_SIZ_16b, (u32)tex->unk26, (u32)tex->unk28, 0,
                                        G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                    break;
                case 8:
                    gDPLoadTextureBlock(gfx++, addr, G_IM_FMT_IA, G_IM_SIZ_8b, (u32)tex->unk26, (u32)tex->unk28, 0,
                                        G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                    break;
            }
        } else if (tex->hdr.bitDepth == 4) {
            gDPLoadTextureBlock_4b(gfx++, addr, G_IM_FMT_I, (u32)tex->unk26, (u32)tex->unk28, 0, G_TX_CLAMP, G_TX_CLAMP,
                                   G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        } else {
            gDPLoadTextureBlock(gfx++, addr, G_IM_FMT_I, G_IM_SIZ_8b, (u32)tex->unk26, (u32)tex->unk28, 0, G_TX_CLAMP,
                                G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        }
    } else if (tex->hdr.bitDepth == 16) {
        gDPLoadTextureBlock(gfx++, addr, G_IM_FMT_RGBA, G_IM_SIZ_16b, (u32)tex->unk26, (u32)tex->unk28, 0, G_TX_CLAMP,
                            G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    } else {
        gDPLoadTextureBlock(gfx++, addr, G_IM_FMT_RGBA, G_IM_SIZ_32b, (u32)tex->unk26, (u32)tex->unk28, 0, G_TX_CLAMP,
                            G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    }
    tex->vfunc3();
    *pgfx = gfx;
}
#else
INCLUDE_ASM("src/main/tu_318E0", func_80033528);
#endif

#ifdef NON_MATCHING
void N64RenderContext::vfunc37(GolModelEntity* entity, Unk_80033FD8* cb, s32 idx) {  // differs: `this` in $s0 not $s2, the model in $s2 not $s3; two instructions shorter
    GolWorldEntity_FrustumResult result;
    if (idx == -1) {
        entity->vfunc6((Vec3f*)&this->unk48, &result);
        if (result.result == 0) {
            return;
        }
    } else {
        result.pad = idx;
    }
    if (this->unk10F0 != 0) {
        cb->vfunc1(this, entity, result.pad);
    }
    Unk_80002C58* model = (Unk_80002C58*)entity->anim[result.pad];
    this->unk10F8 = N64RenderContext_isBillboard(model);
    if (this->unk10F8) {
        entity->func_800224FC(&this->mtxF);
        this->mtxF.m[3][0] = entity->translation.x;
        this->mtxF.m[3][1] = entity->translation.y;
        this->mtxF.m[3][2] = entity->translation.z;
        this->unk10F4 = entity->scale * entity->anim[0]->unk40;
    } else {
        entity->func_800243D0(&this->mtxF, result.pad);
        this->mtxF.m[3][0] = entity->translation.x;
        this->mtxF.m[3][1] = entity->translation.y;
        this->mtxF.m[3][2] = entity->translation.z;
    }
    this->unk10EC = &this->mtxF;
    this->unkCA8 = cb;
    this->unkCAC.entity = entity;
    this->unkCC8.entity = entity;
    this->unk10E8 = model->unk4C;
    GolModelBase* override = entity->overrideAnim[result.pad];
    this->unk10E4 = (Unk_80002AC8*)entity->vfunc23(result.pad);
    if (this->unk10E4 != NULL) {
        entity->vfunc24(result.pad);
        this->unk10E4->vfunc10(&this->mtxF);
    }
    model->func_8002FF7C(this, override);
    if (this->unk10F0 != 0) {
        cb->vfunc2(this, entity, result.pad);
    }
    this->unkCA8 = NULL;
    this->unk10F0 = 0;
}
#else
INCLUDE_ASM("src/main/tu_318E0", func_80033FD8);
#endif

void N64RenderContext::func_800341F0(s32 first, u32 start, s32 count) {
    Unk_80033FD8_Vertex* v = &this->unkCE4[first];
    u32 i = start;
    u32 end = start + count;
    Vec3f p;
    Vec3f n;
    if (this->unk10F8 != 0) {
        while (i < end) {
            this->unk10E8->vfunc6(i, &p);
            v->pos.x = p.x * this->unk10EC->m[0][0] * this->unk10F4;
            v->pos.y = p.x * this->unk10EC->m[0][1] * this->unk10F4;
            v->pos.z = p.x * this->unk10EC->m[0][2] * this->unk10F4;
            v->pos.x += p.y * this->unk10EC->m[1][0] * this->unk10F4;
            v->pos.y += p.y * this->unk10EC->m[1][1] * this->unk10F4;
            v->pos.z += p.y * this->unk10EC->m[1][2] * this->unk10F4;
            v->pos.x += p.z * this->unk10EC->m[2][0] * this->unk10F4;
            v->pos.y += p.z * this->unk10EC->m[2][1] * this->unk10F4;
            v->pos.z += p.z * this->unk10EC->m[2][2] * this->unk10F4;
            v->pos.x += this->unk10EC->m[3][0];
            v->pos.y += this->unk10EC->m[3][1];
            v->pos.z += this->unk10EC->m[3][2];
            this->unk10E8->vfunc8(i, &n);
            v->normal.x = n.x * this->unk10EC->m[0][0];
            v->normal.y = n.x * this->unk10EC->m[0][1];
            v->normal.z = n.x * this->unk10EC->m[0][2];
            v->normal.x += n.y * this->unk10EC->m[1][0];
            v->normal.y += n.y * this->unk10EC->m[1][1];
            v->normal.z += n.y * this->unk10EC->m[1][2];
            v->normal.x += n.z * this->unk10EC->m[2][0];
            v->normal.y += n.z * this->unk10EC->m[2][1];
            v->normal.z += n.z * this->unk10EC->m[2][2];
            this->unk10E8->vfunc7(i, (Vec3f*)v->uv);
            v++;
            i++;
        }
    } else {
        while (i < end) {
            this->unk10E8->vfunc6(i, &p);
            v->pos.x = p.x * this->unk10EC->m[0][0];
            v->pos.y = p.x * this->unk10EC->m[0][1];
            v->pos.z = p.x * this->unk10EC->m[0][2];
            v->pos.x += p.y * this->unk10EC->m[1][0];
            v->pos.y += p.y * this->unk10EC->m[1][1];
            v->pos.z += p.y * this->unk10EC->m[1][2];
            v->pos.x += p.z * this->unk10EC->m[2][0];
            v->pos.y += p.z * this->unk10EC->m[2][1];
            v->pos.z += p.z * this->unk10EC->m[2][2];
            v->pos.x += this->unk10EC->m[3][0];
            v->pos.y += this->unk10EC->m[3][1];
            v->pos.z += this->unk10EC->m[3][2];
            this->unk10E8->vfunc9(i, (u8*)&v->normal);
            this->unk10E8->vfunc7(i, (Vec3f*)v->uv);
            v++;
            i++;
        }
    }
    this->unkCAC.unk10 = first;
    this->unkCAC.unk14 = start;
    this->unkCAC.unk18 = count;
    if (this->unk10F0 != 0) {
        this->unkCA8->vfunc3(&this->unkCAC);
    }
}

void N64RenderContext::func_8003471C() {
    Viewport vp = this->unk8->viewport;
    s32 full = FALSE;
    Gfx* gfx;
    if (vp.x == 0 && vp.y == 0 && vp.w == this->surface->unk26) {
        full = vp.h == this->surface->unk28;
    }
    if (!full && this->dl[this->frame].reserve(&gfx, 10)) {
        Gfx* start = gfx;
        gDPSetScissor(gfx++, G_SC_NON_INTERLACE, vp.x, vp.y, vp.w, vp.h);
        this->dl[this->frame].func_8002BC14(gfx - start);
    }
}

void N64RenderContext::func_80034884() {
    Viewport vp = this->unk8->viewport;
    s32 full = FALSE;
    Gfx* gfx;
    if (vp.x == 0 && vp.y == 0 && vp.w == this->surface->unk26) {
        full = vp.h == this->surface->unk28;
    }
    if (!full && this->dl[this->frame].reserve(&gfx, 10)) {
        Gfx* start = gfx;
        gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 0, 0, Surface_width(this->surface), Surface_height(this->surface));
        this->dl[this->frame].func_8002BC14(gfx - start);
    }
}

void N64RenderContext::vfunc13(Unk_800263C0* light) {
    if (this->unk118 < 3) {
        *(this->unk118 + this->unk2D44) = light->color;
        Vec3f dir = light->dir;
        vec3_normalize(&dir, &dir);
        f32 v = dir.x * 128.0f;
        this->unk1100.l[this->unk118].l.dir[0] = (v < 127.0f) ? -(s32)v : -127;
        v = dir.y * 128.0f;
        this->unk1100.l[this->unk118].l.dir[1] = (v < 127.0f) ? -(s32)v : -127;
        v = dir.z * 128.0f;
        this->unk1100.l[this->unk118].l.dir[2] = (v < 127.0f) ? -(s32)v : -127;
        this->unk10FC = 0;
        this->flags |= 0x8000;
        this->unk120[this->unk118++] = light;
    }
}

#ifndef NON_MATCHING
INCLUDE_RODATA("src/main/tu_318E0", _vt.16N64RenderContext);
#endif

void N64RenderContext::func_80034B58(GolMaterial* material, Gfx** pgfx) {
    if (this->unk1138 >= 128) {
        this->unk1138 = 0;
    }
    Lights3* lights = &this->unk1140[this->unk1138++];
    Color4 color = material->color2;
    u8 v;
    v = (u32)(color.c[0] * this->unk2D40.r) >> 8;
    lights->a.l.col[0] = v;
    lights->a.l.colc[0] = v;
    v = (u32)(color.c[1] * this->unk2D40.g) >> 8;
    lights->a.l.col[1] = v;
    lights->a.l.colc[1] = v;
    v = (u32)(color.c[2] * this->unk2D40.b) >> 8;
    lights->a.l.col[2] = v;
    lights->a.l.colc[2] = v;
    color = material->color1;
    Light* light = &lights->l[0];
    for (u32 i = 0; i < this->unk118; i++) {
        v = (u32)(color.c[0] * this->unk2D44[i].r) >> 8;
        light->l.col[0] = v;
        light->l.colc[0] = v;
        v = (u32)(color.c[1] * this->unk2D44[i].g) >> 8;
        light->l.col[1] = v;
        light->l.colc[1] = v;
        v = (u32)(color.c[2] * this->unk2D44[i].b) >> 8;
        light->l.col[2] = v;
        light->l.colc[2] = v;
        light->l.dir[0] = this->unk1100.l[i].l.dir[0];
        light->l.dir[1] = this->unk1100.l[i].l.dir[1];
        light->l.dir[2] = this->unk1100.l[i].l.dir[2];
    }
    Gfx* gfx = *pgfx;
    if (this->unk10FC != 0) {
        switch (this->unk118) {
            case 3:
                gSPLight(gfx++, &lights->l[0], 1);
                gSPLight(gfx++, &lights->l[1], 2);
                gSPLight(gfx++, &lights->l[2], 3);
                gSPLight(gfx++, &lights->a, 4);
                break;
            case 2:
                gSPLight(gfx++, &lights->l[0], 1);
                gSPLight(gfx++, &lights->l[1], 2);
                gSPLight(gfx++, &lights->a, 3);
                break;
            case 1:
                gSPLight(gfx++, &lights->l[0], 1);
                gSPLight(gfx++, &lights->a, 2);
                break;
            case 0:
                gSPLight(gfx++, &lights->a, 1);
                break;
        }
    } else {
        switch (this->unk118) {
            case 3:
                gSPNumLights(gfx++, NUMLIGHTS_3);
                gSPLight(gfx++, &lights->l[0], 1);
                gSPLight(gfx++, &lights->l[1], 2);
                gSPLight(gfx++, &lights->l[2], 3);
                gSPLight(gfx++, &lights->a, 4);
                break;
            case 2:
                gSPNumLights(gfx++, NUMLIGHTS_2);
                gSPLight(gfx++, &lights->l[0], 1);
                gSPLight(gfx++, &lights->l[1], 2);
                gSPLight(gfx++, &lights->a, 3);
                break;
            case 1:
                gSPNumLights(gfx++, NUMLIGHTS_1);
                gSPLight(gfx++, &lights->l[0], 1);
                gSPLight(gfx++, &lights->a, 2);
                break;
            case 0:
                gSPNumLights(gfx++, NUMLIGHTS_1);
                gSPLight(gfx++, &lights->l[0], 1);
                gSPLight(gfx++, &lights->a, 2);
                break;
        }
        this->unk10FC = 1;
    }
    *pgfx = gfx;
}

#ifdef NON_MATCHING
// The render modes func_80034F64 picks from by index (othermode L words).
static const u32 D_80003028[64] = {
    0x0C084000, 0x0C087008, 0x00404240, 0x0C087008, 0x04404240, 0x04407048, 0x04404240, 0x04407048,
    0x00442230, 0x0C087038, 0x00404A50, 0x0C087038, 0x04404A50, 0x04407AD0, 0x04404A50, 0x04407AD0,
    0x00442048, 0x0C087008, 0x004041C8, 0x0C087008, 0x044041C8, 0x04407048, 0x044041C8, 0x04407048,
    0x00442078, 0x0C087038, 0x004049D8, 0x04407AD0, 0x04404A50, 0x04407AD0, 0x04404A50, 0x04407AD0,
    0x0C084000, 0x0C087008, 0x00484240, 0x0C087008, 0x04484240, 0x04487048, 0x04484240, 0x04487048,
    0x00442230, 0x0C087038, 0x00484A50, 0x0C087038, 0x04484A50, 0x04487AD0, 0x04484A50, 0x04487AD0,
    0x00442048, 0x0C087008, 0x004841C8, 0x0C087008, 0x044841C8, 0x04487048, 0x044841C8, 0x04487048,
    0x00442078, 0x0C087038, 0x004849D8, 0x04487AD0, 0x04484A50, 0x04487AD0, 0x04484A50, 0x04487AD0,
};
#endif

// The surface's bit depth as an unsigned word (Surface_width/Surface_height are above).
static inline u32 Surface_depth(GolSurface* s) {
    return s->hdr.bitDepth;
}

#ifdef NON_MATCHING
void N64RenderContext::func_80034F64(GolMaterial* material, Gfx** pgfx) {  // differs: gSPTexture after the texture change: _g/w0 in a0/a1 swapped, two insns reordered
    if (this->unk10F8 != 0) {
        this->func_80034B58(material, pgfx);
    }
    Gfx* gfx = *pgfx;
    u32 flags = material->flags;
    s32 synced = FALSE;
    if (this->unk150 != 0) {
        flags |= 0x1200;
        flags &= ~0x2100;
        if (this->unk134 != this->unk138) {
            gDPPipeSync(gfx++);
            synced = TRUE;
            this->unk134 = this->unk138;
            gDPSetFogColor(gfx++, 0, 0, 0, this->unk134);
        }
    } else if (flags & 0x1000) {
        if (this->unk134 != material->unk1F) {
            gDPPipeSync(gfx++);
            synced = TRUE;
            this->unk134 = material->unk1F;
            gDPSetFogColor(gfx++, 0, 0, 0, this->unk134);
        }
    } else if (flags & 0x100) {
        s32 changed = this->unk144 != material->unk1E && this->unk148 != material->unk1F;
        if (changed) {
            this->unk130 |= 0x200;
        }
    }

    if (flags != this->unk130) {
        if (!synced) {
            gDPPipeSync(gfx++);
            synced = TRUE;
        }
        if ((flags & 0xC00) != (this->unk130 & 0xC00)) {
            if (flags & 0x800) {
                gDPSetTextureFilter(gfx++, G_TF_POINT);
            } else {
                gDPSetTextureFilter(gfx++, G_TF_BILERP);
            }
        }
        if ((flags & 6) != (this->unk130 & 6)) {
            if (flags & 4) {
                gSPSetGeometryMode(gfx++, G_SHADING_SMOOTH);
            } else {
                gSPClearGeometryMode(gfx++, G_SHADING_SMOOTH);
            }
        }
        if (!(flags & 8)) {
            if (this->unk130 & 8) {
                gSPTexture(gfx++, 0, 0, 0, G_TX_RENDERTILE, G_OFF);
                this->unk14C = 0;
                gDPSetCombineMode(gfx++, G_CC_SHADE, G_CC_SHADE);
            }
        } else if ((flags & 0x178) != (this->unk130 & 0x178)) {
            if (flags & 0x10) {
                if (flags & 0x140) {
                    gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
                } else {
                    gDPSetCombineMode(gfx++, G_CC_DECALRGB, G_CC_DECALRGB);
                }
            } else if (flags & 0x140) {
                gDPSetCombineMode(gfx++, G_CC_MODULATERGBA, G_CC_MODULATERGBA);
            } else {
                gDPSetCombineMode(gfx++, G_CC_MODULATERGB, G_CC_MODULATERGB);
            }
        }
        if ((flags & 0x33C0) != (this->unk130 & 0x33C0)) {
            u32 mode = ((u32)this->flags >> 2) & 0x10;
            if (this->flags & 0x20) {
                mode |= 8;
            }
            if (flags & 0x1000) {
                mode |= 4;
            } else {
                this->unk134 = -1;
            }
            if (flags & 0x100) {
                u8 blend = material->unk1E;
                s32 additive = FALSE;
                if (blend == 6) {
                    additive = material->unk1F == 1;
                }
                if (additive) {
                    mode |= 0x20;
                }
                this->unk144 = blend;
                mode |= 2;
                this->unk148 = material->unk1F;
            }
            if (flags & 0x40) {
                gDPSetAlphaCompare(gfx++, G_AC_THRESHOLD);
                mode |= 1;
                gDPSetBlendColor(gfx++, 0, 0, 0, material->unk1D);
                this->unk140 = material->unk1D;
            } else if (this->unk130 & 0x40) {
                gDPSetAlphaCompare(gfx++, G_AC_NONE);
            }
            gSPSetOtherMode(gfx++, G_SETOTHERMODE_L, G_MDSFT_RENDERMODE, 29, D_80003028[mode]);
        }
        this->unk130 = flags;
    }

    s32 newTexture = FALSE;
    if (material->linked != NULL) {
        newTexture = this->unk14C != (GolSurface*)material->linked;
    }
    if (newTexture) {
        if (!synced) {
            gDPPipeSync(gfx++);
        }
        GolSurface* tex = (GolSurface*)material->linked;
        gSPTexture(gfx++, Surface_width(tex) << 9, Surface_height(tex) << 9, 0, G_TX_RENDERTILE, G_ON);
        u8* addr;
        s32 pitch;
        tex->vfunc2(&addr, &pitch, 3);
        u32 masks = 0;
        u32 n;
        for (n = tex->unk26; !(n & 1); n >>= 1) {
            masks++;
        }
        u32 maskt = 0;
        for (n = tex->unk28; !(n & 1); n >>= 1) {
            maskt++;
        }
        if (tex->hdr.paletteMask != 0) {
            gDPSetTextureLUT(gfx++, G_TT_RGBA16);
            GolTexturePalette* pal = (GolTexturePalette*)tex->vfunc8();
            if (tex->hdr.bitDepth == 4) {
                gDPLoadTLUT_pal16(gfx++, 0, pal->data);
                gDPLoadTextureBlock_4b(gfx++, addr, G_IM_FMT_CI, Surface_width(tex), Surface_height(tex), 0,
                                       G_TX_WRAP | G_TX_NOMIRROR, G_TX_WRAP | G_TX_NOMIRROR, masks, maskt,
                                       G_TX_NOLOD, G_TX_NOLOD);
            } else {
                gDPLoadTLUT_pal256(gfx++, pal->data);
                gDPLoadTextureBlock(gfx++, addr, G_IM_FMT_CI, G_IM_SIZ_8b, Surface_width(tex), Surface_height(tex), 0,
                                    G_TX_WRAP | G_TX_NOMIRROR, G_TX_WRAP | G_TX_NOMIRROR, masks, maskt,
                                    G_TX_NOLOD, G_TX_NOLOD);
            }
        } else if (tex->hdr.unk10 != 0) {
            gDPSetTextureLUT(gfx++, G_TT_NONE);
            if (tex->hdr.maskAlpha != 0) {
                switch (Surface_depth(tex)) {
                    case 4:
                        gDPLoadTextureBlock_4b(gfx++, addr, G_IM_FMT_IA, Surface_width(tex), Surface_height(tex), 0,
                                               G_TX_WRAP | G_TX_NOMIRROR, G_TX_WRAP | G_TX_NOMIRROR, masks,
                                               maskt, G_TX_NOLOD, G_TX_NOLOD);
                        break;
                    case 8:
                        gDPLoadTextureBlock(gfx++, addr, G_IM_FMT_IA, G_IM_SIZ_8b, Surface_width(tex), Surface_height(tex), 0,
                                            G_TX_WRAP | G_TX_NOMIRROR, G_TX_WRAP | G_TX_NOMIRROR, masks, maskt,
                                            G_TX_NOLOD, G_TX_NOLOD);
                        break;
                    case 16:
                        gDPLoadTextureBlock(gfx++, addr, G_IM_FMT_IA, G_IM_SIZ_16b, Surface_width(tex), Surface_height(tex), 0,
                                            G_TX_WRAP | G_TX_NOMIRROR, G_TX_WRAP | G_TX_NOMIRROR, masks, maskt,
                                            G_TX_NOLOD, G_TX_NOLOD);
                        break;
                }
            } else if (tex->hdr.bitDepth == 4) {
                gDPLoadTextureBlock_4b(gfx++, addr, G_IM_FMT_I, Surface_width(tex), Surface_height(tex), 0,
                                       G_TX_WRAP | G_TX_NOMIRROR, G_TX_WRAP | G_TX_NOMIRROR, masks, maskt,
                                       G_TX_NOLOD, G_TX_NOLOD);
            } else {
                gDPLoadTextureBlock(gfx++, addr, G_IM_FMT_I, G_IM_SIZ_8b, Surface_width(tex), Surface_height(tex), 0,
                                    G_TX_WRAP | G_TX_NOMIRROR, G_TX_WRAP | G_TX_NOMIRROR, masks, maskt,
                                    G_TX_NOLOD, G_TX_NOLOD);
            }
        } else {
            gDPSetTextureLUT(gfx++, G_TT_NONE);
            if (tex->hdr.bitDepth == 16) {
                gDPLoadTextureBlock(gfx++, addr, G_IM_FMT_RGBA, G_IM_SIZ_16b, Surface_width(tex), Surface_height(tex), 0,
                                    G_TX_WRAP | G_TX_NOMIRROR, G_TX_WRAP | G_TX_NOMIRROR, masks, maskt,
                                    G_TX_NOLOD, G_TX_NOLOD);
            } else {
                gDPLoadTextureBlock(gfx++, addr, G_IM_FMT_RGBA, G_IM_SIZ_32b, Surface_width(tex), Surface_height(tex), 0,
                                    G_TX_WRAP | G_TX_NOMIRROR, G_TX_WRAP | G_TX_NOMIRROR, masks, maskt,
                                    G_TX_NOLOD, G_TX_NOLOD);
            }
        }
        tex->vfunc3();
        this->unk14C = tex;
    }
    *pgfx = gfx;
}
#else
INCLUDE_ASM("src/main/tu_318E0", func_80034F64);
#endif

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

void N64RenderContext::vfunc58(UNK) {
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

#ifdef NON_MATCHING
s32 N64RenderContext::vfunc1() {  // differs: matches, but the compiler emits the vtables after the literals only once func_80034F64 matches (D_80003028)
    if (this->flags & 2) {
        this->zbuffer.func_8003B2FC((s32)this->drawState, this->surface);
    }
    return 0;
}
#else
INCLUDE_ASM("src/main/tu_318E0", func_80036A68);
#endif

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

N64RenderContext::~N64RenderContext() {
    this->vfunc7();
}

#ifdef NON_MATCHING
N64RenderContext::N64RenderContext() {  // differs: matches, but the compiler emits the vtables after the literals only once func_80034F64 matches (D_80003028)
    this->func_80030CE0();
}
#else
INCLUDE_RODATA("src/main/tu_318E0", D_80003018);

INCLUDE_RODATA("src/main/tu_318E0", D_80003028);

INCLUDE_ASM("src/main/tu_318E0", __16N64RenderContext);
#endif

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

void N64RenderContext::func_80037738(GolSurface* v) {
    this->unk14C = v;
}

GolSurface* N64RenderContext::func_80037740() {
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

// func_80037824 is the compiler's local copy of Unk_80003018's implicit destructor.
#ifndef NON_MATCHING
INCLUDE_ASM("src/main/tu_318E0", func_80037824);
#endif
