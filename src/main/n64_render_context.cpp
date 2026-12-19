#include "common.h"
#include "types/scene/n64_skeleton.h"
#include "ultra_gu.h"
#include "PR/os.h"
#include "PR/ucode.h"
#include "types/render/gol_render_device.h"
#include "types/render/draw_state.h"
#include "types/gol_model_entity.h"
#include "types/scene/gol_billboard.h"
#include "types/scene/n64_billboard.h"
#include "types/camera/n64_camera.h"
#include "types/n64_model.h"
#include "types/gol_stream.h"
#include "types/gol_texture_palette.h"
#include "src/main/n64_render_context.h"
#include "src/main/gol_font_base.h"
#include "src/main/n64_camera.h"
#include "src/main/n64_tiled_surface.h"
#include "src/main/n64_skeleton.h"
#include "src/main/n64_billboard.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"
#include "src/main/math.h"
#include "src/seg2/bsp_tree.h"
#include "types/bsp_tree.h"

void N64RenderContext::reset() {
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
    memset(&this->unkCAC, 0, sizeof(DrawCallback_Batch));
    memset(&this->unkCC8, 0, sizeof(DrawCallback_Batch));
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
    guOrtho(&gOrthoMtx, -5.0f, 5.0f, -5.0f, 5.0f, 1.0f, 10.0f, 1.0f);
    gDisplayListSize = 0x1E000;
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
void N64RenderContext::drawModelScrolled(GolModelEntity* entity, f32 f1, f32 f2) {  // differs: the skeleton call keeps `override` in $s5 where the ROM copies it to $s0
    GolWorldEntity_FrustumResult result;
    entity->testFrustum(&this->unk48, &result);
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
    this->computeModelMatrix(entity, result.pad);
    N64RenderContext_mtxF2L(this, m);
    N64Model* model = (N64Model*)entity->anim[result.pad];
    GolModelBase* override = entity->overrideAnim[result.pad];
    this->unk10E4 = (N64Skeleton*)entity->getSkeleton(result.pad);
    if (this->unk10E4 != NULL) {
        if (this->mtxCount + this->unk10E4->count > 640) {
            this->mtxCount = 0;
        }
        u32 first = this->mtxCount;
        this->mtxCount = first + this->unk10E4->count;
        entity->poseSkeleton(result.pad);
        Mtx* bones = &this->mtx[first];
        ((N64Skeleton*)this->unk10E4)->buildBoneMatrices(&this->mtxF, bones);
        model->buildSkinnedDisplayListScrolled(this, &this->dl[this->frame], m, bones, this->unk10E4->count, override, f1, f2);
        return;
    }
    model->buildDisplayListScrolled(this, &this->dl[this->frame], m, override, f1, f2);
}
#else
INCLUDE_ASM("src/main/n64_render_context", drawModelScrolled__16N64RenderContextP14GolModelEntityff);
#endif

// Whether a model's vertex array is camera-facing (types 2 and 3).
static inline s32 N64RenderContext_isBillboard(GolModelBase* model) {
    s32 result = FALSE;
    u16 type = model->positions->unk2;
    if (type == 2) {
        result = TRUE;
    } else if (type == 3) {
        result = TRUE;
    }
    return result;
}

// libultra's guMtxF2L on a camera's projection: float matrix to the RSP's fixed-point Mtx.
static inline void N64RenderContext_guMtxF2L(N64Camera* camera, Mtx* m) {
    s32 i;
    s32 j;
    s32* ai = (s32*)&m->m[0][0];
    s32* af = (s32*)&m->m[2][0];
    i = 0;
    do {
        j = 0;
        do {
            s32 e1 = FTOFIX32(camera->viewProj[i][j * 2]);
            s32 e2 = FTOFIX32(camera->viewProj[i][j * 2 + 1]);
            *(ai++) = (e1 & 0xFFFF0000) | ((e2 >> 16) & 0xFFFF);
            *(af++) = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
            j++;
        } while (j < 2);
        i++;
    } while (i < 4);
}

#ifdef NON_MATCHING
void N64RenderContext::emitModel(GolModelEntity* entity, N64DisplayList* dl, s32 idx) {  // differs: register allocation and scheduling throughout (0x554 vs 0x574 bytes)
    GolCameraBase* camera = NULL;
    s32 billboard;
    Vec3f pos;
    if (this->mtxCount >= 640) {
        this->mtxCount = 0;
    }
    billboard = FALSE;
    Mtx* m = &this->mtx[this->mtxCount++];
    N64Model* model = (N64Model*)entity->anim[idx];
    if (N64RenderContext_isBillboard(model) && (this->flags & 0x8000)) {
        billboard = TRUE;
    }
    if (billboard) {
        entity->getMatrix4(&this->mtxF);
        entity->getPosition(&pos);
        camera = this->unk8;
        this->mtxF.m[3][0] = pos.x;
        this->mtxF.m[3][1] = pos.y;
        if (++this->unkCA0 >= 32) {
            this->unkCA0 = 0;
        }
        this->mtxF.m[3][2] = pos.z;
        Mtx* proj = &this->unk3A0[this->unkCA0];
        ((N64Camera*)camera)->getScaledViewProjMtx(proj, entity->scale * entity->anim[idx]->scale, (f32*)&pos);
        this->emitProjection(proj);
    } else {
        entity->getLodMatrix(&this->mtxF, idx);
        this->mtxF.m[3][0] = entity->translation.x;
        this->mtxF.m[3][1] = entity->translation.y;
        this->mtxF.m[3][2] = entity->translation.z;
    }
    N64RenderContext_mtxF2L(this, m);
    if (this->unk10F8 != billboard) {
        if (billboard) {
            this->enableLighting();
        } else {
            this->disableLighting();
            camera = this->unk8;
            if (++this->unkCA0 >= 32) {
                this->unkCA0 = 0;
            }
            Mtx* proj = &this->unk3A0[this->unkCA0];
            N64RenderContext_guMtxF2L((N64Camera*)camera, proj);
            this->emitProjection(proj);
        }
    }
    GolModelBase* override = entity->overrideAnim[idx];
    N64Skeleton* skeleton = (N64Skeleton*)entity->getSkeleton(idx);
    if (skeleton != NULL) {
        entity->poseSkeleton(idx);
        if (this->mtxCount + skeleton->count > 640) {
            this->mtxCount = 0;
        }
        u32 first = this->mtxCount;
        Mtx* bones = &this->mtx[first];
        this->mtxCount = first + skeleton->count;
        if (billboard) {
            f32 scale = entity->scale * entity->anim[idx]->scale;
            ((N64Skeleton*)skeleton)->buildScaledBoneMatrices(&this->mtxF, bones, scale);
            if (this->mtxCount + skeleton->count > 640) {
                this->mtxCount = 0;
            }
            u32 first2 = this->mtxCount;
            Mtx* bones2 = &this->mtx[first2];
            Mtx* out = bones2;
            this->mtxCount = first2 + skeleton->count;
            GolTransform* bone = skeleton->nodes;
            GolTransform* end = bone + skeleton->count;
            while (bone < end) {
                pos.x = bone->world.m[3][0];
                pos.y = bone->world.m[3][1];
                pos.z = bone->world.m[3][2];
                ((N64Camera*)camera)->getScaledViewProjMtx(out, scale, (f32*)&pos);
                bone++;
                out++;
            }
            model->buildSkinnedDisplayListProj(this, dl, m, bones, bones2, skeleton->count, override);
            return;
        }
        ((N64Skeleton*)skeleton)->buildBoneMatrices(&this->mtxF, bones);
        model->buildSkinnedDisplayList(this, dl, m, bones, skeleton->count, override);
        return;
    }
    model->buildDisplayList(this, dl, m, override);
}
#else
INCLUDE_ASM("src/main/n64_render_context", emitModel__16N64RenderContextP14GolModelEntityP14N64DisplayListl);
#endif

#ifdef NON_MATCHING
void N64RenderContext::drawSortedModel(GolBspModelEntity* entity) {  // differs: $a0/$v1 swapped in the billboard tests; the front/back flag is computed with srl/xori
    GolWorldEntity_FrustumResult result;
    SortedTreeNode* lists[2];
    entity->testFrustum(&this->unk48, &result);
    if (result.result == 0) {
        return;
    }
    void* tree = entity->unk84[result.pad];
    ((BspTree*)tree)->cullFrustum(&this->unk48, (BspTree_Leaf**)&lists[0], (BspTree_Leaf**)&lists[1]);
    if (this->mtxCount >= 640) {
        this->mtxCount = 0;
    }
    Mtx* m = &this->mtx[this->mtxCount++];
    Mat4f* mf = &this->mtxF;
    entity->getLodMatrix(mf, result.pad);
    mf->m[3][0] = entity->translation.x;
    mf->m[3][1] = entity->translation.y;
    mf->m[3][2] = entity->translation.z;
    N64RenderContext_mtxF2L(this, m);
    N64Model* model = (N64Model*)entity->anim[result.pad];
    if (this->unk10F8 != N64RenderContext_isBillboard(model)) {
        if (N64RenderContext_isBillboard(model)) {
            this->enableLighting();
        } else {
            this->disableLighting();
        }
    }
    if (model->maxDlSize == 0) {
        model->computeMaxDlSize((N64Model_NodeList*)tree);
    }
    GolModelBase* override = entity->overrideAnim[result.pad];
    s32 back = 0;
    SortedTreeNode* node;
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
        model->buildNodeDisplayList(this, &this->dl[this->frame], m, override, node);
        node = node->next[back];
    }
}
#else
INCLUDE_ASM("src/main/n64_render_context", drawSortedModel__16N64RenderContextP17GolBspModelEntity);
#endif

void N64RenderContext::drawBillboard(GolBillboard* billboard) {
    GolWorldEntity_FrustumResult result;
    Vec3f pos;
    Vec3f dir;
    billboard->testFrustum(&this->unk48, &result);
    if (result.result == 0) {
        return;
    }
    if (this->mtxCount >= 640) {
        this->mtxCount = 0;
    }
    Mtx* m = &this->mtx[this->mtxCount++];
    this->unk8->node->getForwardUp(&pos.x, &dir.x);
    dir.x = -dir.x;
    dir.y = -dir.y;
    dir.z = -dir.z;
    if (result.result == 2) {
        this->dl[this->frame].disableClipping();
    } else {
        this->dl[this->frame].enableClipping();
    }
    ((N64Billboard*)billboard)->drawQuad(this, &this->dl[this->frame], &pos, &dir, m);
}

void N64RenderContext::open(N64DrawState* drawState, N64FrameBuffer* surface, s32 useZBuffer, s32) {
    if (this->flags & 1) {
        this->close();
    }
    this->drawState = drawState;
    this->surface = surface;
    this->unk8 = NULL;
    this->tasksPending = 0;
    this->frame = 0;
    this->doneMsg.type = OS_SC_DONE_MSG;
    this->drawState->addDevice(this);
    osCreateMesgQueue(&this->doneQueue, this->doneMsgBuf, ARRAY_COUNT(this->doneMsgBuf));
    this->cmdQueue = osScGetCmdQ(&this->drawState->scheduler);
    this->openDisplayLists();
    if (useZBuffer) {
        this->zbuffer.allocate((s32)this->drawState, this->surface);
        this->flags |= 0x22;
    }
    s32 flags = this->flags;
    this->flags = flags | 0x101;
    if (this->drawState->unkC & 8) {
        this->flags = flags | 0x141;
    }
    this->initFormats();
    this->material.func_8002EB08();
    if (gPreNmiThreadStarted == 0) {
        osCreateMesgQueue(&gPreNmiMsgQueue, gPreNmiMsgBuf, ARRAY_COUNT(gPreNmiMsgBuf));
        memset(&gPreNmiScClient, 0, sizeof(gPreNmiScClient));
        osCreateMesgQueue(&gPreNmiMsgQueue, gPreNmiMsgBuf, ARRAY_COUNT(gPreNmiMsgBuf));
        osScAddClient(&this->drawState->scheduler, &gPreNmiScClient, &gPreNmiMsgQueue);
        // The stack pointer given is the base of the stack, not its top.
        osCreateThread(&gPreNmiThread, 0x3E, N64RenderContext_PreNmiThread, this, gPreNmiThreadStack, 0x29);
        osStartThread(&gPreNmiThread);
        gPreNmiThreadStarted = 1;
    }
}

void N64RenderContext::emitCamera(Gfx** pgfx, N64Camera* camera) {
    Gfx* gfx = *pgfx;
    camera->update();
    this->unk48 = camera->frustum;

    if (++this->unkCA4 >= 16) {
        this->unkCA4 = 0;
    }
    Vp* vp = &this->unkBA0[this->unkCA4];
    *vp = camera->vp;
    gSPViewport(gfx++, OS_K0_TO_PHYSICAL(vp));

    if (++this->unkCA0 >= 32) {
        this->unkCA0 = 0;
    }
    Mtx* m = &this->unk3A0[this->unkCA0];
    N64RenderContext_guMtxF2L(camera, m);
    gSPMatrix(gfx++, OS_K0_TO_PHYSICAL(m), G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPPerspNormalize(gfx++, camera->perspNorm);
    gDPPipeSync(gfx++);
    Viewport sc = camera->viewport;
    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, sc.left, sc.top, sc.right, sc.bottom);
    *pgfx = gfx;
}

// The surface's size as unsigned words.
static inline u32 Surface_width(GolSurface* s) {
    return s->unk26;
}

static inline u32 Surface_height(GolSurface* s) {
    return s->unk28;
}

void N64RenderContext::setupFrame(s32 flags, GolSurface* target, GolCameraBase* camera, ColorRGBA* clearColor) {
    Gfx* gfx;
    u8* addr;
    s32 pitch;
    if (!this->dl[this->frame].reserve(&gfx, 0x60)) {
        return;
    }
    Gfx* start = gfx;
    N64ZBuffer* zbuffer = &this->zbuffer;

    // Point the depth image at the z-buffer and clear it.
    if (zbuffer->unk22 & 1) {
        zbuffer->GolSurface::lock(&addr, &pitch, 3);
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
        zbuffer->GolSurface::unlock();
    }

    // Draw into the target, cleared to clearColor on flag 1.
    target->lock(&addr, &pitch, 3);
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
    target->unlock();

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
    this->emitCamera(&gfx, (N64Camera*)camera);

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
    this->dl[this->frame].commit(gfx - start);
}

void N64RenderContext::endScene() {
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
    this->task[this->frame].list.t.dram_stack = gRspDramStack;
    this->task[this->frame].list.t.dram_stack_size = SP_DRAM_STACK_SIZE8;
    Gfx* buf = (this->frame + this->dl)->buffer;
    this->task[this->frame].list.t.data_ptr = (u64*)buf;
    u32 n = (this->frame + this->dl)->count;
    this->task[this->frame].list.t.data_size = n * sizeof(Gfx);
    this->task[this->frame].list.t.output_buff = gRspFifoBuffer;
    this->task[this->frame].list.t.output_buff_size = gRspFifoBuffer + ARRAY_COUNT(gRspFifoBuffer);
    this->task[this->frame].list.t.yield_data_ptr = gRspYieldBuffer;
    this->task[this->frame].list.t.yield_data_size = OS_YIELD_DATA_SIZE;
    this->task[this->frame].next = NULL;
    this->task[this->frame].flags = OS_SC_NEEDS_RSP | OS_SC_NEEDS_RDP | OS_SC_LAST_TASK | OS_SC_SWAPBUFFER;
    this->surface->lock(&framebuffer, &pitch, 3);
    this->task[this->frame].framebuffer = framebuffer;
    this->surface->unlock();
    this->task[this->frame].msgQ = &this->doneQueue;
    this->task[this->frame].msg = &this->doneMsg;
    if (gGfxSubmitEnabled != 0) {
        osSendMesg(this->cmdQueue, &this->task[this->frame], OS_MESG_BLOCK);
    } else {
        this->waitIdle();
        N64FrameBuffer* front = (N64FrameBuffer*)this->drawState->unk10;
        while (TRUE) {
            front->fillBuffers(0);
        }
    }
    this->frame = (this->frame + 1) & 1;
    this->tasksPending++;
    this->unk154 &= ~7;
    if (this->unk154 & 8) {
        this->unk154 &= ~8;
        this->waitIdle();
    }
}


void N64RenderContext::initFormats() {
    this->unk2C = 9;
    Heap_PushId(gRenderContextHeapId);
    this->unk30 = new GolSurfaceFormat[this->unk2C];
    Heap_PopId();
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

void N64RenderContext::enableZBuffer() {
    Gfx* gfx;
    if ((this->zbuffer.unk22 & 1) && this->dl[this->frame].reserve(&gfx, 45)) {
        Gfx* start = gfx;
        gSPSetGeometryMode(gfx++, G_ZBUFFER);
        this->flags |= 0x20;
        this->unk130 |= 0x100;
        this->emitMaterial(&this->material, &gfx);
        this->dl[this->frame].commit(gfx - start);
    }
}

#ifdef NON_MATCHING
// Draws one screen-space triangle with the material's texture (this->material when NULL): forces
// the ortho matrix, loads three vertices and overwrites their screen position, depth, texture
// coordinates and colour.
void N64RenderContext::drawScreenTriangle(ScreenVertex* v0, ScreenVertex* v1, ScreenVertex* v2, GolMaterial* material, s32) {  // differs: register allocation only (the display list pointer, the scale factors, ST temporaries)
    Gfx* start;
    Gfx* gfx;
    this->setFullScissor();
    N64DisplayList* dl;
    if (!(dl = &this->dl[this->frame])->reserve(&start, 70)) {
        start = NULL;
        gfx = NULL;
        this->setViewportScissor();
    } else {
        gfx = start;
        gSPForceMatrix(gfx++, OS_K0_TO_PHYSICAL(&gOrthoMtx));
        gSPVertex(gfx++, this->unk348, 3, 0);
        GolMaterial* mat = material;
        if (mat == NULL) {
            mat = &this->material;
        }
        this->emitMaterial(mat, &gfx);
        u32 xy;
        u32 st;
        u32 rgba;
        s32 sScale = 0x10000;
        s32 tScale = 0x10000;
        GolSurface* tex = mat->texture;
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
        dl->commit(gfx - start);
        this->setViewportScissor();
    }
}
#else
INCLUDE_ASM("src/main/n64_render_context", drawScreenTriangle__16N64RenderContextP12ScreenVertexN21P11GolMaterial);
#endif

#ifdef NON_MATCHING
// Appends to *pgfx the load of tex into texture memory as tile 0, in the RDP format its pixel
// format gives: colour-indexed (4 or 8 bit), intensity-alpha (4/8/16 bit) or intensity (4/8 bit),
// otherwise RGBA (16 or 32 bit). Clamped in s and t.
void N64RenderContext::emitTextureLoad(Gfx** pgfx, GolSurface* tex) {  // differs: the load-block word: the ROM folds MIN(lrs, 0x7FF) and the dxt divisor into branch arms (0x6C bytes longer); registers
    u8* addr;
    s32 pitch;
    Gfx* gfx = *pgfx;
    tex->lock(&addr, &pitch, 3);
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
    tex->unlock();
    *pgfx = gfx;
}
#else
INCLUDE_ASM("src/main/n64_render_context", emitTextureLoad__16N64RenderContextPP3GfxP10GolSurface);
#endif

#ifdef NON_MATCHING
void N64RenderContext::drawModelTransformed(GolModelEntity* entity, DrawCallback* cb, s32 idx) {  // differs: `this` in $s0 not $s2, the model in $s2 not $s3; two instructions shorter
    GolWorldEntity_FrustumResult result;
    if (idx == -1) {
        entity->testFrustum(&this->unk48, &result);
        if (result.result == 0) {
            return;
        }
    } else {
        result.pad = idx;
    }
    if (this->unk10F0 != 0) {
        cb->begin(this, entity, result.pad);
    }
    N64Model* model = (N64Model*)entity->anim[result.pad];
    this->unk10F8 = N64RenderContext_isBillboard(model);
    if (this->unk10F8) {
        entity->getMatrix4(&this->mtxF);
        this->mtxF.m[3][0] = entity->translation.x;
        this->mtxF.m[3][1] = entity->translation.y;
        this->mtxF.m[3][2] = entity->translation.z;
        this->unk10F4 = entity->scale * entity->anim[0]->scale;
    } else {
        entity->getLodMatrix(&this->mtxF, result.pad);
        this->mtxF.m[3][0] = entity->translation.x;
        this->mtxF.m[3][1] = entity->translation.y;
        this->mtxF.m[3][2] = entity->translation.z;
    }
    this->unk10EC = &this->mtxF;
    this->unkCA8 = cb;
    this->unkCAC.entity = entity;
    this->unkCC8.entity = entity;
    this->unk10E8 = model->vertices;
    GolModelBase* override = entity->overrideAnim[result.pad];
    this->unk10E4 = (N64Skeleton*)entity->getSkeleton(result.pad);
    if (this->unk10E4 != NULL) {
        entity->poseSkeleton(result.pad);
        this->unk10E4->pose(&this->mtxF);
    }
    model->drawTransformed(this, override);
    if (this->unk10F0 != 0) {
        cb->end(this, entity, result.pad);
    }
    this->unkCA8 = NULL;
    this->unk10F0 = 0;
}
#else
INCLUDE_ASM("src/main/n64_render_context", drawModelTransformed__16N64RenderContextP14GolModelEntityP12DrawCallbackl);
#endif

void N64RenderContext::transformVertices(s32 first, u32 start, s32 count) {
    DrawCallback_Vertex* v = &this->unkCE4[first];
    u32 i = start;
    u32 end = start + count;
    Vec3f p;
    Vec3f n;
    if (this->unk10F8 != 0) {
        while (i < end) {
            this->unk10E8->getPosition(i, &p);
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
            this->unk10E8->getNormal(i, &n);
            v->normal.x = n.x * this->unk10EC->m[0][0];
            v->normal.y = n.x * this->unk10EC->m[0][1];
            v->normal.z = n.x * this->unk10EC->m[0][2];
            v->normal.x += n.y * this->unk10EC->m[1][0];
            v->normal.y += n.y * this->unk10EC->m[1][1];
            v->normal.z += n.y * this->unk10EC->m[1][2];
            v->normal.x += n.z * this->unk10EC->m[2][0];
            v->normal.y += n.z * this->unk10EC->m[2][1];
            v->normal.z += n.z * this->unk10EC->m[2][2];
            this->unk10E8->getTexCoord(i, (Vec3f*)v->uv);
            v++;
            i++;
        }
    } else {
        while (i < end) {
            this->unk10E8->getPosition(i, &p);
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
            this->unk10E8->getColor(i, (u8*)&v->normal);
            this->unk10E8->getTexCoord(i, (Vec3f*)v->uv);
            v++;
            i++;
        }
    }
    this->unkCAC.unk10 = first;
    this->unkCAC.unk14 = start;
    this->unkCAC.unk18 = count;
    if (this->unk10F0 != 0) {
        this->unkCA8->onVertices(&this->unkCAC);
    }
}

void N64RenderContext::setViewportScissor() {
    Viewport vp = this->unk8->viewport;
    s32 full = FALSE;
    Gfx* gfx;
    if (vp.left == 0 && vp.top == 0 && vp.right == this->surface->unk26) {
        full = vp.bottom == this->surface->unk28;
    }
    if (!full && this->dl[this->frame].reserve(&gfx, 10)) {
        Gfx* start = gfx;
        gDPSetScissor(gfx++, G_SC_NON_INTERLACE, vp.left, vp.top, vp.right, vp.bottom);
        this->dl[this->frame].commit(gfx - start);
    }
}

void N64RenderContext::setFullScissor() {
    Viewport vp = this->unk8->viewport;
    s32 full = FALSE;
    Gfx* gfx;
    if (vp.left == 0 && vp.top == 0 && vp.right == this->surface->unk26) {
        full = vp.bottom == this->surface->unk28;
    }
    if (!full && this->dl[this->frame].reserve(&gfx, 10)) {
        Gfx* start = gfx;
        gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 0, 0, Surface_width(this->surface), Surface_height(this->surface));
        this->dl[this->frame].commit(gfx - start);
    }
}

void N64RenderContext::addLight(DirectionalLight* light) {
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
INCLUDE_RODATA("src/main/n64_render_context", _vt.16N64RenderContext);
#endif

void N64RenderContext::emitLights(GolMaterial* material, Gfx** pgfx) {
    if (this->unk1138 >= 128) {
        this->unk1138 = 0;
    }
    Lights3* lights = &this->unk1140[this->unk1138++];
    Color4 color = material->ambient;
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
    color = material->diffuse;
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
// The render modes emitMaterial picks from by index (othermode L words).
static const u32 sRenderModeTable[64] = {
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
void N64RenderContext::emitMaterial(GolMaterial* material, Gfx** pgfx) {  // differs: none; it makes the compiler emit sRenderModeTable, so it waits with vfunc1 (tiers.csv)
    if (this->unk10F8 != 0) {
        this->emitLights(material, pgfx);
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
        if (this->unk134 != material->dstBlend) {
            gDPPipeSync(gfx++);
            synced = TRUE;
            this->unk134 = material->dstBlend;
            gDPSetFogColor(gfx++, 0, 0, 0, this->unk134);
        }
    } else if (flags & 0x100) {
        s32 changed = this->unk144 != material->srcBlend && this->unk148 != material->dstBlend;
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
                u8 blend = material->srcBlend;
                s32 additive = FALSE;
                if (blend == 6) {
                    additive = material->dstBlend == 1;
                }
                if (additive) {
                    mode |= 0x20;
                }
                this->unk144 = blend;
                mode |= 2;
                this->unk148 = material->dstBlend;
            }
            if (flags & 0x40) {
                gDPSetAlphaCompare(gfx++, G_AC_THRESHOLD);
                mode |= 1;
                gDPSetBlendColor(gfx++, 0, 0, 0, material->alphaRef);
                this->unk140 = material->alphaRef;
            } else if (this->unk130 & 0x40) {
                gDPSetAlphaCompare(gfx++, G_AC_NONE);
            }
            gSPSetOtherMode(gfx++, G_SETOTHERMODE_L, G_MDSFT_RENDERMODE, 29, sRenderModeTable[mode]);
        }
        this->unk130 = flags;
    }

    s32 newTexture = FALSE;
    if (material->texture != NULL) {
        newTexture = this->unk14C != material->texture;
    }
    if (newTexture) {
        if (!synced) {
            gDPPipeSync(gfx++);
        }
        GolSurface* tex = material->texture;
        u32 tw = Surface_width(tex) << 9;
        u32 th = Surface_height(tex) << 9;
        gSPTexture(gfx++, tw, th, 0, G_TX_RENDERTILE, G_ON);
        u8* addr;
        s32 pitch;
        tex->lock(&addr, &pitch, 3);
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
            GolTexturePalette* pal = (GolTexturePalette*)tex->getPalette();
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
        tex->unlock();
        this->unk14C = tex;
    }
    *pgfx = gfx;
}
#else
INCLUDE_ASM("src/main/n64_render_context", emitMaterial__16N64RenderContextP11GolMaterialPP3Gfx);
#endif

#if defined(VERSION_PAL) && !defined(NON_MATCHING)
INCLUDE_ASM("src/main/n64_render_context", N64RenderContext_PreNmiThread);
#else
// Waits for the scheduler's pre-NMI message, then stops task submission and file reads.
void N64RenderContext_PreNmiThread(void*) {  // differs (pal): the ROM puts its 1.0f literal after the vtable
    OSScMsg* msg;
    while (TRUE) {
        osRecvMesg(&gPreNmiMsgQueue, (OSMesg*)&msg, OS_MESG_BLOCK);
        if (msg->type == OS_SC_PRE_NMI_MSG) {
#if defined(VERSION_PAL)
            osViBlack(TRUE);
#endif
            gGfxSubmitEnabled = 0;
            RomFile::haltReads();
#if defined(VERSION_PAL)
            osViSetYScale(1.0f);
            while (osAfterPreNMI() != 0) {
            }
#endif
        }
    }
}
#endif

void N64RenderContext::disableLighting() {
    Gfx* gfx;
    if (this->dl[this->frame].reserve(&gfx, 20)) {
        Gfx* start = gfx;
        this->unk10F8 = 0;
        this->unk10FC = 0;
        gSPClearGeometryMode(gfx++, G_LIGHTING);
        this->dl[this->frame].commit(gfx - start);
    }
}

void N64RenderContext::enableLighting() {
    Gfx* gfx;
    if (this->dl[this->frame].reserve(&gfx, 20)) {
        Gfx* start = gfx;
        this->unk10F8 = 1;
        this->unk10FC = 0;
        gSPSetGeometryMode(gfx++, G_LIGHTING);
        this->dl[this->frame].commit(gfx - start);
    }
}

void N64RenderContext::setAmbientLight(ColorRGBA* color) {
    GolRenderDevice::setAmbientLight(color);
    this->unk2D40 = *color;
}

void N64RenderContext::clearAlphaOverride() {
    this->unk150 = 0;
}

void N64RenderContext::setAlphaOverride(s32 a, s32 b) {
    this->unk138 = a;
    this->unk150 = 1;
}

void N64RenderContext::runCallbackDraw(s32 a, s32 b) {
    this->unkCC8.unk14 = a;
    this->unkCC8.unk18 = b;
    if (this->unk10F0 != 0) {
        this->unkCA8->onDraw(&this->unkCC8);
    }
}

void N64RenderContext::setBoneMatrix(s32 bone) {
    this->unk10EC = &this->unk10E4->getTransform(bone)->world;
}

void N64RenderContext::setCallbackMaterial(GolMaterial* material) {
    this->unkCAC.material = material;
    this->unkCC8.material = material;
}

void N64RenderContext::drawModelWithCallback(GolModelEntity* entity, DrawCallback* cb, s32 idx) {
    this->unk10F0 = 1;
    this->drawModelTransformed(entity, cb, idx);
}

void N64RenderContext::waitIdle() {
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

void N64RenderContext::drawImage(void* src, f32 a2, s32 x, s32 y, s32 w, s32 h) {
    GolRect rect;
    this->setFullScissor();
    rect.unk0 = x;
    rect.unk4 = y;
    rect.unk8 = x + w;
    rect.unkC = y + h;
    N64TiledSurface_Draw(src, this, &this->dl[this->frame], a2, &rect, NULL);
    this->setViewportScissor();
}

void N64RenderContext::drawImageRegion(void* src, f32 a2, s32 x, s32 y, s32 w, s32 h, s32 x2, s32 y2, s32 w2, s32 h2) {
    GolRect r1;
    GolRect r2;
    this->setFullScissor();
    r1.unk0 = x;
    r1.unk4 = y;
    r1.unk8 = x + w;
    r1.unkC = y + h;
    r2.unk0 = x2;
    r2.unk4 = y2;
    r2.unk8 = x2 + w2;
    r2.unkC = y2 + h2;
    N64TiledSurface_DrawRegion(src, this, &this->dl[this->frame], a2, &r1, &r2, NULL);
    this->setViewportScissor();
}

void N64RenderContext::drawImageClipped(void* src, f32 a2, GolRect* a3, GolRect* a4) {
    this->setFullScissor();
    N64TiledSurface_Draw(src, this, &this->dl[this->frame], a2, a3, a4);
    this->setViewportScissor();
}

void N64RenderContext::drawImageRegionClipped(void* src, f32 a2, GolRect* a3, GolRect* a4, GolRect* a5) {
    this->setFullScissor();
    N64TiledSurface_DrawRegion(src, this, &this->dl[this->frame], a2, a3, a4, a5);
    this->setViewportScissor();
}

void N64RenderContext::drawStringFitted(void* a1, GolFontBase* font, UNK a3, UNK a4, f32 a5, f32 a6, UNK a7, UNK a8) {
    this->setFullScissor();
    font->drawInBox((GolString*)a1, this, a3, a4, a5, a6, (GolRect*)a7, a8);
    this->setViewportScissor();
}

void N64RenderContext::drawString(void* a1, GolFontBase* font, UNK a3, UNK a4, f32 a5, f32 a6, UNK a7, UNK a8) {
    this->setFullScissor();
    font->drawString((GolString*)a1, this, a3, a4, a5, a6, (GolRect*)a7, a8);
    this->setViewportScissor();
}

void N64RenderContext::drawCString(void* a1, GolFontBase* font, UNK a3, UNK a4, f32 a5, f32 a6, UNK a7, UNK a8) {
    this->setFullScissor();
    font->drawCString((u8*)a1, this, a3, a4, a5, a6, (GolRect*)a7, a8);
    this->setViewportScissor();
}

s32 N64RenderContext::needsSquareTextures() {
    return 1;
}

s32 N64RenderContext::needsPow2Textures() {
    return 0;
}

u32 N64RenderContext::getMaxTextureHeight(u32 bitDepth) {
    if (bitDepth < 8) {
        return 0x40;
    }
    return 0x20;
}

u32 N64RenderContext::getMinTextureHeight(u32) {
    return 4;
}

u32 N64RenderContext::getMaxTextureWidth(u32 bitDepth) {
    if (bitDepth < 8) {
        return 0x40;
    }
    return 0x20;
}

u32 N64RenderContext::getMinTextureWidth(u32) {
    return 4;
}

void N64RenderContext::disableZBuffer(UNK) {
    Gfx* gfx;
    if ((this->zbuffer.unk22 & 1) && this->dl[this->frame].reserve(&gfx, 45)) {
        Gfx* start = gfx;
        gSPClearGeometryMode(gfx++, G_ZBUFFER);
        this->flags &= ~0x20;
        this->unk130 |= 0x100;
        this->emitMaterial(&this->material, &gfx);
        this->dl[this->frame].commit(gfx - start);
    }
}

GolSurface* N64RenderContext::getSurface() {
    return this->surface;
}

void N64RenderContext::vfunc52() {
}

#ifdef NON_MATCHING
s32 N64RenderContext::restore() {  // differs: none; parked with emitMaterial for pal's literal order (tiers.csv)
    if (this->flags & 2) {
        this->zbuffer.allocate((s32)this->drawState, this->surface);
    }
    return 0;
}
#else
INCLUDE_ASM("src/main/n64_render_context", restore__16N64RenderContext);
#endif

void N64RenderContext::release() {
    this->waitIdle();
    if (this->flags & 2) {
        this->zbuffer.free();
    }
}

void N64RenderContext::setZBufferEnabled(s32 on) {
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
        this->emitMaterial(&this->material, &gfx);
        this->dl[this->frame].commit(gfx - start);
    }
}

void N64RenderContext_SetHeapId(s32 v) {
    gRenderContextHeapId = v;
}

void N64RenderContext::setClearColor(ColorRGBA* color) {
    this->unk200 = *color;
}

// Starts a frame (unless one is open): resets the display list and waits until at most one
// task is in flight, then sets up the frame (setupFrame).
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
    ctx->setupFrame(flags, target, camera, clearColor);
}

void N64RenderContext::beginScene(s32 flags) {
    ((N64Camera*)this->unk8)->prepare(this->frame);
    this->unk48 = this->unk8->frustum;
    if (this->unk154 & 1) {
        this->setupFrame(flags, this->surface, this->unk8, &this->unk200);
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
        this->setupFrame(flags, target, camera, color);
    }
}

void N64RenderContext::beginSceneOnTarget(s32 flags, GolSurface* target, GolCameraBase* camera, ColorRGBA* clearColor) {
    N64RenderContext_beginFrame(this, flags, target, camera, clearColor);
}

void N64RenderContext::waitForFreeTask() {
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

void N64RenderContext::disableDither() {
    Gfx* gfx;
    if (this->dl[this->frame].reserve(&gfx, 10)) {
        Gfx* start = gfx;
        gDPSetColorDither(gfx++, G_CD_DISABLE);
        this->dl[this->frame].commit(gfx - start);
    }
}

void N64RenderContext::enableDither() {
    Gfx* gfx;
    if (this->dl[this->frame].reserve(&gfx, 10)) {
        Gfx* start = gfx;
        gDPSetColorDither(gfx++, G_CD_BAYER);
        this->dl[this->frame].commit(gfx - start);
    }
}

void N64RenderContext::applyCameraFor(GolCameraBase* camera) {
    Gfx* gfx;
    if (!this->dl[this->frame].reserve(&gfx, 10)) {
        camera->update();
        this->unk48 = camera->frustum;
    } else {
        Gfx* start = gfx;
        this->emitCamera(&gfx, (N64Camera*)camera);
        this->dl[this->frame].commit(gfx - start);
    }
}

void N64RenderContext::applyCamera() {
    GolCameraBase* camera = this->unk8;
    Gfx* gfx;
    if (!this->dl[this->frame].reserve(&gfx, 10)) {
        camera->update();
        this->unk48 = camera->frustum;
    } else {
        Gfx* start = gfx;
        this->emitCamera(&gfx, (N64Camera*)camera);
        this->dl[this->frame].commit(gfx - start);
    }
}

void N64RenderContext::emitProjection(Mtx* m) {
    Gfx* gfx;
    if (this->dl[this->frame].reserve(&gfx, 10)) {
        Gfx* start = gfx;
        gSPMatrix(gfx++, OS_K0_TO_PHYSICAL(m), G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
        this->dl[this->frame].commit(gfx - start);
    }
}

void N64RenderContext::freeDisplayLists() {
    this->dl[1].clear();
    this->dl[0].clear();
}

void N64RenderContext::openDisplayLists() {
    this->dl[0].open((s32)this, gDisplayListSize);
    this->dl[1].open((s32)this, gDisplayListSize);
}

void N64RenderContext::close() {
    if (this->unk8 != NULL) {
        ((N64Camera*)this->unk8)->bindDevice(NULL);
        this->unk8 = NULL;
    }
    this->freeDisplayLists();
    this->material.func_8002EB00();
    this->destroyResources();
    this->reset();
}

void N64RenderContext::computeModelMatrix(GolModelEntity* entity, s32 idx) {
    Mat4f* m = &this->mtxF;
    entity->getLodMatrix(m, idx);
    m->m[3][0] = entity->translation.x;
    m->m[3][1] = entity->translation.y;
    m->m[3][2] = entity->translation.z;
}

void N64RenderContext::drawModelCulled(GolModelEntity* entity, GolWorldEntity_FrustumResult* result) {
    if (result->result != 0) {
        if (result->result == 2) {
            this->dl[this->frame].disableClipping();
        } else {
            this->dl[this->frame].enableClipping();
        }
        this->emitModel(entity, &this->dl[this->frame], result->pad);
    }
}

void N64RenderContext::drawModel(GolModelEntity* entity) {
    GolWorldEntity_FrustumResult result;
    entity->testFrustum(&this->unk48, &result);
    if (result.result != 0) {
        if (result.result == 2) {
            this->dl[this->frame].disableClipping();
        } else {
            this->dl[this->frame].enableClipping();
        }
        this->emitModel(entity, &this->dl[this->frame], result.pad);
    }
}

void N64RenderContext::setCamera(GolCameraBase* camera) {
    if (this->unk8 != NULL) {
        ((N64Camera*)this->unk8)->bindDevice(NULL);
    }
    this->unk8 = camera;
    ((N64Camera*)camera)->bindDevice(this);
}

GolCommonDrawState* N64RenderContext::getDrawState() {
    return this->drawState;
}

void N64RenderContext_SetDisplayListSize(s32 v) {
    gDisplayListSize = v;
}

N64RenderContext::~N64RenderContext() {
    this->close();
}

#ifdef NON_MATCHING
N64RenderContext::N64RenderContext() {  // differs: none; parked with emitMaterial for pal's literal order (tiers.csv)
    this->reset();
}
#else
INCLUDE_RODATA("src/main/n64_render_context", D_80003018);

INCLUDE_RODATA("src/main/n64_render_context", sRenderModeTable);

INCLUDE_ASM("src/main/n64_render_context", __16N64RenderContext);
#endif

void N64RenderContext::func_800376D4(s32 v) {
    this->unk13C = v;
}

void N64RenderContext::setAlphaRef(s32 v) {
    this->unk140 = v;
}

void N64RenderContext::setBlendParam(s32 v) {
    this->unk148 = v;
}

void N64RenderContext::setBlendMode(s32 v) {
    this->unk144 = v;
}

s32 N64RenderContext::func_800376F4() {
    return this->unk13C;
}

s32 N64RenderContext::getAlphaRef() {
    return this->unk140;
}

s32 N64RenderContext::getBlendParam() {
    return this->unk148;
}

s32 N64RenderContext::getBlendMode() {
    return this->unk144;
}

void N64RenderContext::setStateFlags(u32 v) {
    this->unk130 = v;
}

u32 N64RenderContext::getStateFlags() {
    return this->unk130;
}

void N64RenderContext::setCurrentTexture(GolSurface* v) {
    this->unk14C = v;
}

GolSurface* N64RenderContext::getCurrentTexture() {
    return this->unk14C;
}

void N64RenderContext::setCallbackVertexBase(s32 v) {
    this->unkCC8.unk10 = v;
}

N64DisplayList* N64RenderContext::getDisplayList() {
    return &this->dl[this->frame];
}

s32 N64RenderContext::getFrame() {
    return this->frame;
}

void N64RenderContext::setFrustum(FrustumData* frustum) {
    this->unk48 = *frustum;
}

Mtx* N64RenderContext::allocProjMtx() {
    if (++this->unkCA0 >= 32) {
        this->unkCA0 = 0;
    }
    return &this->unk3A0[this->unkCA0];
}

Vp* N64RenderContext::allocViewport() {
    if (++this->unkCA4 >= 16) {
        this->unkCA4 = 0;
    }
    return &this->unkBA0[this->unkCA4];
}

// func_80037824 is the compiler's local copy of Unk_80003018's implicit destructor.
#ifndef NON_MATCHING
INCLUDE_ASM("src/main/n64_render_context", func_80037824);
#endif
