#include "common.h"
#include "types/scene/n64_skeleton.h"
#include "ultra_gu.h"
#include "PR/os.h"
#include "PR/ucode.h"
#include "types/render/gol_render_device.h"
#include "types/render/draw_state.h"
#include "types/gol_bsp_model_entity.h"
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

// Built -O3 (Makefile O3_SRCS): the functions small enough to inline are deferred to the end of the
// TU and emitted in reverse order of definition; the others come out in place. So the source order
// of the small ones is the reverse of the ROM's.

// The heap of the surface formats.
s32 gRenderContextHeapId = -1;
s32 gPreNmiThreadStarted = 0;
// Cleared once a reset is pending: no more tasks are submitted.
s32 gGfxSubmitEnabled = 1;
// The capacity of a display list, in commands.
u32 gDisplayListSize;
Mtx gOrthoMtx;

// The RSP task's stack, command fifo and yield buffer.
static u64 sRspDramStack[0x400 / 8] ALIGNED(16);
static u64 sRspFifoBuffer[0x20000 / 8] ALIGNED(16);
static u64 sRspYieldBuffer[0xC00 / 8] ALIGNED(16);
// The pre-NMI thread and the queue its messages come on.
static OSMesgQueue sPreNmiMsgQueue;
static OSMesg sPreNmiMsgBuf[16];
static OSThread sPreNmiThread;
static u64 sPreNmiThreadStack[0x400 / 8];
static OSScClient sPreNmiScClient;

// The material table an entity draws part `part` with in place of the model's own.
static inline GolModelMaterialTable* ModelEntity_override(GolModelEntity* entity, s32 part) {
    return entity->overrideModels[part];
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

// The number of a skeleton's nodes.
static inline s32 Skeleton_count(N64Skeleton* skeleton) {
    return skeleton->count;
}

// A node's origin in the world.
static inline void Transform_worldPosition(GolTransform* node, Vec3f* out) {
    out->x = node->world.m[3][0];
    out->y = node->world.m[3][1];
    out->z = node->world.m[3][2];
}

// A model's scale.
static inline f32 Model_scale(GolModelBase* model) {
    return model->scale;
}

// An entity's scale times that of the model it draws for part `part`.
static inline f32 ModelEntity_scale(GolModelEntity* entity, s32 part) {
    return entity->scale * Model_scale(entity->models[part]);
}

// The type of a model's vertex array.
static inline u32 Model_vertexType(GolModelBase* model) {
    return model->positions->type;
}

// Whether a model's vertex array is lit (types 2 and 3: the arrays with normals).
static inline s32 N64RenderContext_isLit(GolModelBase* model) {
    return Model_vertexType(model) == 2 || Model_vertexType(model) == 3;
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

// The surface's size as unsigned words.
static inline u32 Surface_width(GolSurface* s) {
    return s->width;
}

static inline u32 Surface_height(GolSurface* s) {
    return s->height;
}

// The material flags each part of the render state depends on (emitMaterial).
#define SHADE_FLAGS (MATERIAL_FLAT | MATERIAL_SMOOTH)
#define FILTER_FLAGS (MATERIAL_BILINEAR | MATERIAL_POINT)
#define COMBINE_FLAGS                                                                               \
    (MATERIAL_TEXTURED | MATERIAL_DECAL | MATERIAL_MODULATE | MATERIAL_ALPHA_TEST | MATERIAL_BLEND)
#define RENDERMODE_FLAGS                                                                            \
    (MATERIAL_ALPHA_TEST | MATERIAL_NO_ALPHA_TEST | MATERIAL_BLEND | MATERIAL_NO_BLEND |            \
     MATERIAL_FOG | MATERIAL_NO_FOG)

// The bits of an index into sRenderModeTable.
#define RENDERMODE_ALPHA_TEST 0x1
#define RENDERMODE_BLEND 0x2
#define RENDERMODE_FOG 0x4
#define RENDERMODE_ZBUFFER 0x8
#define RENDERMODE_ANTI_ALIAS 0x10
#define RENDERMODE_ADDITIVE 0x20

// Render modes the SDK has no name for: the alpha-tested edges with a z-buffer or blended, and a
// translucent mode `rm` with the fog alpha for the pixel's (RM_FOG) or added to the frame (RM_ADDITIVE).
#define RM_ZB_TEX_EDGE (G_RM_TEX_EDGE | Z_CMP | Z_UPD)
#define RM_XLU_TEX_EDGE                                                                             \
    (AA_EN | IM_RD | CVG_X_ALPHA | ALPHA_CVG_SEL | FORCE_BL |                                       \
     GBL_c1(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA))
#define RM_ZB_XLU_TEX_EDGE                                                                          \
    (Z_CMP | IM_RD | CLR_ON_CVG | CVG_DST_FULL | ZMODE_XLU | CVG_X_ALPHA | ALPHA_CVG_SEL |          \
     FORCE_BL | GBL_c1(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA))
#define RM_FOG(rm) ((rm) | GBL_c1(G_BL_CLR_IN, G_BL_A_FOG, G_BL_CLR_IN, G_BL_1MA))
#define RM_ADDITIVE(rm) ((rm) | GBL_c1(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_IN, G_BL_1))

// The render modes emitMaterial picks from by index (othermode L words).
static const u32 sRenderModeTable[64] = {
    // aliased
    G_RM_OPA_SURF, G_RM_TEX_EDGE, G_RM_XLU_SURF, G_RM_TEX_EDGE,
    RM_FOG(G_RM_XLU_SURF), RM_FOG(RM_XLU_TEX_EDGE), RM_FOG(G_RM_XLU_SURF), RM_FOG(RM_XLU_TEX_EDGE),
    G_RM_ZB_OPA_SURF, RM_ZB_TEX_EDGE, G_RM_ZB_XLU_SURF, RM_ZB_TEX_EDGE,
    RM_FOG(G_RM_ZB_XLU_SURF), RM_FOG(RM_ZB_XLU_TEX_EDGE), RM_FOG(G_RM_ZB_XLU_SURF), RM_FOG(RM_ZB_XLU_TEX_EDGE),
    // anti-aliased
    G_RM_AA_OPA_SURF, G_RM_TEX_EDGE, G_RM_AA_XLU_SURF, G_RM_TEX_EDGE,
    RM_FOG(G_RM_AA_XLU_SURF), RM_FOG(RM_XLU_TEX_EDGE), RM_FOG(G_RM_AA_XLU_SURF), RM_FOG(RM_XLU_TEX_EDGE),
    G_RM_AA_ZB_OPA_SURF, RM_ZB_TEX_EDGE, G_RM_AA_ZB_XLU_SURF, RM_FOG(RM_ZB_XLU_TEX_EDGE),
    RM_FOG(G_RM_ZB_XLU_SURF), RM_FOG(RM_ZB_XLU_TEX_EDGE), RM_FOG(G_RM_ZB_XLU_SURF), RM_FOG(RM_ZB_XLU_TEX_EDGE),
    // aliased, additive
    G_RM_OPA_SURF, G_RM_TEX_EDGE, RM_ADDITIVE(G_RM_XLU_SURF), G_RM_TEX_EDGE,
    RM_FOG(RM_ADDITIVE(G_RM_XLU_SURF)), RM_FOG(RM_ADDITIVE(RM_XLU_TEX_EDGE)),
    RM_FOG(RM_ADDITIVE(G_RM_XLU_SURF)), RM_FOG(RM_ADDITIVE(RM_XLU_TEX_EDGE)),
    G_RM_ZB_OPA_SURF, RM_ZB_TEX_EDGE, RM_ADDITIVE(G_RM_ZB_XLU_SURF), RM_ZB_TEX_EDGE,
    RM_FOG(RM_ADDITIVE(G_RM_ZB_XLU_SURF)), RM_FOG(RM_ADDITIVE(RM_ZB_XLU_TEX_EDGE)),
    RM_FOG(RM_ADDITIVE(G_RM_ZB_XLU_SURF)), RM_FOG(RM_ADDITIVE(RM_ZB_XLU_TEX_EDGE)),
    // anti-aliased, additive
    G_RM_AA_OPA_SURF, G_RM_TEX_EDGE, RM_ADDITIVE(G_RM_AA_XLU_SURF), G_RM_TEX_EDGE,
    RM_FOG(RM_ADDITIVE(G_RM_AA_XLU_SURF)), RM_FOG(RM_ADDITIVE(RM_XLU_TEX_EDGE)),
    RM_FOG(RM_ADDITIVE(G_RM_AA_XLU_SURF)), RM_FOG(RM_ADDITIVE(RM_XLU_TEX_EDGE)),
    G_RM_AA_ZB_OPA_SURF, RM_ZB_TEX_EDGE, RM_ADDITIVE(G_RM_AA_ZB_XLU_SURF), RM_FOG(RM_ADDITIVE(RM_ZB_XLU_TEX_EDGE)),
    RM_FOG(RM_ADDITIVE(G_RM_ZB_XLU_SURF)), RM_FOG(RM_ADDITIVE(RM_ZB_XLU_TEX_EDGE)),
    RM_FOG(RM_ADDITIVE(G_RM_ZB_XLU_SURF)), RM_FOG(RM_ADDITIVE(RM_ZB_XLU_TEX_EDGE)),
};

// The surface's bit depth as an unsigned word (Surface_width/Surface_height are above).
static inline u32 Surface_depth(GolSurface* s) {
    return s->hdr.bitDepth;
}

void N64RenderContext::reset() {
    this->alphaOverrideOn = 0;
    this->stateFlags = 0;
    this->currentTexture = 0;
    this->fogAlpha = -1;
    this->fogAlphaOverride = -1;
    this->alphaFunc = 0;
    this->alphaRef = 0;
    this->srcBlend = 0;
    this->dstBlend = 0;
    this->frameFlags = 0;
    this->drawState = NULL;
    this->surface = NULL;
    memset(&this->vertexBatch, 0, sizeof(DrawCallback_Batch));
    memset(&this->drawBatch, 0, sizeof(DrawCallback_Batch));
    this->vertexBatch.ctx = this;
    this->vertexBatch.verts = this->callbackVerts;
    this->drawBatch.ctx = this;
    this->drawBatch.verts = this->callbackVerts;
    this->callback = NULL;
    this->skeleton = NULL;
    this->callbackVertexArray = NULL;
    this->callbackMtx = NULL;
    this->callbackOn = 0;
    this->flags = 0;
    this->tasksPending = 0;
    this->cmdQueue = NULL;
    this->frame = 0;
    this->modelScale = 1.0f;
    memset(this->mtx, 0, sizeof(this->mtx));
    memset(this->triangleVerts, 0, sizeof(this->triangleVerts));
    this->mtxCount = 0;
    this->projMtxIndex = 0;
    this->viewportIndex = 0;
    this->lightingOn = 0;
    this->numLightsSent = 0;
    this->lightsIndex = 0;
    memset(this->lightsPool, 0, sizeof(this->lightsPool));
    memset(&this->lightDirs, 0, sizeof(this->lightDirs));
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

Vp* N64RenderContext::allocViewport() {
    if (++this->viewportIndex >= 16) {
        this->viewportIndex = 0;
    }
    return &this->viewports[this->viewportIndex];
}

Mtx* N64RenderContext::allocProjMtx() {
    if (++this->projMtxIndex >= 32) {
        this->projMtxIndex = 0;
    }
    return &this->projMtxs[this->projMtxIndex];
}

void N64RenderContext::setFrustum(FrustumData* frustum) {
    this->frustum = *frustum;
}

s32 N64RenderContext::getFrame() {
    return this->frame;
}

N64DisplayList* N64RenderContext::getDisplayList() {
    return &this->dl[this->frame];
}

void N64RenderContext::setCallbackVertexBase(s32 v) {
    this->drawBatch.firstVert = v;
}

GolSurface* N64RenderContext::getCurrentTexture() {
    return this->currentTexture;
}

void N64RenderContext::setCurrentTexture(GolSurface* v) {
    this->currentTexture = v;
}

u32 N64RenderContext::getStateFlags() {
    return this->stateFlags;
}

void N64RenderContext::setStateFlags(u32 v) {
    this->stateFlags = v;
}

s32 N64RenderContext::getSrcBlend() {
    return this->srcBlend;
}

s32 N64RenderContext::getDstBlend() {
    return this->dstBlend;
}

s32 N64RenderContext::getAlphaRef() {
    return this->alphaRef;
}

s32 N64RenderContext::getAlphaFunc() {
    return this->alphaFunc;
}

void N64RenderContext::setSrcBlend(s32 v) {
    this->srcBlend = v;
}

void N64RenderContext::setDstBlend(s32 v) {
    this->dstBlend = v;
}

void N64RenderContext::setAlphaRef(s32 v) {
    this->alphaRef = v;
}

void N64RenderContext::setAlphaFunc(s32 v) {
    this->alphaFunc = v;
}

N64RenderContext::N64RenderContext() {
    this->reset();
}

N64RenderContext::~N64RenderContext() {
    this->close();
}

void N64RenderContext_SetDisplayListSize(s32 v) {
    gDisplayListSize = v;
}

GolCommonDrawState* N64RenderContext::getDrawState() {
    return this->drawState;
}

void N64RenderContext::setCamera(GolCameraBase* camera) {
    if (this->camera != NULL) {
        ((N64Camera*)this->camera)->bindDevice(NULL);
    }
    this->camera = camera;
    ((N64Camera*)camera)->bindDevice(this);
}

void N64RenderContext::drawModel(GolModelEntity* entity) {
    GolWorldEntity_FrustumResult result;
    entity->testFrustum(&this->frustum, &result);
    if (result.result != FRUSTUM_OUTSIDE) {
        if (result.result == FRUSTUM_INSIDE) {
            this->dl[this->frame].disableClipping();
        } else {
            this->dl[this->frame].enableClipping();
        }
        this->emitModel(entity, &this->dl[this->frame], result.lod);
    }
}

void N64RenderContext::drawModelCulled(GolModelEntity* entity, GolWorldEntity_FrustumResult* result) {
    if (result->result != FRUSTUM_OUTSIDE) {
        if (result->result == FRUSTUM_INSIDE) {
            this->dl[this->frame].disableClipping();
        } else {
            this->dl[this->frame].enableClipping();
        }
        this->emitModel(entity, &this->dl[this->frame], result->lod);
    }
}

void N64RenderContext::drawModelScrolled(GolModelEntity* entity, f32 f1, f32 f2) {
    GolWorldEntity_FrustumResult result;
    entity->testFrustum(&this->frustum, &result);
    if (result.result == FRUSTUM_OUTSIDE) {
        return;
    }
    if (result.result == FRUSTUM_INSIDE) {
        this->dl[this->frame].disableClipping();
    } else {
        this->dl[this->frame].enableClipping();
    }
    if (this->mtxCount >= 640) {
        this->mtxCount = 0;
    }
    Mtx* m = &this->mtx[this->mtxCount++];
    this->computeModelMatrix(entity, result.lod);
    N64RenderContext_mtxF2L(this, m);
    N64Model* model = (N64Model*)entity->models[result.lod];
    GolModelMaterialTable* override = ModelEntity_override(entity, result.lod);
    N64Skeleton* skeleton = (N64Skeleton*)entity->getSkeleton(result.lod);
    this->skeleton = skeleton;
    if (skeleton != NULL) {
        if (this->mtxCount + Skeleton_count(skeleton) > 640) {
            this->mtxCount = 0;
        }
        u32 first = this->mtxCount;
        this->mtxCount = first + Skeleton_count(this->skeleton);
        entity->poseSkeleton(result.lod);
        Mtx* bones = &this->mtx[first];
        ((N64Skeleton*)this->skeleton)->buildBoneMatrices(&this->mtxF, bones);
        model->buildSkinnedDisplayListScrolled(this, &this->dl[this->frame], m, bones, Skeleton_count(this->skeleton), override, f1, f2);
        return;
    }
    model->buildDisplayListScrolled(this, &this->dl[this->frame], m, override, f1, f2);
}

void N64RenderContext::computeModelMatrix(GolModelEntity* entity, s32 idx) {
    Mat4f* m = &this->mtxF;
    entity->getLodMatrix(m, idx);
    m->m[3][0] = entity->translation.x;
    m->m[3][1] = entity->translation.y;
    m->m[3][2] = entity->translation.z;
}

void N64RenderContext::emitModel(GolModelEntity* entity, N64DisplayList* dl, s32 idx) {
    GolCameraBase* camera = NULL;
    s32 lit;
    Mtx* proj;
    Vec3f pos;
    N64Model* model;
    N64Skeleton* skeleton;
    GolModelMaterialTable* override;
    Mtx* m;
    if (this->mtxCount >= 640) {
        this->mtxCount = 0;
    }
    lit = FALSE;
    m = &this->mtx[this->mtxCount++];
    model = (N64Model*)entity->models[idx];
    if (N64RenderContext_isLit(model) && (this->flags & RENDERDEV_LIGHTS)) {
        lit = TRUE;
    }
    if (lit) {
        entity->getMatrix4(&this->mtxF);
        entity->getPosition(&pos);
        camera = this->camera;
        this->mtxF.m[3][0] = pos.x;
        this->mtxF.m[3][1] = pos.y;
        this->mtxF.m[3][2] = pos.z;
        proj = this->allocProjMtx();
        ((N64Camera*)camera)->getScaledViewProjMtx(proj, ModelEntity_scale(entity, idx), (f32*)&pos);
        this->emitProjection(proj);
    } else {
        this->computeModelMatrix(entity, idx);
    }
    N64RenderContext_mtxF2L(this, m);
    if (this->lightingOn != lit) {
        if (lit) {
            this->enableLighting();
        } else {
            this->disableLighting();
            camera = this->camera;
            proj = this->allocProjMtx();
            N64RenderContext_guMtxF2L((N64Camera*)camera, proj);
            this->emitProjection(proj);
        }
    }
    override = ModelEntity_override(entity, idx);
    skeleton = (N64Skeleton*)entity->getSkeleton(idx);
    if (skeleton != NULL) {
        entity->poseSkeleton(idx);
        if (this->mtxCount + Skeleton_count(skeleton) > 640) {
            this->mtxCount = 0;
        }
        u32 first = this->mtxCount;
        Mtx* bones = &this->mtx[first];
        this->mtxCount = first + Skeleton_count(skeleton);
        if (lit) {
            f32 scale = ModelEntity_scale(entity, idx);
            skeleton->buildScaledBoneMatrices(&this->mtxF, bones, scale);
            if (this->mtxCount + Skeleton_count(skeleton) > 640) {
                this->mtxCount = 0;
            }
            u32 first2 = this->mtxCount;
            proj = &this->mtx[first2];
            Mtx* out = proj;
            this->mtxCount = first2 + Skeleton_count(skeleton);
            GolTransform* bone = skeleton->nodes;
            GolTransform* end = bone + Skeleton_count(skeleton);
            while (bone < end) {
                Transform_worldPosition(bone, &pos);
                ((N64Camera*)camera)->getScaledViewProjMtx(out, scale, (f32*)&pos);
                bone++;
                out++;
            }
            model->buildSkinnedDisplayListProj(this, dl, m, bones, proj, Skeleton_count(skeleton), override);
            return;
        }
        skeleton->buildBoneMatrices(&this->mtxF, bones);
        model->buildSkinnedDisplayList(this, dl, m, bones, Skeleton_count(skeleton), override);
        return;
    }
    model->buildDisplayList(this, dl, m, override);
}

void N64RenderContext::drawSortedModel(GolBspModelEntity* entity) {
    GolWorldEntity_FrustumResult result;
    BspTree_Leaf* lists[2];
    entity->testFrustum(&this->frustum, &result);
    if (result.result == FRUSTUM_OUTSIDE) {
        return;
    }
    BspTree* tree = entity->trees[result.lod];
    tree->cullFrustum(&this->frustum, &lists[0], &lists[1]);
    if (this->mtxCount >= 640) {
        this->mtxCount = 0;
    }
    Mtx* m = &this->mtx[this->mtxCount++];
    this->computeModelMatrix(entity, result.lod);
    N64RenderContext_mtxF2L(this, m);
    N64Model* model = (N64Model*)entity->models[result.lod];
    if (this->lightingOn != N64RenderContext_isLit(model)) {
        if (N64RenderContext_isLit(model)) {
            this->enableLighting();
        } else {
            this->disableLighting();
        }
    }
    if (model->maxDlSize == 0) {
        model->computeMaxDlSize(tree);
    }
    GolModelMaterialTable* override = ModelEntity_override(entity, result.lod);
    s32 back;
    BspTree_Leaf* head;
    BspTree_Leaf* node;
    s32 front = FALSE;
    if (this->flags & RENDERDEV_ZBUFFER_ON) {
        u32 hidden = this->flags & RENDERDEV_COLOR_KEY_BLEND;
        front = hidden == 0;
    }
    if (front) {
        head = lists[0];
        back = LEAF_NEXT;
    } else {
        head = lists[1];
        back = LEAF_PREV;
    }
    node = head;
    while (node != NULL) {
        if (node->clip == 0) {
            this->dl[this->frame].disableClipping();
        } else {
            this->dl[this->frame].enableClipping();
        }
        model->buildNodeDisplayList(this, &this->dl[this->frame], m, override, node);
        node = node->links[back];
    }
}

void N64RenderContext::drawBillboard(GolBillboard* billboard) {
    GolWorldEntity_FrustumResult result;
    Vec3f pos;
    Vec3f dir;
    billboard->testFrustum(&this->frustum, &result);
    if (result.result == FRUSTUM_OUTSIDE) {
        return;
    }
    if (this->mtxCount >= 640) {
        this->mtxCount = 0;
    }
    Mtx* m = &this->mtx[this->mtxCount++];
    this->camera->node->getForwardUp(&pos.x, &dir.x);
    dir.x = -dir.x;
    dir.y = -dir.y;
    dir.z = -dir.z;
    if (result.result == FRUSTUM_INSIDE) {
        this->dl[this->frame].disableClipping();
    } else {
        this->dl[this->frame].enableClipping();
    }
    ((N64Billboard*)billboard)->drawQuad(this, &this->dl[this->frame], &pos, &dir, m);
}

void N64RenderContext::close() {
    if (this->camera != NULL) {
        ((N64Camera*)this->camera)->bindDevice(NULL);
        this->camera = NULL;
    }
    this->freeDisplayLists();
    this->material.unload();
    this->destroyResources();
    this->reset();
}

void N64RenderContext::open(N64DrawState* drawState, N64FrameBuffer* surface, s32 useZBuffer, s32) {
    if (this->flags & RENDERDEV_OPEN) {
        this->close();
    }
    this->drawState = drawState;
    this->surface = surface;
    this->camera = NULL;
    this->tasksPending = 0;
    this->frame = 0;
    this->doneMsg.type = OS_SC_DONE_MSG;
    this->drawState->addDevice(this);
    osCreateMesgQueue(&this->doneQueue, this->doneMsgBuf, ARRAY_COUNT(this->doneMsgBuf));
    this->cmdQueue = osScGetCmdQ(&this->drawState->scheduler);
    this->openDisplayLists();
    if (useZBuffer) {
        this->zbuffer.allocate((s32)this->drawState, this->surface);
        this->flags |= RENDERDEV_ZBUFFER | RENDERDEV_ZBUFFER_ON;
    }
    s32 flags = this->flags;
    this->flags = flags | RENDERDEV_OPEN | RENDERDEV_COLOR_KEY_TEST;
    if (this->drawState->flags & DRAWSTATE_ANTI_ALIAS) {
        this->flags = flags | RENDERDEV_OPEN | RENDERDEV_ANTI_ALIAS | RENDERDEV_COLOR_KEY_TEST;
    }
    this->initFormats();
    this->material.load();
    if (gPreNmiThreadStarted == 0) {
        osCreateMesgQueue(&sPreNmiMsgQueue, sPreNmiMsgBuf, ARRAY_COUNT(sPreNmiMsgBuf));
        memset(&sPreNmiScClient, 0, sizeof(sPreNmiScClient));
        osCreateMesgQueue(&sPreNmiMsgQueue, sPreNmiMsgBuf, ARRAY_COUNT(sPreNmiMsgBuf));
        osScAddClient(&this->drawState->scheduler, &sPreNmiScClient, &sPreNmiMsgQueue);
        osCreateThread(&sPreNmiThread, 62, N64RenderContext_PreNmiThread, this,
                       sPreNmiThreadStack + ARRAY_COUNT(sPreNmiThreadStack), 41);
        osStartThread(&sPreNmiThread);
        gPreNmiThreadStarted = 1;
    }
}

void N64RenderContext::openDisplayLists() {
    this->dl[0].open((s32)this, gDisplayListSize);
    this->dl[1].open((s32)this, gDisplayListSize);
}

void N64RenderContext::freeDisplayLists() {
    this->dl[1].clear();
    this->dl[0].clear();
}

void N64RenderContext::emitProjection(Mtx* m) {
    Gfx* gfx;
    if (this->dl[this->frame].reserve(&gfx, 10)) {
        Gfx* start = gfx;
        gSPMatrix(gfx++, OS_K0_TO_PHYSICAL(m), G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
        this->dl[this->frame].commit(gfx - start);
    }
}

void N64RenderContext::emitCamera(Gfx** pgfx, N64Camera* camera) {
    Gfx* gfx = *pgfx;
    camera->update();
    this->frustum = camera->frustum;

    Vp* vp = this->allocViewport();
    *vp = camera->vp;
    gSPViewport(gfx++, OS_K0_TO_PHYSICAL(vp));

    Mtx* m = this->allocProjMtx();
    N64RenderContext_guMtxF2L(camera, m);
    gSPMatrix(gfx++, OS_K0_TO_PHYSICAL(m), G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPPerspNormalize(gfx++, camera->perspNorm);
    gDPPipeSync(gfx++);
    Viewport sc = camera->viewport;
    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, sc.left, sc.top, sc.right, sc.bottom);
    *pgfx = gfx;
}

void N64RenderContext::applyCamera() {
    GolCameraBase* camera = this->camera;
    Gfx* gfx;
    if (!this->dl[this->frame].reserve(&gfx, 10)) {
        camera->update();
        this->frustum = camera->frustum;
    } else {
        Gfx* start = gfx;
        this->emitCamera(&gfx, (N64Camera*)camera);
        this->dl[this->frame].commit(gfx - start);
    }
}

void N64RenderContext::applyCameraFor(GolCameraBase* camera) {
    Gfx* gfx;
    if (!this->dl[this->frame].reserve(&gfx, 10)) {
        camera->update();
        this->frustum = camera->frustum;
    } else {
        Gfx* start = gfx;
        this->emitCamera(&gfx, (N64Camera*)camera);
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

void N64RenderContext::disableDither() {
    Gfx* gfx;
    if (this->dl[this->frame].reserve(&gfx, 10)) {
        Gfx* start = gfx;
        gDPSetColorDither(gfx++, G_CD_DISABLE);
        this->dl[this->frame].commit(gfx - start);
    }
}

void N64RenderContext::vfunc54() {
    this->frameFlags &= ~FRAME_4;
}

void N64RenderContext::vfunc53() {
    this->frameFlags |= FRAME_4;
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

void N64RenderContext::setupFrame(s32 flags, GolSurface* target, GolCameraBase* camera, ColorRGBA* clearColor) {
    Gfx* gfx;
    u8* addr;
    s32 pitch;
    if (!this->dl[this->frame].reserve(&gfx, 96)) {
        return;
    }
    Gfx* start = gfx;
    N64ZBuffer* zbuffer = &this->zbuffer;

    // Point the depth image at the z-buffer and clear it.
    if (zbuffer->surfaceFlags & SURFACE_ALLOCATED) {
        zbuffer->GolSurface::lock(&addr, &pitch, LOCK_READ | LOCK_WRITE);
        gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 0, 0, Surface_width(zbuffer), Surface_height(zbuffer));
        gDPSetDepthImage(gfx++, OS_K0_TO_PHYSICAL(addr));
        gDPPipeSync(gfx++);
        if (flags & (SCENE_CLEAR | SCENE_CLEAR_ZBUFFER)) {
            gDPSetRenderMode(gfx++, G_RM_OPA_SURF, G_RM_NOOP2);
            gDPSetCycleType(gfx++, G_CYC_FILL);
            gDPSetColorImage(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_16b, zbuffer->width, OS_K0_TO_PHYSICAL(addr));
            gDPSetFillColor(gfx++, GPACK_ZDZ(G_MAXFBZ, 0) << 16 | GPACK_ZDZ(G_MAXFBZ, 0));
            gDPFillRectangle(gfx++, 0, 0, zbuffer->width - 1, zbuffer->height - 1);
            gDPPipeSync(gfx++);
        }
        zbuffer->GolSurface::unlock();
    }

    // Draw into the target, cleared to clearColor on SCENE_CLEAR.
    target->lock(&addr, &pitch, LOCK_READ | LOCK_WRITE);
    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 0, 0, Surface_width(target), Surface_height(target));
    if (target->hdr.bitDepth == 16) {
        gDPSetColorImage(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_16b, target->width, OS_K0_TO_PHYSICAL(addr));
    } else {
        gDPSetColorImage(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_32b, target->width, OS_K0_TO_PHYSICAL(addr));
    }
    gDPPipeSync(gfx++);
    if (flags & SCENE_CLEAR) {
        gDPSetRenderMode(gfx++, G_RM_OPA_SURF, G_RM_NOOP2);
        gDPSetCycleType(gfx++, G_CYC_FILL);
        gDPSetFillColor(gfx++, GPACK_RGBA5551(clearColor->r, clearColor->g, clearColor->b, clearColor->a) << 16 |
                                   GPACK_RGBA5551(clearColor->r, clearColor->g, clearColor->b, clearColor->a));
        gDPFillRectangle(gfx++, 0, 0, target->width - 1, target->height - 1);
    }
    target->unlock();

    // RSP state.
    gSPSegment(gfx++, 0, 0);
    gSPClearGeometryMode(gfx++, G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                                    G_TEXTURE_GEN_LINEAR | G_LOD);
    if (this->zbuffer.surfaceFlags & SURFACE_ALLOCATED) {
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
    this->stateFlags = MATERIAL_DEFAULT;
    this->srcBlend = 0;
    this->dstBlend = 0;
    this->currentTexture = 0;
    this->fogAlpha = -1;
    this->alphaOverrideOn = 0;
    this->lightingOn = 0;
    this->numLightsSent = 0;
    if (this->drawState->flags & DRAWSTATE_ANTI_ALIAS) {
        if (this->zbuffer.surfaceFlags & SURFACE_ALLOCATED) {
            gDPSetRenderMode(gfx++, G_RM_AA_ZB_OPA_SURF, G_RM_NOOP2);
        } else {
            gDPSetRenderMode(gfx++, G_RM_AA_OPA_SURF, G_RM_NOOP2);
        }
    } else if (this->zbuffer.surfaceFlags & SURFACE_ALLOCATED) {
        gDPSetRenderMode(gfx++, G_RM_ZB_OPA_SURF, G_RM_NOOP2);
    } else {
        gDPSetRenderMode(gfx++, G_RM_OPA_SURF, G_RM_NOOP2);
    }
    gDPSetCombineKey(gfx++, G_CK_NONE);
    gDPSetAlphaCompare(gfx++, G_AC_NONE);
    gDPPipeSync(gfx++);
    this->dl[this->frame].commit(gfx - start);
}

// Starts a frame (unless one is open): resets the display list and waits until at most one
// task is in flight, then sets up the frame (setupFrame).
void N64RenderContext::beginSceneOnTarget(s32 flags, GolSurface* target, GolCameraBase* camera, ColorRGBA* clearColor) {
    if (!(this->frameFlags & FRAME_OPEN)) {
        (this->frame + this->dl)->count = 0;
        this->frameFlags = FRAME_OPEN;
        if (flags & SCENE_2) {
            this->frameFlags = FRAME_OPEN | FRAME_2 | FRAME_4;
        }
        this->waitForFreeTask();
    }
    this->setupFrame(flags, target, camera, clearColor);
}

void N64RenderContext::beginScene(s32 flags) {
    ((N64Camera*)this->camera)->prepare(this->frame);
    this->frustum = this->camera->frustum;
    if (this->frameFlags & FRAME_OPEN) {
        this->setupFrame(flags, this->surface, this->camera, &this->clearColor);
    } else {
        this->beginSceneOnTarget(flags, this->surface, this->camera, &this->clearColor);
    }
}

void N64RenderContext::setClearColor(ColorRGBA* color) {
    this->clearColor = *color;
}

void N64RenderContext_SetHeapId(s32 v) {
    gRenderContextHeapId = v;
}

void N64RenderContext::endScene() {
    u8* framebuffer;
    s32 pitch;
    if (!(this->frameFlags & FRAME_OPEN)) {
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
    this->task[this->frame].list.t.dram_stack = sRspDramStack;
    this->task[this->frame].list.t.dram_stack_size = SP_DRAM_STACK_SIZE8;
    Gfx* buf = (this->frame + this->dl)->buffer;
    this->task[this->frame].list.t.data_ptr = (u64*)buf;
    u32 n = (this->frame + this->dl)->count;
    this->task[this->frame].list.t.data_size = n * sizeof(Gfx);
    this->task[this->frame].list.t.output_buff = sRspFifoBuffer;
    this->task[this->frame].list.t.output_buff_size = sRspFifoBuffer + ARRAY_COUNT(sRspFifoBuffer);
    this->task[this->frame].list.t.yield_data_ptr = sRspYieldBuffer;
    this->task[this->frame].list.t.yield_data_size = OS_YIELD_DATA_SIZE;
    this->task[this->frame].next = NULL;
    this->task[this->frame].flags = OS_SC_NEEDS_RSP | OS_SC_NEEDS_RDP | OS_SC_LAST_TASK | OS_SC_SWAPBUFFER;
    this->surface->lock(&framebuffer, &pitch, LOCK_READ | LOCK_WRITE);
    this->task[this->frame].framebuffer = framebuffer;
    this->surface->unlock();
    this->task[this->frame].msgQ = &this->doneQueue;
    this->task[this->frame].msg = &this->doneMsg;
    if (gGfxSubmitEnabled != 0) {
        osSendMesg(this->cmdQueue, &this->task[this->frame], OS_MESG_BLOCK);
    } else {
        this->waitIdle();
        N64FrameBuffer* front = (N64FrameBuffer*)this->drawState->surface;
        while (TRUE) {
            front->fillBuffers(0);
        }
    }
    this->frame = (this->frame + 1) & 1;
    this->tasksPending++;
    this->frameFlags &= ~(FRAME_OPEN | FRAME_2 | FRAME_4);
    if (this->frameFlags & FRAME_WAIT_IDLE) {
        this->frameFlags &= ~FRAME_WAIT_IDLE;
        this->waitIdle();
    }
}

void N64RenderContext::initFormats() {
    this->formatCount = 9;
    Heap_PushId(gRenderContextHeapId);
    this->formats = new GolSurfaceFormat[this->formatCount];
    Heap_PopId();
    if (this->formats == NULL) {
        __assert("", NULL, 0, NULL);
    }
    // I4
    this->formats[0].maskRed = 0;
    this->formats[0].maskGreen = 0;
    this->formats[0].maskBlue = 0;
    this->formats[0].maskAlpha = 0;
    this->formats[0].maskIntensity = 0xF;
    this->formats[0].paletteMask = 0;
    this->formats[0].bitDepth = 4;
    // I8
    this->formats[1].maskRed = 0;
    this->formats[1].maskGreen = 0;
    this->formats[1].maskBlue = 0;
    this->formats[1].maskAlpha = 0;
    this->formats[1].maskIntensity = 0xFF;
    this->formats[1].paletteMask = 0;
    this->formats[1].bitDepth = 8;
    // IA4
    this->formats[2].maskRed = 0;
    this->formats[2].maskGreen = 0;
    this->formats[2].maskBlue = 0;
    this->formats[2].maskAlpha = 1;
    this->formats[2].maskIntensity = 0xE;
    this->formats[2].paletteMask = 0;
    this->formats[2].bitDepth = 4;
    // IA8
    this->formats[3].maskRed = 0;
    this->formats[3].maskGreen = 0;
    this->formats[3].maskBlue = 0;
    this->formats[3].maskAlpha = 0xF;
    this->formats[3].maskIntensity = 0xF0;
    this->formats[3].paletteMask = 0;
    this->formats[3].bitDepth = 8;
    // IA16
    this->formats[4].maskRed = 0;
    this->formats[4].maskGreen = 0;
    this->formats[4].maskBlue = 0;
    this->formats[4].maskAlpha = 0xFF;
    this->formats[4].maskIntensity = 0xFF00;
    this->formats[4].paletteMask = 0;
    this->formats[4].bitDepth = 16;
    // RGBA16 (5551)
    this->formats[5].maskRed = RGBA16_RED;
    this->formats[5].maskGreen = RGBA16_GREEN;
    this->formats[5].maskBlue = RGBA16_BLUE;
    this->formats[5].maskAlpha = RGBA16_ALPHA;
    this->formats[5].maskIntensity = 0;
    this->formats[5].paletteMask = 0;
    this->formats[5].bitDepth = 16;
    // RGBA32
    this->formats[6].maskRed = 0xFF000000;
    this->formats[6].maskGreen = 0xFF0000;
    this->formats[6].maskBlue = 0xFF00;
    this->formats[6].maskAlpha = 0xFF;
    this->formats[6].maskIntensity = 0;
    this->formats[6].paletteMask = 0;
    this->formats[6].bitDepth = 32;
    // CI4
    this->formats[7].maskRed = 0;
    this->formats[7].maskGreen = 0;
    this->formats[7].maskBlue = 0;
    this->formats[7].maskAlpha = 0;
    this->formats[7].maskIntensity = 0;
    this->formats[7].paletteMask = 0xF;
    this->formats[7].bitDepth = 4;
    // CI8
    this->formats[8].maskRed = 0;
    this->formats[8].maskGreen = 0;
    this->formats[8].maskBlue = 0;
    this->formats[8].maskAlpha = 0;
    this->formats[8].maskIntensity = 0;
    this->formats[8].paletteMask = 0xFF;
    this->formats[8].bitDepth = 8;
}

void N64RenderContext::setZBufferEnabled(s32 on) {
    Gfx* gfx;
    if ((this->zbuffer.surfaceFlags & SURFACE_ALLOCATED) && this->getDisplayList()->reserve(&gfx, 45)) {
        Gfx* start = gfx;
        if (on) {
            gSPSetGeometryMode(gfx++, G_ZBUFFER);
            this->flags |= RENDERDEV_ZBUFFER_ON;
        } else {
            gSPClearGeometryMode(gfx++, G_ZBUFFER);
            this->flags &= ~RENDERDEV_ZBUFFER_ON;
        }
        this->stateFlags |= MATERIAL_BLEND;
        this->emitMaterial(&this->material, &gfx);
        this->getDisplayList()->commit(gfx - start);
    }
}

void N64RenderContext::release() {
    this->waitIdle();
    if (this->flags & RENDERDEV_ZBUFFER) {
        this->zbuffer.free();
    }
}

s32 N64RenderContext::restore() {
    if (this->flags & RENDERDEV_ZBUFFER) {
        this->zbuffer.allocate((s32)this->drawState, this->surface);
    }
    return 0;
}

void N64RenderContext::vfunc52() {
}

GolSurface* N64RenderContext::getSurface() {
    return this->surface;
}

void N64RenderContext::enableZBuffer() {
    this->setZBufferEnabled(TRUE);
}

void N64RenderContext::disableZBuffer(UNK) {
    this->setZBufferEnabled(FALSE);
}

u32 N64RenderContext::getMinTextureWidth(u32) {
    return 4;
}

u32 N64RenderContext::getMaxTextureWidth(u32 bitDepth) {
    if (bitDepth < 8) {
        return 64;
    }
    return 32;
}

u32 N64RenderContext::getMinTextureHeight(u32) {
    return 4;
}

u32 N64RenderContext::getMaxTextureHeight(u32 bitDepth) {
    if (bitDepth < 8) {
        return 64;
    }
    return 32;
}

s32 N64RenderContext::needsPow2Textures() {
    return 0;
}

s32 N64RenderContext::needsSquareTextures() {
    return 1;
}

void N64RenderContext::drawCString(void* a1, GolFontBase* font, UNK a3, UNK a4, f32 a5, f32 a6, UNK a7, UNK a8) {
    this->setFullScissor();
    font->drawCString((u8*)a1, this, a3, a4, a5, a6, (GolRect*)a7, a8);
    this->setViewportScissor();
}

void N64RenderContext::drawString(void* a1, GolFontBase* font, UNK a3, UNK a4, f32 a5, f32 a6, UNK a7, UNK a8) {
    this->setFullScissor();
    font->drawString((GolString*)a1, this, a3, a4, a5, a6, (GolRect*)a7, a8);
    this->setViewportScissor();
}

void N64RenderContext::drawStringFitted(void* a1, GolFontBase* font, UNK a3, UNK a4, f32 a5, f32 a6, UNK a7, UNK a8) {
    this->setFullScissor();
    font->drawInBox((GolString*)a1, this, a3, a4, a5, a6, (GolRect*)a7, a8);
    this->setViewportScissor();
}

void N64RenderContext::drawImageRegionClipped(void* src, f32 a2, GolRect* a3, GolRect* a4, GolRect* a5) {
    this->setFullScissor();
    N64TiledSurface_DrawRegion(src, this, &this->dl[this->frame], a2, a3, a4, a5);
    this->setViewportScissor();
}

void N64RenderContext::drawImageClipped(void* src, f32 a2, GolRect* a3, GolRect* a4) {
    this->setFullScissor();
    N64TiledSurface_Draw(src, this, &this->dl[this->frame], a2, a3, a4);
    this->setViewportScissor();
}

void N64RenderContext::drawImageRegion(void* src, f32 a2, s32 x, s32 y, s32 w, s32 h, s32 x2, s32 y2, s32 w2, s32 h2) {
    GolRect r1;
    GolRect r2;
    this->setFullScissor();
    r1.left = x;
    r1.top = y;
    r1.right = x + w;
    r1.bottom = y + h;
    r2.left = x2;
    r2.top = y2;
    r2.right = x2 + w2;
    r2.bottom = y2 + h2;
    N64TiledSurface_DrawRegion(src, this, &this->dl[this->frame], a2, &r1, &r2, NULL);
    this->setViewportScissor();
}

void N64RenderContext::drawImage(void* src, f32 a2, s32 x, s32 y, s32 w, s32 h) {
    GolRect rect;
    this->setFullScissor();
    rect.left = x;
    rect.top = y;
    rect.right = x + w;
    rect.bottom = y + h;
    N64TiledSurface_Draw(src, this, &this->dl[this->frame], a2, &rect, NULL);
    this->setViewportScissor();
}

void N64RenderContext::vfunc33() {
}

void N64RenderContext::waitIdle() {
    OSMesg msg;
    if (this->frameFlags & FRAME_OPEN) {
        this->frameFlags |= FRAME_WAIT_IDLE;
        return;
    }
    while (this->tasksPending != 0) {
        do {
            osRecvMesg(&this->doneQueue, &msg, OS_MESG_BLOCK);
        } while (msg != &this->doneMsg);
        this->tasksPending--;
    }
}

// Draws one screen-space triangle with the material's texture (this->material when NULL): forces
// the ortho matrix, loads three vertices and overwrites their screen position, depth, texture
// coordinates and colour.
void N64RenderContext::drawScreenTriangle(ScreenVertex* v0, ScreenVertex* v1, ScreenVertex* v2, GolMaterial* material, s32) {
    Gfx* start;
    Gfx* gfx;
    this->setFullScissor();
    N64DisplayList* dl = this->getDisplayList();
    if (!dl->reserve(&start, 70)) {
        start = NULL;
        gfx = NULL;
        this->setViewportScissor();
    } else {
        gfx = start;
        gSPForceMatrix(gfx++, OS_K0_TO_PHYSICAL(&gOrthoMtx));
        gSPVertex(gfx++, this->triangleVerts, 3, 0);
        GolMaterial* mat = material;
        if (mat == NULL) {
            mat = &this->material;
        }
        this->emitMaterial(mat, &gfx);
        u32 xy;
        u32 hi;
        u32 lo;
        u32 st;
        u32 rgba;
        s32 sScale = 0x10000;
        s32 tScale = 0x10000;
        GolSurface* tex = mat->texture;
        if (tex != NULL) {
            sScale = tex->width << 9;
            tScale = tex->height << 9;
        }
        xy = (s32)(v0->x * 4.0f);
        lo = (s32)(v0->y * 4.0f);
        xy = (xy << 16) | lo;
        gSPModifyVertex(gfx++, 0, G_MWO_POINT_XYSCREEN, xy);
        gSPModifyVertex(gfx++, 0, G_MWO_POINT_ZSCREEN, 5000);
        st = (u32)((s16)(v0->s * 128.0f * 32.0f) * sScale) >> 16;
        lo = (u32)((s16)(v0->t * 128.0f * 32.0f) * tScale) >> 16;
        st = (st << 16) | lo;
        gSPModifyVertex(gfx++, 0, G_MWO_POINT_ST, st);
        rgba = (v0->color.r << 24) | (v0->color.g << 16) | (v0->color.b << 8) | v0->color.a;
        gSPModifyVertex(gfx++, 0, G_MWO_POINT_RGBA, rgba);
        xy = (s32)(v1->x * 4.0f);
        lo = (s32)(v1->y * 4.0f);
        xy = (xy << 16) | lo;
        gSPModifyVertex(gfx++, 1, G_MWO_POINT_XYSCREEN, xy);
        gSPModifyVertex(gfx++, 1, G_MWO_POINT_ZSCREEN, 5000);
        st = (u32)((s16)(v1->s * 128.0f * 32.0f) * sScale) >> 16;
        lo = (u32)((s16)(v1->t * 128.0f * 32.0f) * tScale) >> 16;
        st = (st << 16) | lo;
        gSPModifyVertex(gfx++, 1, G_MWO_POINT_ST, st);
        rgba = (v1->color.r << 24) | (v1->color.g << 16) | (v1->color.b << 8) | v1->color.a;
        gSPModifyVertex(gfx++, 1, G_MWO_POINT_RGBA, rgba);
        xy = (s32)(v2->x * 4.0f);
        lo = (s32)(v2->y * 4.0f);
        xy = (xy << 16) | lo;
        gSPModifyVertex(gfx++, 2, G_MWO_POINT_XYSCREEN, xy);
        gSPModifyVertex(gfx++, 2, G_MWO_POINT_ZSCREEN, 5000);
        st = (u32)((s16)(v2->s * 128.0f * 32.0f) * sScale) >> 16;
        lo = (u32)((s16)(v2->t * 128.0f * 32.0f) * tScale) >> 16;
        st = (st << 16) | lo;
        gSPModifyVertex(gfx++, 2, G_MWO_POINT_ST, st);
        rgba = (v2->color.r << 24) | (v2->color.g << 16) | (v2->color.b << 8) | v2->color.a;
        gSPModifyVertex(gfx++, 2, G_MWO_POINT_RGBA, rgba);
        gSP1Triangle(gfx++, 1, 0, 2, 0);
        dl->commit(gfx - start);
        this->setViewportScissor();
    }
}

// Appends to *pgfx the load of tex into texture memory as tile 0, in the RDP format its pixel
// format gives: colour-indexed (4 or 8 bit), intensity-alpha (4/8/16 bit) or intensity (4/8 bit),
// otherwise RGBA (16 or 32 bit). Clamped in s and t.
void N64RenderContext::emitTextureLoad(Gfx** pgfx, GolSurface* tex) {
    u8* addr;
    s32 pitch;
    Gfx* gfx = *pgfx;
    tex->lock(&addr, &pitch, LOCK_READ | LOCK_WRITE);
    if (tex->hdr.paletteMask != 0) {
        if (tex->hdr.bitDepth == 4) {
            gDPLoadTextureBlock_4b(gfx++, addr, G_IM_FMT_CI, Surface_width(tex), Surface_height(tex), 0, G_TX_CLAMP, G_TX_CLAMP,
                                   G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        } else {
            gDPLoadTextureBlock(gfx++, addr, G_IM_FMT_CI, G_IM_SIZ_8b, Surface_width(tex), Surface_height(tex), 0, G_TX_CLAMP,
                                G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        }
    } else if (tex->hdr.maskIntensity != 0) {
        if (tex->hdr.maskAlpha != 0) {
            switch (Surface_depth(tex)) {
                case 4:
                    gDPLoadTextureBlock_4b(gfx++, addr, G_IM_FMT_IA, Surface_width(tex), Surface_height(tex), 0, G_TX_CLAMP,
                                           G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                    break;
                case 8:
                    gDPLoadTextureBlock(gfx++, addr, G_IM_FMT_IA, G_IM_SIZ_8b, Surface_width(tex), Surface_height(tex), 0,
                                        G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                    break;
                case 16:
                    gDPLoadTextureBlock(gfx++, addr, G_IM_FMT_IA, G_IM_SIZ_16b, Surface_width(tex), Surface_height(tex), 0,
                                        G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                    break;
            }
        } else if (tex->hdr.bitDepth == 4) {
            gDPLoadTextureBlock_4b(gfx++, addr, G_IM_FMT_I, Surface_width(tex), Surface_height(tex), 0, G_TX_CLAMP, G_TX_CLAMP,
                                   G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        } else {
            gDPLoadTextureBlock(gfx++, addr, G_IM_FMT_I, G_IM_SIZ_8b, Surface_width(tex), Surface_height(tex), 0, G_TX_CLAMP,
                                G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        }
    } else if (tex->hdr.bitDepth == 16) {
        gDPLoadTextureBlock(gfx++, addr, G_IM_FMT_RGBA, G_IM_SIZ_16b, Surface_width(tex), Surface_height(tex), 0, G_TX_CLAMP,
                            G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    } else {
        gDPLoadTextureBlock(gfx++, addr, G_IM_FMT_RGBA, G_IM_SIZ_32b, Surface_width(tex), Surface_height(tex), 0, G_TX_CLAMP,
                            G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    }
    tex->unlock();
    *pgfx = gfx;
}

// An entity's matrix with its translation written over the last row.
static inline void ModelEntity_getMatrix(GolModelEntity* entity, Mat4f* m) {
    entity->getMatrix4(m);
    m->m[3][0] = entity->translation.x;
    m->m[3][1] = entity->translation.y;
    m->m[3][2] = entity->translation.z;
}

void N64RenderContext::drawModelTransformed(GolModelEntity* entity, DrawCallback* cb, s32 idx) {
    GolWorldEntity_FrustumResult result;
    if (idx == -1) {
        entity->testFrustum(&this->frustum, &result);
        if (result.result == FRUSTUM_OUTSIDE) {
            return;
        }
    } else {
        result.lod = idx;
    }
    if (this->callbackOn != 0) {
        cb->begin(this, entity, result.lod);
    }
    N64Model* model = (N64Model*)entity->models[result.lod];
    this->lightingOn = N64RenderContext_isLit(model);
    if (this->lightingOn) {
        ModelEntity_getMatrix(entity, &this->mtxF);
        this->modelScale = entity->scale * entity->models[0]->scale;
    } else {
        this->computeModelMatrix(entity, result.lod);
    }
    Mat4f* m = &this->mtxF;
    this->callbackMtx = m;
    GdbVertexArray* vertices = model->vertices;
    this->callback = cb;
    this->vertexBatch.entity = entity;
    this->drawBatch.entity = entity;
    this->callbackVertexArray = vertices;
    GolModelMaterialTable* override = ModelEntity_override(entity, result.lod);
    this->skeleton = (N64Skeleton*)entity->getSkeleton(result.lod);
    if (this->skeleton != NULL) {
        entity->poseSkeleton(result.lod);
        this->skeleton->pose(m);
    }
    model->drawTransformed(this, override);
    if (this->callbackOn != 0) {
        cb->end(this, entity, result.lod);
    }
    this->callback = NULL;
    this->callbackOn = 0;
}

void N64RenderContext::drawModelWithCallback(GolModelEntity* entity, DrawCallback* cb, s32 idx) {
    this->callbackOn = 1;
    this->drawModelTransformed(entity, cb, idx);
}

void N64RenderContext::transformVertices(s32 first, u32 start, s32 count) {
    DrawCallback_Vertex* v = &this->callbackVerts[first];
    u32 i = start;
    u32 end = start + count;
    Vec3f p;
    Vec3f n;
    if (this->lightingOn != 0) {
        while (i < end) {
            this->callbackVertexArray->getPosition(i, &p);
            v->pos.x = p.x * this->callbackMtx->m[0][0] * this->modelScale;
            v->pos.y = p.x * this->callbackMtx->m[0][1] * this->modelScale;
            v->pos.z = p.x * this->callbackMtx->m[0][2] * this->modelScale;
            v->pos.x += p.y * this->callbackMtx->m[1][0] * this->modelScale;
            v->pos.y += p.y * this->callbackMtx->m[1][1] * this->modelScale;
            v->pos.z += p.y * this->callbackMtx->m[1][2] * this->modelScale;
            v->pos.x += p.z * this->callbackMtx->m[2][0] * this->modelScale;
            v->pos.y += p.z * this->callbackMtx->m[2][1] * this->modelScale;
            v->pos.z += p.z * this->callbackMtx->m[2][2] * this->modelScale;
            v->pos.x += this->callbackMtx->m[3][0];
            v->pos.y += this->callbackMtx->m[3][1];
            v->pos.z += this->callbackMtx->m[3][2];
            this->callbackVertexArray->getNormal(i, &n);
            v->normal.x = n.x * this->callbackMtx->m[0][0];
            v->normal.y = n.x * this->callbackMtx->m[0][1];
            v->normal.z = n.x * this->callbackMtx->m[0][2];
            v->normal.x += n.y * this->callbackMtx->m[1][0];
            v->normal.y += n.y * this->callbackMtx->m[1][1];
            v->normal.z += n.y * this->callbackMtx->m[1][2];
            v->normal.x += n.z * this->callbackMtx->m[2][0];
            v->normal.y += n.z * this->callbackMtx->m[2][1];
            v->normal.z += n.z * this->callbackMtx->m[2][2];
            this->callbackVertexArray->getTexCoord(i, (Vec3f*)v->uv);
            v++;
            i++;
        }
    } else {
        while (i < end) {
            this->callbackVertexArray->getPosition(i, &p);
            v->pos.x = p.x * this->callbackMtx->m[0][0];
            v->pos.y = p.x * this->callbackMtx->m[0][1];
            v->pos.z = p.x * this->callbackMtx->m[0][2];
            v->pos.x += p.y * this->callbackMtx->m[1][0];
            v->pos.y += p.y * this->callbackMtx->m[1][1];
            v->pos.z += p.y * this->callbackMtx->m[1][2];
            v->pos.x += p.z * this->callbackMtx->m[2][0];
            v->pos.y += p.z * this->callbackMtx->m[2][1];
            v->pos.z += p.z * this->callbackMtx->m[2][2];
            v->pos.x += this->callbackMtx->m[3][0];
            v->pos.y += this->callbackMtx->m[3][1];
            v->pos.z += this->callbackMtx->m[3][2];
            this->callbackVertexArray->getColor(i, (u8*)&v->normal);
            this->callbackVertexArray->getTexCoord(i, (Vec3f*)v->uv);
            v++;
            i++;
        }
    }
    this->vertexBatch.firstVert = first;
    this->vertexBatch.start = start;
    this->vertexBatch.count = count;
    if (this->callbackOn != 0) {
        this->callback->onVertices(&this->vertexBatch);
    }
}

void N64RenderContext::setCallbackMaterial(GolMaterial* material) {
    this->vertexBatch.material = material;
    this->drawBatch.material = material;
}

void N64RenderContext::setBoneMatrix(s32 bone) {
    this->callbackMtx = &this->skeleton->getTransform(bone)->world;
}

void N64RenderContext::runCallbackDraw(s32 a, s32 b) {
    this->drawBatch.start = a;
    this->drawBatch.count = b;
    if (this->callbackOn != 0) {
        this->callback->onDraw(&this->drawBatch);
    }
}

void N64RenderContext::setAlphaOverride(s32 a, s32 b) {
    this->fogAlphaOverride = a;
    this->alphaOverrideOn = 1;
}

void N64RenderContext::clearAlphaOverride() {
    this->alphaOverrideOn = 0;
}

void N64RenderContext::setViewportScissor() {
    Viewport vp = this->camera->viewport;
    s32 full = FALSE;
    Gfx* gfx;
    if (vp.left == 0 && vp.top == 0 && vp.right == this->surface->width) {
        full = vp.bottom == this->surface->height;
    }
    if (!full && this->dl[this->frame].reserve(&gfx, 10)) {
        Gfx* start = gfx;
        gDPSetScissor(gfx++, G_SC_NON_INTERLACE, vp.left, vp.top, vp.right, vp.bottom);
        this->dl[this->frame].commit(gfx - start);
    }
}

void N64RenderContext::setFullScissor() {
    Viewport vp = this->camera->viewport;
    s32 full = FALSE;
    Gfx* gfx;
    if (vp.left == 0 && vp.top == 0 && vp.right == this->surface->width) {
        full = vp.bottom == this->surface->height;
    }
    if (!full && this->dl[this->frame].reserve(&gfx, 10)) {
        Gfx* start = gfx;
        gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 0, 0, Surface_width(this->surface), Surface_height(this->surface));
        this->dl[this->frame].commit(gfx - start);
    }
}

void N64RenderContext::setAmbientLight(ColorRGBA* color) {
    GolRenderDevice::setAmbientLight(color);
    this->ambientColor = *color;
}

void N64RenderContext::addLight(DirectionalLight* light) {
    if (this->lightCount < 3) {
        *(this->lightCount + this->lightColors) = *(ColorRGBA*)&light->color;
        Vec3f dir = light->dir;
        vec3_normalize(&dir, &dir);
        f32 v = dir.x * 128.0f;
        this->lightDirs.l[this->lightCount].l.dir[0] = (v < 127.0f) ? -(s32)v : -127;
        v = dir.y * 128.0f;
        this->lightDirs.l[this->lightCount].l.dir[1] = (v < 127.0f) ? -(s32)v : -127;
        v = dir.z * 128.0f;
        this->lightDirs.l[this->lightCount].l.dir[2] = (v < 127.0f) ? -(s32)v : -127;
        this->numLightsSent = 0;
        this->flags |= RENDERDEV_LIGHTS;
        this->lights[this->lightCount++] = light;
    }
}

void N64RenderContext::emitLights(GolMaterial* material, Gfx** pgfx) {
    if (this->lightsIndex >= 128) {
        this->lightsIndex = 0;
    }
    Lights3* lights = &this->lightsPool[this->lightsIndex++];
    Color4 color = material->ambient;
    u8 v;
    v = (u32)(color.c[0] * this->ambientColor.r) >> 8;
    lights->a.l.col[0] = v;
    lights->a.l.colc[0] = v;
    v = (u32)(color.c[1] * this->ambientColor.g) >> 8;
    lights->a.l.col[1] = v;
    lights->a.l.colc[1] = v;
    v = (u32)(color.c[2] * this->ambientColor.b) >> 8;
    lights->a.l.col[2] = v;
    lights->a.l.colc[2] = v;
    color = material->diffuse;
    Light* light = &lights->l[0];
    for (u32 i = 0; i < this->lightCount; i++) {
        v = (u32)(color.c[0] * this->lightColors[i].r) >> 8;
        light->l.col[0] = v;
        light->l.colc[0] = v;
        v = (u32)(color.c[1] * this->lightColors[i].g) >> 8;
        light->l.col[1] = v;
        light->l.colc[1] = v;
        v = (u32)(color.c[2] * this->lightColors[i].b) >> 8;
        light->l.col[2] = v;
        light->l.colc[2] = v;
        light->l.dir[0] = this->lightDirs.l[i].l.dir[0];
        light->l.dir[1] = this->lightDirs.l[i].l.dir[1];
        light->l.dir[2] = this->lightDirs.l[i].l.dir[2];
    }
    Gfx* gfx = *pgfx;
    if (this->numLightsSent != 0) {
        switch (this->lightCount) {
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
        switch (this->lightCount) {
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
        this->numLightsSent = 1;
    }
    *pgfx = gfx;
}

void N64RenderContext::emitMaterial(GolMaterial* material, Gfx** pgfx) {
    if (this->lightingOn != 0) {
        this->emitLights(material, pgfx);
    }
    Gfx* gfx = *pgfx;
    u32 flags = material->flags;
    s32 synced = FALSE;
    if (this->alphaOverrideOn != 0) {
        flags |= MATERIAL_NO_BLEND | MATERIAL_FOG;
        flags &= ~(MATERIAL_BLEND | MATERIAL_NO_FOG);
        if (this->fogAlpha != this->fogAlphaOverride) {
            gDPPipeSync(gfx++);
            synced = TRUE;
            this->fogAlpha = this->fogAlphaOverride;
            gDPSetFogColor(gfx++, 0, 0, 0, this->fogAlpha);
        }
    } else if (flags & MATERIAL_FOG) {
        if (this->fogAlpha != material->dstBlend) {
            gDPPipeSync(gfx++);
            synced = TRUE;
            this->fogAlpha = material->dstBlend;
            gDPSetFogColor(gfx++, 0, 0, 0, this->fogAlpha);
        }
    } else if (flags & MATERIAL_BLEND) {
        s32 changed = this->srcBlend != material->srcBlend && this->dstBlend != material->dstBlend;
        if (changed) {
            this->stateFlags |= MATERIAL_NO_BLEND;
        }
    }

    if (flags != this->stateFlags) {
        if (!synced) {
            gDPPipeSync(gfx++);
            synced = TRUE;
        }
        if ((flags & FILTER_FLAGS) != (this->stateFlags & FILTER_FLAGS)) {
            if (flags & MATERIAL_POINT) {
                gDPSetTextureFilter(gfx++, G_TF_POINT);
            } else {
                gDPSetTextureFilter(gfx++, G_TF_BILERP);
            }
        }
        if ((flags & SHADE_FLAGS) != (this->stateFlags & SHADE_FLAGS)) {
            if (flags & MATERIAL_SMOOTH) {
                gSPSetGeometryMode(gfx++, G_SHADING_SMOOTH);
            } else {
                gSPClearGeometryMode(gfx++, G_SHADING_SMOOTH);
            }
        }
        if (!(flags & MATERIAL_TEXTURED)) {
            if (this->stateFlags & MATERIAL_TEXTURED) {
                gSPTexture(gfx++, 0, 0, 0, G_TX_RENDERTILE, G_OFF);
                this->currentTexture = 0;
                gDPSetCombineMode(gfx++, G_CC_SHADE, G_CC_SHADE);
            }
        } else if ((flags & COMBINE_FLAGS) != (this->stateFlags & COMBINE_FLAGS)) {
            if (flags & MATERIAL_DECAL) {
                if (flags & (MATERIAL_ALPHA_TEST | MATERIAL_BLEND)) {
                    gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
                } else {
                    gDPSetCombineMode(gfx++, G_CC_DECALRGB, G_CC_DECALRGB);
                }
            } else if (flags & (MATERIAL_ALPHA_TEST | MATERIAL_BLEND)) {
                gDPSetCombineMode(gfx++, G_CC_MODULATERGBA, G_CC_MODULATERGBA);
            } else {
                gDPSetCombineMode(gfx++, G_CC_MODULATERGB, G_CC_MODULATERGB);
            }
        }
        if ((flags & RENDERMODE_FLAGS) != (this->stateFlags & RENDERMODE_FLAGS)) {
            u32 mode = ((u32)this->flags >> 2) & RENDERMODE_ANTI_ALIAS;
            if (this->flags & RENDERDEV_ZBUFFER_ON) {
                mode |= RENDERMODE_ZBUFFER;
            }
            if (flags & MATERIAL_FOG) {
                mode |= RENDERMODE_FOG;
            } else {
                this->fogAlpha = -1;
            }
            if (flags & MATERIAL_BLEND) {
                u8 blend = material->srcBlend;
                s32 additive = FALSE;
                if (blend == BLEND_SRC_ALPHA) {
                    additive = material->dstBlend == BLEND_ONE;
                }
                if (additive) {
                    mode |= RENDERMODE_ADDITIVE;
                }
                this->srcBlend = blend;
                mode |= RENDERMODE_BLEND;
                this->dstBlend = material->dstBlend;
            }
            if (flags & MATERIAL_ALPHA_TEST) {
                gDPSetAlphaCompare(gfx++, G_AC_THRESHOLD);
                mode |= RENDERMODE_ALPHA_TEST;
                gDPSetBlendColor(gfx++, 0, 0, 0, material->alphaRef);
                this->alphaRef = material->alphaRef;
            } else if (this->stateFlags & MATERIAL_ALPHA_TEST) {
                gDPSetAlphaCompare(gfx++, G_AC_NONE);
            }
            gSPSetOtherMode(gfx++, G_SETOTHERMODE_L, G_MDSFT_RENDERMODE, 29, sRenderModeTable[mode]);
        }
        this->stateFlags = flags;
    }

    s32 newTexture = FALSE;
    if (material->texture != NULL) {
        newTexture = this->currentTexture != material->texture;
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
        tex->lock(&addr, &pitch, LOCK_READ | LOCK_WRITE);
        u32 masks = 0;
        u32 n;
        for (n = tex->width; !(n & 1); n >>= 1) {
            masks++;
        }
        u32 maskt = 0;
        for (n = tex->height; !(n & 1); n >>= 1) {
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
        } else if (tex->hdr.maskIntensity != 0) {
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
        this->currentTexture = tex;
    }
    *pgfx = gfx;
}

void N64RenderContext::enableLighting() {
    Gfx* gfx;
    if (this->dl[this->frame].reserve(&gfx, 20)) {
        Gfx* start = gfx;
        this->lightingOn = 1;
        this->numLightsSent = 0;
        gSPSetGeometryMode(gfx++, G_LIGHTING);
        this->dl[this->frame].commit(gfx - start);
    }
}

void N64RenderContext::disableLighting() {
    Gfx* gfx;
    if (this->dl[this->frame].reserve(&gfx, 20)) {
        Gfx* start = gfx;
        this->lightingOn = 0;
        this->numLightsSent = 0;
        gSPClearGeometryMode(gfx++, G_LIGHTING);
        this->dl[this->frame].commit(gfx - start);
    }
}

// Waits for the scheduler's pre-NMI message, then stops task submission and file reads.
void N64RenderContext_PreNmiThread(void*) {
    OSScMsg* msg;
    while (TRUE) {
        osRecvMesg(&sPreNmiMsgQueue, (OSMesg*)&msg, OS_MESG_BLOCK);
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
