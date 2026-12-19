#ifndef RENDER_GOL_RENDER_DEVICE_H
#define RENDER_GOL_RENDER_DEVICE_H

#include "common.h"
#include "types/gol_surface_format.h"
#include "types/gol_name_table.h"
#include "types/vector.h"
#include "types/gol_camera_base.h"
#include "types/gol_transform_base.h"
#include "types/gol_world_entity.h"
#include "types/gol_surface.h"
#include "types/surface/color.h"
#include "types/n64_display_list.h"
#include "types/n64_z_buffer.h"
#include "types/gol_material.h"
#include "types/gdb_vertex_array.h"
#include "types/camera/gol_transform.h"
extern "C" {
#include "PR/sched.h"
}

class N64DrawState;
class N64FrameBuffer;
class GolSurface;
class GolCommonDrawState;
class N64RenderContext;
class N64Camera;
struct GolModelEntity;
struct GolBillboard;
struct GolFontBase;
struct GolBspModelEntity;
struct ScreenVertex;
class DrawCallback;
class N64Skeleton;

class GolTextureSet;
struct GolMaterialDatabase;
class GolFontTable;
struct TiledSurface;
struct GolTexture;
class GolRenderDevice;

// The seg2 base (vtable _vt.16GolImageDatabase, gol_image_database) of a set of tiled textures (N64TiledSurfaceSet), on
// GolRenderDevice's tiledSets list: a name table with the device and a link. Only partly modelled.
struct GolTiledSurfaceSet : GolNameTable {
    /* 0x0C */ GolRenderDevice* device;
    /* 0x10 */ GolTiledSurfaceSet* next;

    virtual void allocSurfaces() = 0;
    virtual UNK release() = 0;
    virtual UNK restore() = 0;
    virtual UNK setup() = 0;
    virtual void load(GolRenderDevice* device, const char* path, s32 binary) = 0;
};

// What GolModelEntity::testFrustum fills in for GolRenderDevice::drawModelEnvMapped/vfunc42: the frustum result
// (in view, model index), then the entity's two direction vectors.
struct GolWorldEntity_FrustumDirs : GolWorldEntity_FrustumResult {
    /* 0x08 */ Vec3f vec_a;
    /* 0x14 */ f32 pad14;
    /* 0x18 */ Vec3f vec_b;
};

// A light GolRenderDevice::addLight adds (unk120): its colour and direction.
struct DirectionalLight {
    /* 0x00 */ ColorRGBA color;
    /* 0x04 */ Vec3f dir;
};

class GolRenderDevice {
  public:
    /* 0x000 */ s32 flags;
    /* 0x004 */ u16 unk4;
    /* 0x006 */ u16 unk6;
    /* 0x008 */ GolCameraBase* unk8;
    /* 0x00C */ s32 unkC;
    /* 0x010 */ s32 unk10;
    /* 0x014 */ s32 unk14;
    /* 0x018 */ s32 unk18;
    /* 0x01C */ s32 unk1C;
    /* 0x020 */ s32 unk20;
    /* 0x024 */ s32 unk24;
    /* 0x028 */ s32 unk28;
    /* 0x02C */ u32 unk2C;
    /* 0x030 */ GolSurfaceFormat* unk30;
    // the resource lists: each entry is a name table linked by `next`
    /* 0x034 */ GolTextureSet* textureSets;
    /* 0x038 */ GolMaterialDatabase* materialSets;
    /* 0x03C */ GolTiledSurfaceSet* tiledSets;
    /* 0x040 */ GolFontTable* fontSets;
    /* 0x044 */ GolRenderDevice* next; // in its draw state's list (GolCommonDrawState::unk18)
    /* 0x048 */ FrustumData unk48;
    /* 0x114 */ s32 unk114;
    /* 0x118 */ u32 unk118;
    /* 0x11C */ ColorRGBA* unk11C;
    /* 0x120 */ DirectionalLight* unk120[3];
    /* vtable at 0x12C */

    GolRenderDevice();
    virtual s32 restore();
    virtual void release();
    virtual ~GolRenderDevice();
    virtual void findFormat(struct GolSurfaceFormat* req, struct GolSurfaceFormat* out, s32 flag);
    virtual GolCommonDrawState* getDrawState() = 0;
    virtual GolSurface* getSurface() = 0;
    virtual void close() = 0;
    virtual void setClearColor(ColorRGBA* color) = 0;
    virtual void setCamera(GolCameraBase* camera) = 0;
    virtual void detachCamera();
    virtual void clearLights();
    virtual void setAmbientLight(ColorRGBA* color);
    virtual void addLight(DirectionalLight* light);
    virtual void vfunc14() asm("func_800263A0");
    virtual void vfunc15() asm("func_80026398");
    virtual void vfunc16() asm("func_80026388");
    virtual void vfunc17() asm("func_80026380");
    virtual void vfunc18() asm("func_8002636C");
    virtual void vfunc19() asm("func_80026354");
    virtual s32 vfunc20() asm("func_8002634C");
    virtual void vfunc21() asm("func_80026344");
    virtual void beginSceneOn(UNK, s32 flags);
    virtual void beginScene(s32 flags) = 0;
    virtual void applyCamera() = 0;
    virtual void vfunc25() asm("func_800263B8");
    virtual void drawCString(void* a1, GolFontBase* font, UNK a3, UNK a4, f32 a5, f32 a6, UNK a7, UNK a8) = 0;
    virtual void drawString(void* a1, GolFontBase* font, UNK a3, UNK a4, f32 a5, f32 a6, UNK a7, UNK a8) = 0;
    virtual void drawStringFitted(void* a1, GolFontBase* font, UNK a3, UNK a4, f32 a5, f32 a6, UNK a7, UNK a8) = 0;
    virtual void drawImageRegionClipped(void* src, f32 a2, GolRect* a3, GolRect* a4, GolRect* a5) = 0;
    virtual void drawImageClipped(void* src, f32 a2, GolRect* a3, GolRect* a4) = 0;
    virtual void drawImageRegion(void* src, f32 a2, s32 x, s32 y, s32 w, s32 h, s32 x2, s32 y2, s32 w2, s32 h2) = 0;
    virtual void drawImage(void* src, f32 a2, s32 x, s32 y, s32 w, s32 h) = 0;
    virtual void vfunc33() = 0;
    virtual void drawScreenTriangle(ScreenVertex* v0, ScreenVertex* v1, ScreenVertex* v2, GolMaterial* material,
                                    s32 arg4 = 0) = 0; // both callers pass 0; N64RenderContext ignores it
    virtual void drawModel(GolModelEntity* entity) = 0;
    virtual void drawSortedModel(GolBspModelEntity* entity) = 0;
    virtual void drawModelTransformed(GolModelEntity* entity, DrawCallback* cb, s32 idx);
    virtual void vfunc38() asm("func_800264DC");
    virtual void drawModelWithCallback(GolModelEntity* entity, DrawCallback* cb, s32 idx);
    virtual void vfunc40() asm("func_800264CC");
    virtual void drawModelEnvMapped(GolModelEntity* entity);
    virtual void drawModelEnvMappedAxes(GolModelEntity* entity, Vec3f* arg2, Vec3f* arg3, Vec3f* arg4);
    virtual void drawModelScrolled(GolModelEntity* entity, f32 f1, f32 f2);
    virtual void drawModelCulled(GolModelEntity* entity, GolWorldEntity_FrustumResult* result) = 0;
    virtual void drawBillboard(GolBillboard* billboard) = 0;
    virtual void setAlphaOverride(s32 a, s32 b);
    virtual void clearAlphaOverride();
    virtual void vfunc48(const char* src) asm("func_80026450");
    virtual void vfunc49() asm("func_80026438");
    virtual void vfunc50() asm("func_800263B0");
    virtual void vfunc51() asm("func_800263A8");
    virtual void vfunc52() = 0;
    virtual void vfunc53() = 0;
    virtual void vfunc54() = 0;
    virtual void enableDither() = 0;
    virtual void disableDither() = 0;
    virtual void enableZBuffer() = 0;
    virtual void disableZBuffer(UNK arg) = 0;
    virtual void vfunc59(s32 arg) asm("func_80026390");
    virtual void endScene() = 0;
    virtual void waitIdle();
    virtual u32 getMinTextureWidth(u32 bitDepth) = 0;
    virtual u32 getMaxTextureWidth(u32 bitDepth) = 0;
    virtual u32 getMinTextureHeight(u32 bitDepth) = 0;
    virtual u32 getMaxTextureHeight(u32 bitDepth) = 0;
    virtual s32 needsPow2Textures() = 0;
    virtual s32 needsSquareTextures() = 0;
    virtual s32 vfunc68() asm("func_800264F4");

    // non-virtual members
    void destroyResources();
    GolMaterial* findMaterial(const char* name); // the material named `name` in the device's material sets
    void removeMaterialSet(GolMaterialDatabase* node);   // unlinks a material set
    void addMaterialSet(GolMaterialDatabase* node);   // links a material set
    GolTexture* findTexture(const char* name);  // the texture named `name`
    void removeTextureSet(GolTextureSet* node);
    void addTextureSet(GolTextureSet* node);
    TiledSurface* findTiledSurface(const char* name);  // the tiled texture named `name`
    void removeTiledSet(GolTiledSurfaceSet* node);
    void addTiledSet(GolTiledSurfaceSet* node);
    GolFontBase* findFont(const char* name);  // the font named `name`
    void removeFontSet(GolFontTable* node);
    void addFontSet(GolFontTable* node);
    s32 func_8002692C() asm("func_8002692C");
    s32 func_8002693C() asm("func_8002693C");
    s32 func_8002694C() asm("func_8002694C");
    s32 func_8002695C() asm("func_8002695C");
    s32 hasLights();
    u16 getAlphaOverride();
    u16 getAlphaOverrideMode();
    s32 hasAlphaOverride();
    void getCameraPosition(f32* vec);
    void getCameraNearFrustum(FrustumNearData* dst);
    FrustumData* getFrustum();
    DirectionalLight* getLight(s32 i);
    s32 getLightCount();
    ColorRGBA* getAmbientLight();
    GolCameraBase* getCamera();
    void getCameraFrustum(FrustumData* dst);
    s32 func_80026AB8() asm("func_80026AB8");
    s32 func_80026AC4() asm("func_80026AC4");
    s32 usesAlphaColorKey();
    s32 func_80026ADC() asm("func_80026ADC");
    s32 func_80026AE8() asm("func_80026AE8");
    s32 func_80026AF4() asm("func_80026AF4");
    s32 isAntiAliased();
    s32 isZBufferEnabled();
    s32 hasZBuffer();
    s32 isOpen();
    GolRenderDevice* getNext();
    void setNext(GolRenderDevice* v);
};

// A node of the lists cullFrustum sorts an GolBspModelEntity's tree into (front to back, back to
// front); unk1A clear means the node lies inside the view volume.
struct SortedTreeNode {
    /* 0x00 */ u32 first;  // the node's run of the model's command list (N64Model::buildNodeDisplayList)
    /* 0x04 */ u32 count;
    /* 0x08 */ u8 pad8[0x4];
    /* 0x0C */ SortedTreeNode* next[2];
    /* 0x14 */ u8 pad14[0x6];
    /* 0x1A */ u16 unk1A;
};

// A vertex N64RenderContext::transformVertices transforms for a vfunc37 callback (unkCE4).
struct DrawCallback_Vertex {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ f32 uv[2];
    /* 0x14 */ Vec3f normal;
};

// What N64RenderContext hands a vfunc37 callback (unkCAC: vertices, unkCC8: a draw).
struct DrawCallback_Batch {
    /* 0x00 */ N64RenderContext* ctx;
    /* 0x04 */ GolModelEntity* entity;
    /* 0x08 */ GolMaterial* material;  // the current material (setCallbackMaterial)
    /* 0x0C */ DrawCallback_Vertex* verts;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
};

// The callback N64RenderContext::drawModelTransformed runs around an entity's draw (unkCA8).
class DrawCallback {
  public:
    /* 0x00 */ // vptr

    virtual void begin(N64RenderContext* ctx, GolModelEntity* entity, s32 idx) = 0;
    virtual void end(N64RenderContext* ctx, GolModelEntity* entity, s32 idx) = 0;
    virtual void onVertices(DrawCallback_Batch* batch) = 0;
    virtual void onDraw(DrawCallback_Batch* batch) = 0;
};

// A vertex of N64RenderContext::drawScreenTriangle's triangle.
struct ScreenVertex {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 s;
    /* 0x10 */ f32 t;
    /* 0x14 */ ColorRGBA color;
};

// GolMaterial subclass the render context embeds (unk378); its vtable and implicit destructor are
// local copies in n64_render_context (D_80003018, func_80037824).
class Unk_80003018 : public GolMaterial {
  public:
    void func_8002EB00() asm("func_8002EB00");
    void func_8002EB08() asm("func_8002EB08");
};

// The message the scheduler sends back when one of N64RenderContext's tasks is done (OSScMsg with
// a word-sized type).
struct N64RenderContext_Msg {
    /* 0x00 */ s32 type;
    /* 0x04 */ u8 pad4[0x1C];
};

// The N64 render device: a GolRenderDevice that builds F3DEX2 display lists (two, swapped each
// frame) and submits them to the scheduler as graphics tasks.
class N64RenderContext : public GolRenderDevice {
  public:
    /* 0x0130 */ u32 unk130;
    /* 0x0134 */ s32 unk134;
    /* 0x0138 */ s32 unk138;
    /* 0x013C */ s32 unk13C;
    /* 0x0140 */ s32 unk140;
    /* 0x0144 */ s32 unk144;
    /* 0x0148 */ s32 unk148;
    /* 0x014C */ GolSurface* unk14C; // the texture loaded last
    /* 0x0150 */ s32 unk150;
    /* 0x0154 */ u32 unk154;
    /* 0x0158 */ N64DrawState* drawState;
    /* 0x015C */ N64RenderContext_Msg doneMsg;
    /* 0x017C */ u32 tasksPending;
    /* 0x0180 */ OSMesgQueue doneQueue;
    /* 0x0198 */ OSMesgQueue* cmdQueue;
    /* 0x019C */ OSMesg doneMsgBuf[8];
    /* 0x01BC */ Mat4f mtxF;
    /* 0x01FC */ u32 mtxCount;
    /* 0x0200 */ ColorRGBA unk200;
    /* 0x0204 */ N64DisplayList dl[2];
    /* 0x0234 */ s32 pad234;
    /* 0x0238 */ OSScTask task[2];
    /* 0x0308 */ s32 frame;
    /* 0x030C */ N64FrameBuffer* surface;
    /* 0x0310 */ N64ZBuffer zbuffer;
    /* 0x0344 */ s32 unk344;
    /* 0x0348 */ u8 unk348[0x30];
    /* 0x0378 */ Unk_80003018 material;
    /* 0x039C */ s32 pad39C;
    /* 0x03A0 */ Mtx unk3A0[32];
    /* 0x0BA0 */ Vp unkBA0[16];
    /* 0x0CA0 */ u32 unkCA0;
    /* 0x0CA4 */ u32 unkCA4;
    /* 0x0CA8 */ DrawCallback* unkCA8;
    /* 0x0CAC */ DrawCallback_Batch unkCAC;
    /* 0x0CC8 */ DrawCallback_Batch unkCC8;
    /* 0x0CE4 */ DrawCallback_Vertex unkCE4[32];
    /* 0x10E4 */ N64Skeleton* unk10E4;
    /* 0x10E8 */ GdbVertexArray* unk10E8;
    /* 0x10EC */ Mat4f* unk10EC;
    /* 0x10F0 */ s32 unk10F0;
    /* 0x10F4 */ f32 unk10F4;
    /* 0x10F8 */ s32 unk10F8;
    /* 0x10FC */ s32 unk10FC;
    /* 0x1100 */ Lights3 unk1100;
    /* 0x1138 */ u32 unk1138;
    /* 0x113C */ s32 pad113C;
    /* 0x1140 */ Lights3 unk1140[128];
    /* 0x2D40 */ ColorRGBA unk2D40;
    /* 0x2D44 */ ColorRGBA unk2D44[3];
    /* 0x2D50 */ Mtx mtx[640];

    N64RenderContext();
    s32 restore();
    void release();
    ~N64RenderContext(); // _._16N64RenderContext
    GolCommonDrawState* getDrawState();
    GolSurface* getSurface();
    void close();
    void setClearColor(ColorRGBA* color);
    void setCamera(GolCameraBase* camera);
    void setAmbientLight(ColorRGBA* color);
    void addLight(DirectionalLight* light);
    void beginScene(s32 flags);
    void applyCamera();
    void drawCString(void* a1, GolFontBase* font, UNK a3, UNK a4, f32 a5, f32 a6, UNK a7, UNK a8);
    void drawString(void* a1, GolFontBase* font, UNK a3, UNK a4, f32 a5, f32 a6, UNK a7, UNK a8);
    void drawStringFitted(void* a1, GolFontBase* font, UNK a3, UNK a4, f32 a5, f32 a6, UNK a7, UNK a8);
    void drawImageRegionClipped(void* src, f32 a2, GolRect* a3, GolRect* a4, GolRect* a5);
    void drawImageClipped(void* src, f32 a2, GolRect* a3, GolRect* a4);
    void drawImageRegion(void* src, f32 a2, s32 x, s32 y, s32 w, s32 h, s32 x2, s32 y2, s32 w2, s32 h2);
    void drawImage(void* src, f32 a2, s32 x, s32 y, s32 w, s32 h);
    void vfunc33() asm("func_80036418");
    void drawScreenTriangle(ScreenVertex* v0, ScreenVertex* v1, ScreenVertex* v2, GolMaterial* material, s32 arg4)
        asm("drawScreenTriangle__16N64RenderContextP12ScreenVertexN21P11GolMaterial");
    void drawModel(GolModelEntity* entity);
    void drawSortedModel(GolBspModelEntity* entity);
    void drawModelTransformed(GolModelEntity* entity, DrawCallback* cb, s32 idx);
    void drawModelWithCallback(GolModelEntity* entity, DrawCallback* cb, s32 idx);
    void drawModelScrolled(GolModelEntity* entity, f32 f1, f32 f2);
    void drawModelCulled(GolModelEntity* entity, GolWorldEntity_FrustumResult* result);
    void drawBillboard(GolBillboard* billboard);
    void setAlphaOverride(s32 a, s32 b);
    void clearAlphaOverride();
    void vfunc52() asm("func_80036A60");
    void vfunc53() asm("func_80036EC4");
    void vfunc54() asm("func_80036ED4");
    void enableDither();
    void disableDither();
    void enableZBuffer();
    void disableZBuffer(UNK arg);
    void endScene();
    void waitIdle();
    u32 getMinTextureWidth(u32 bitDepth);
    u32 getMaxTextureWidth(u32 bitDepth);
    u32 getMinTextureHeight(u32 bitDepth);
    u32 getMaxTextureHeight(u32 bitDepth);
    s32 needsPow2Textures();
    s32 needsSquareTextures();

    void reset();
    void emitModel(GolModelEntity* entity, N64DisplayList* dl, s32 idx);
    void open(N64DrawState* drawState, N64FrameBuffer* surface, s32 useZBuffer, s32 unused);
    void emitCamera(Gfx** pgfx, N64Camera* camera);
    void setupFrame(s32 flags, GolSurface* target, GolCameraBase* camera, ColorRGBA* clearColor);
    void initFormats();
    void emitTextureLoad(Gfx** pgfx, GolSurface* tex);
    void transformVertices(s32 first, u32 start, s32 count);
    void setViewportScissor();
    void setFullScissor();
    void emitLights(GolMaterial* material, Gfx** pgfx);
    void emitMaterial(GolMaterial* material, Gfx** pgfx);
    void disableLighting();
    void enableLighting();
    void runCallbackDraw(s32 a, s32 b);
    void setBoneMatrix(s32 bone);
    void setCallbackMaterial(GolMaterial* material);
    void setZBufferEnabled(s32 on);
    void beginSceneOnTarget(s32 flags, GolSurface* target, GolCameraBase* camera, ColorRGBA* clearColor);
    void waitForFreeTask();
    void applyCameraFor(GolCameraBase* camera);
    void emitProjection(Mtx* m);
    void freeDisplayLists();
    void openDisplayLists();
    void computeModelMatrix(GolModelEntity* entity, s32 idx);
    void func_800376D4(s32 v) asm("func_800376D4");
    void setAlphaRef(s32 v);
    void setBlendParam(s32 v);
    void setBlendMode(s32 v);
    s32 func_800376F4() asm("func_800376F4");
    s32 getAlphaRef();
    s32 getBlendParam();
    s32 getBlendMode();
    void setStateFlags(u32 v);
    u32 getStateFlags();
    void setCurrentTexture(GolSurface* v);
    GolSurface* getCurrentTexture();
    void setCallbackVertexBase(s32 v);
    N64DisplayList* getDisplayList();
    s32 getFrame();
    void setFrustum(FrustumData* frustum);
    Mtx* allocProjMtx();
    Vp* allocViewport();

};
OFFSET_ASSERT(N64RenderContext, task, 0x238);
OFFSET_ASSERT(N64RenderContext, zbuffer, 0x310);
OFFSET_ASSERT(N64RenderContext, unk348, 0x348);
OFFSET_ASSERT(N64RenderContext, material, 0x378);
OFFSET_ASSERT(N64RenderContext, unk3A0, 0x3A0);
OFFSET_ASSERT(N64RenderContext, unkCE4, 0xCE4);
OFFSET_ASSERT(N64RenderContext, unk1140, 0x1140);
SIZE_ASSERT(N64RenderContext, 0xCD50);

#endif
