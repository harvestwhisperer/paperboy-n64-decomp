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
#include "types/unk_8002BD80.h"
#include "types/unk_80003A08.h"
#include "types/gol_material.h"
#include "types/gdb_vertex_array.h"
#include "types/camera/gol_transform.h"
extern "C" {
#include "PR/sched.h"
}

class Unk_800025D0;
class Unk_80002918;
class GolSurface;
class GolCommonDrawState;
class N64RenderContext;
class N64Camera;
struct GolModelEntity;
struct GolBillboard;
struct GolFontBase;
struct Unk_800316E4;
struct Unk_80033098;
class Unk_80033FD8;

// An entry of GolRenderDevice's four resource lists (unk34..unk40): a name table with a link.
struct Unk_80024F30 : GolNameTable {
    /* 0x0C */ s32 unkC;
    /* 0x10 */ Unk_80024F30* next;

    virtual void vfunc4() = 0;
    virtual UNK vfunc5() = 0;
    virtual UNK vfunc6() = 0;
    virtual UNK vfunc7() = 0;
    virtual UNK vfunc8() = 0;
};

// What GolModelEntity::vfunc6 fills in for GolRenderDevice::vfunc41/vfunc42: the frustum result
// (in view, model index), then the entity's two direction vectors.
struct Unk_80025E7C_Geom : GolWorldEntity_FrustumResult {
    /* 0x08 */ Vec3f vec_a;
    /* 0x14 */ f32 pad14;
    /* 0x18 */ Vec3f vec_b;
};

// A light GolRenderDevice::vfunc13 adds (unk120): its colour and direction.
struct Unk_800263C0 {
    /* 0x00 */ ColorRGBA color;
    /* 0x04 */ Vec3f dir;
};

// What GolModelEntity::vfunc23 returns for a model index (a skeleton, Unk_80025E7C_Skeleton):
// slot 7 gives a bone's transform. Probably WorldNode (types/gol_camera_base.h).
struct Unk_80025E7C_Item {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ // vptr

    virtual UNK vfunc1() = 0;
    virtual UNK vfunc2() = 0;
    virtual UNK vfunc3() = 0;
    virtual UNK vfunc4() = 0;
    virtual UNK vfunc5() = 0;
    virtual UNK vfunc6() = 0;
    virtual GolTransformBase* vfunc7(s32) = 0;
    virtual UNK vfunc8() = 0;
    virtual UNK vfunc9() = 0;
    virtual void vfunc10(Mat4f* m) = 0;
};

// A skeleton: unk10 bones of 0x90 bytes from unk18. Probably Unk_8001EBF0 (types/unk_80001820.h).
struct Unk_80025E7C_Skeleton : Unk_80025E7C_Item {
    /* 0x0C */ s32 unkC;
    /* 0x10 */ u32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ GolTransform* bones;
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
    /* 0x034 */ Unk_80024F30* unk34;
    /* 0x038 */ Unk_80024F30* unk38;
    /* 0x03C */ Unk_80024F30* unk3C;
    /* 0x040 */ Unk_80024F30* unk40;
    /* 0x044 */ GolRenderDevice* next; // in its draw state's list (GolCommonDrawState::unk18)
    /* 0x048 */ FrustumData unk48;
    /* 0x114 */ s32 unk114;
    /* 0x118 */ u32 unk118;
    /* 0x11C */ ColorRGBA* unk11C;
    /* 0x120 */ Unk_800263C0* unk120[3];
    /* vtable at 0x12C */

    GolRenderDevice();
    virtual s32 vfunc1() asm("func_8002515C");
    virtual void vfunc2() asm("func_80025050");
    virtual ~GolRenderDevice();
    virtual void vfunc4(struct GolSurfaceFormat* req, struct GolSurfaceFormat* out, s32 flag) asm("func_80025238");
    virtual GolCommonDrawState* vfunc5() = 0;
    virtual GolSurface* vfunc6() = 0;
    virtual void vfunc7() = 0;
    virtual void vfunc8(ColorRGBA* color) = 0;
    virtual void vfunc9(GolCameraBase* camera) = 0;
    virtual void vfunc10() asm("func_80026310");
    virtual void vfunc11() asm("func_80026414");
    virtual void vfunc12(ColorRGBA* color) asm("func_80026400");
    virtual void vfunc13(Unk_800263C0* light) asm("func_800263C0");
    virtual void vfunc14() asm("func_800263A0");
    virtual void vfunc15() asm("func_80026398");
    virtual void vfunc16() asm("func_80026388");
    virtual void vfunc17() asm("func_80026380");
    virtual void vfunc18() asm("func_8002636C");
    virtual void vfunc19() asm("func_80026354");
    virtual s32 vfunc20() asm("func_8002634C");
    virtual void vfunc21() asm("func_80026344");
    virtual void vfunc22(UNK, s32 flags) asm("func_80026318");
    virtual void vfunc23(s32 flags) = 0;
    virtual void vfunc24() = 0;
    virtual void vfunc25() asm("func_800263B8");
    virtual void vfunc26(void* a1, GolFontBase* font, UNK a3, UNK a4, f32 a5, f32 a6, UNK a7, UNK a8) = 0;
    virtual void vfunc27(void* a1, GolFontBase* font, UNK a3, UNK a4, f32 a5, f32 a6, UNK a7, UNK a8) = 0;
    virtual void vfunc28(void* a1, GolFontBase* font, UNK a3, UNK a4, f32 a5, f32 a6, UNK a7, UNK a8) = 0;
    virtual void vfunc29(void* src, f32 a2, Rect16970* a3, Rect16970* a4, Rect16970* a5) = 0;
    virtual void vfunc30(void* src, f32 a2, Rect16970* a3, Rect16970* a4) = 0;
    virtual void vfunc31(void* src, f32 a2, s32 x, s32 y, s32 w, s32 h, s32 x2, s32 y2, s32 w2, s32 h2) = 0;
    virtual void vfunc32(void* src, f32 a2, s32 x, s32 y, s32 w, s32 h) = 0;
    virtual void vfunc33() = 0;
    virtual void vfunc34(Unk_80033098* v0, Unk_80033098* v1, Unk_80033098* v2, GolMaterial* material) = 0;
    virtual void vfunc35(GolModelEntity* entity) = 0;
    virtual void vfunc36(Unk_800316E4* entity) = 0;
    virtual void vfunc37(GolModelEntity* entity, Unk_80033FD8* cb, s32 idx) asm("func_800264E4");
    virtual void vfunc38() asm("func_800264DC");
    virtual void vfunc39(GolModelEntity* entity, Unk_80033FD8* cb, s32 idx) asm("func_800264D4");
    virtual void vfunc40() asm("func_800264CC");
    virtual void vfunc41(GolModelEntity* entity) asm("func_80025E7C");
    virtual void vfunc42(GolModelEntity* entity, Vec3f* arg2, Vec3f* arg3, Vec3f* arg4) asm("func_800260AC");
    virtual void vfunc43(GolModelEntity* entity, f32 f1, f32 f2) asm("func_800264A0");
    virtual void vfunc44(GolModelEntity* entity, GolWorldEntity_FrustumResult* result) = 0;
    virtual void vfunc45(GolBillboard* billboard) = 0;
    virtual void vfunc46(s32 a, s32 b) asm("func_80026488");
    virtual void vfunc47() asm("func_80026474");
    virtual void vfunc48(const char* src) asm("func_80026450");
    virtual void vfunc49() asm("func_80026438");
    virtual void vfunc50() asm("func_800263B0");
    virtual void vfunc51() asm("func_800263A8");
    virtual void vfunc52() = 0;
    virtual void vfunc53() = 0;
    virtual void vfunc54() = 0;
    virtual void vfunc55() = 0;
    virtual void vfunc56() = 0;
    virtual void vfunc57() = 0;
    virtual void vfunc58(UNK arg) = 0;
    virtual void vfunc59() asm("func_80026390");
    virtual void vfunc60() = 0;
    virtual void vfunc61() asm("func_800264EC");
    virtual u32 vfunc62(u32 bitDepth) = 0;
    virtual u32 vfunc63(u32 bitDepth) = 0;
    virtual u32 vfunc64(u32 bitDepth) = 0;
    virtual u32 vfunc65(u32 bitDepth) = 0;
    virtual s32 vfunc66() = 0;
    virtual s32 vfunc67() = 0;
    virtual s32 vfunc68() asm("func_800264F4");

    // non-virtual members
    void func_80024F30() asm("func_80024F30");
    GolMaterial* func_800264FC(const char* name) asm("func_800264FC"); // the material named `name` in the device's material sets
    void func_80026560(Unk_80024F30* node) asm("func_80026560");
    void func_800265BC(Unk_80024F30* node) asm("func_800265BC");
    void* func_800265CC(const char* arg) asm("func_800265CC");
    void func_80026630(Unk_80024F30* node) asm("func_80026630");
    void func_8002668C(Unk_80024F30* node) asm("func_8002668C");
    void* func_8002669C(const char* arg) asm("func_8002669C");
    void func_80026700(Unk_80024F30* node) asm("func_80026700");
    void func_8002675C(Unk_80024F30* node) asm("func_8002675C");
    void* func_8002676C(const char* arg) asm("func_8002676C");
    void func_800267D0(Unk_80024F30* node) asm("func_800267D0");
    void func_8002682C(Unk_80024F30* node) asm("func_8002682C");
    s32 func_8002692C() asm("func_8002692C");
    s32 func_8002693C() asm("func_8002693C");
    s32 func_8002694C() asm("func_8002694C");
    s32 func_8002695C() asm("func_8002695C");
    s32 func_8002696C() asm("func_8002696C");
    u16 func_80026978() asm("func_80026978");
    u16 func_80026984() asm("func_80026984");
    s32 func_80026990() asm("func_80026990");
    void func_8002699C(f32* vec) asm("func_8002699C");
    void func_800269D0(FrustumNearData* dst) asm("func_800269D0");
    FrustumData* func_80026A24() asm("func_80026A24");
    Unk_800263C0* func_80026A2C(s32 i) asm("func_80026A2C");
    s32 func_80026A40() asm("func_80026A40");
    ColorRGBA* func_80026A4C() asm("func_80026A4C");
    GolCameraBase* func_80026A58() asm("func_80026A58");
    void func_80026A64(FrustumData* dst) asm("func_80026A64");
    s32 func_80026AB8() asm("func_80026AB8");
    s32 func_80026AC4() asm("func_80026AC4");
    s32 func_80026AD0() asm("func_80026AD0");
    s32 func_80026ADC() asm("func_80026ADC");
    s32 func_80026AE8() asm("func_80026AE8");
    s32 func_80026AF4() asm("func_80026AF4");
    s32 func_80026B00() asm("func_80026B00");
    s32 func_80026B0C() asm("func_80026B0C");
    s32 func_80026B18() asm("func_80026B18");
    s32 func_80026B24() asm("func_80026B24");
    GolRenderDevice* func_80026B30() asm("func_80026B30");
    void func_80026B3C(GolRenderDevice* v) asm("func_80026B3C");
};

// A node of the lists func_8011DC28 sorts an Unk_800316E4's tree into (front to back, back to
// front); unk1A clear means the node lies inside the view volume.
struct Unk_8011DC28_Node {
    /* 0x00 */ u32 first;  // the node's run of the model's command list (Unk_80002C58::func_8002FCB4)
    /* 0x04 */ u32 count;
    /* 0x08 */ u8 pad8[0x4];
    /* 0x0C */ Unk_8011DC28_Node* next[2];
    /* 0x14 */ u8 pad14[0x6];
    /* 0x1A */ u16 unk1A;
};

// A vertex N64RenderContext::func_800341F0 transforms for a vfunc37 callback (unkCE4).
struct Unk_80033FD8_Vertex {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ f32 uv[2];
    /* 0x14 */ Vec3f normal;
};

// What N64RenderContext hands a vfunc37 callback (unkCAC: vertices, unkCC8: a draw).
struct Unk_80033FD8_Batch {
    /* 0x00 */ N64RenderContext* ctx;
    /* 0x04 */ GolModelEntity* entity;
    /* 0x08 */ GolMaterial* material;  // the current material (func_80036360)
    /* 0x0C */ Unk_80033FD8_Vertex* verts;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
};

// The callback N64RenderContext::vfunc37 runs around an entity's draw (unkCA8).
class Unk_80033FD8 {
  public:
    /* 0x00 */ // vptr

    virtual void vfunc1(N64RenderContext* ctx, GolModelEntity* entity, s32 idx) = 0;
    virtual void vfunc2(N64RenderContext* ctx, GolModelEntity* entity, s32 idx) = 0;
    virtual void vfunc3(Unk_80033FD8_Batch* batch) = 0;
    virtual void vfunc4(Unk_80033FD8_Batch* batch) = 0;
};

// A vertex of N64RenderContext::vfunc34's triangle.
struct Unk_80033098 {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 s;
    /* 0x10 */ f32 t;
    /* 0x14 */ ColorRGBA color;
};

// GolMaterial subclass the render context embeds (unk378); its vtable and implicit destructor are
// local copies in tu_318E0 (D_80003018, func_80037824).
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
    /* 0x0158 */ Unk_800025D0* drawState;
    /* 0x015C */ N64RenderContext_Msg doneMsg;
    /* 0x017C */ u32 tasksPending;
    /* 0x0180 */ OSMesgQueue doneQueue;
    /* 0x0198 */ OSMesgQueue* cmdQueue;
    /* 0x019C */ OSMesg doneMsgBuf[8];
    /* 0x01BC */ Mat4f mtxF;
    /* 0x01FC */ u32 mtxCount;
    /* 0x0200 */ ColorRGBA unk200;
    /* 0x0204 */ Unk_8002BD80 dl[2];
    /* 0x0234 */ s32 pad234;
    /* 0x0238 */ OSScTask task[2];
    /* 0x0308 */ s32 frame;
    /* 0x030C */ Unk_80002918* surface;
    /* 0x0310 */ Unk_80003A08 zbuffer;
    /* 0x0344 */ s32 unk344;
    /* 0x0348 */ u8 unk348[0x30];
    /* 0x0378 */ Unk_80003018 material;
    /* 0x039C */ s32 pad39C;
    /* 0x03A0 */ Mtx unk3A0[32];
    /* 0x0BA0 */ Vp unkBA0[16];
    /* 0x0CA0 */ u32 unkCA0;
    /* 0x0CA4 */ u32 unkCA4;
    /* 0x0CA8 */ Unk_80033FD8* unkCA8;
    /* 0x0CAC */ Unk_80033FD8_Batch unkCAC;
    /* 0x0CC8 */ Unk_80033FD8_Batch unkCC8;
    /* 0x0CE4 */ Unk_80033FD8_Vertex unkCE4[32];
    /* 0x10E4 */ Unk_80025E7C_Skeleton* unk10E4;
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
    s32 vfunc1() asm("func_80036A68");
    void vfunc2() asm("func_80036AA0");
    ~N64RenderContext(); // _._16N64RenderContext
    GolCommonDrawState* vfunc5() asm("func_8003758C");
    GolSurface* vfunc6() asm("func_80036A54");
    void vfunc7() asm("func_80037320");
    void vfunc8(ColorRGBA* color) asm("func_80036C00");
    void vfunc9(GolCameraBase* camera) asm("func_80037540");
    void vfunc12(ColorRGBA* color) asm("func_80036280");
    void vfunc13(Unk_800263C0* light) asm("func_800349E4");
    void vfunc23(s32 flags) asm("func_80036C18");
    void vfunc24() asm("func_80037104");
    void vfunc26(void* a1, GolFontBase* font, UNK a3, UNK a4, f32 a5, f32 a6, UNK a7, UNK a8) asm("func_80036878");
    void vfunc27(void* a1, GolFontBase* font, UNK a3, UNK a4, f32 a5, f32 a6, UNK a7, UNK a8) asm("func_800367C4");
    void vfunc28(void* a1, GolFontBase* font, UNK a3, UNK a4, f32 a5, f32 a6, UNK a7, UNK a8) asm("func_80036710");
    void vfunc29(void* src, f32 a2, Rect16970* a3, Rect16970* a4, Rect16970* a5) asm("func_80036674");
    void vfunc30(void* src, f32 a2, Rect16970* a3, Rect16970* a4) asm("func_800365E8");
    void vfunc31(void* src, f32 a2, s32 x, s32 y, s32 w, s32 h, s32 x2, s32 y2, s32 w2, s32 h2) asm("func_800364E0");
    void vfunc32(void* src, f32 a2, s32 x, s32 y, s32 w, s32 h) asm("func_80036420");
    void vfunc33() asm("func_80036418");
    void vfunc34(Unk_80033098* v0, Unk_80033098* v1, Unk_80033098* v2, GolMaterial* material) asm("func_80033098");
    void vfunc35(GolModelEntity* entity) asm("func_8003747C");
    void vfunc36(Unk_800316E4* entity) asm("func_800316E4");
    void vfunc37(GolModelEntity* entity, Unk_80033FD8* cb, s32 idx) asm("func_80033FD8");
    void vfunc39(GolModelEntity* entity, Unk_80033FD8* cb, s32 idx) asm("func_8003636C");
    void vfunc43(GolModelEntity* entity, f32 f1, f32 f2) asm("func_80030E88");
    void vfunc44(GolModelEntity* entity, GolWorldEntity_FrustumResult* result) asm("func_800373C8");
    void vfunc45(GolBillboard* billboard) asm("func_80031A0C");
    void vfunc46(s32 a, s32 b) asm("func_800362C8");
    void vfunc47() asm("func_800362C0");
    void vfunc52() asm("func_80036A60");
    void vfunc53() asm("func_80036EC4");
    void vfunc54() asm("func_80036ED4");
    void vfunc55() asm("func_80036F74");
    void vfunc56() asm("func_80036EE8");
    void vfunc57() asm("func_80032FC0");
    void vfunc58(UNK arg) asm("func_8003697C");
    void vfunc60() asm("func_8003284C");
    void vfunc61() asm("func_800363A0");
    u32 vfunc62(u32 bitDepth) asm("func_80036974");
    u32 vfunc63(u32 bitDepth) asm("func_8003695C");
    u32 vfunc64(u32 bitDepth) asm("func_80036954");
    u32 vfunc65(u32 bitDepth) asm("func_8003693C");
    s32 vfunc66() asm("func_80036934");
    s32 vfunc67() asm("func_8003692C");

    void func_80030CE0() asm("func_80030CE0");
    void func_80031170(GolModelEntity* entity, Unk_8002BD80* dl, s32 idx) asm("func_80031170");
    void func_80031B58(Unk_800025D0* drawState, Unk_80002918* surface, s32 useZBuffer, s32 unused) asm("func_80031B58");
    void func_80031D18(Gfx** pgfx, N64Camera* camera) asm("func_80031D18");
    void func_80031FFC(s32 flags, GolSurface* target, GolCameraBase* camera, ColorRGBA* clearColor) asm("func_80031FFC");
    void func_80032CD0() asm("func_80032CD0");
    void func_80033528(Gfx** pgfx, GolSurface* tex) asm("func_80033528");
    void func_800341F0(s32 first, u32 start, s32 count) asm("func_800341F0");
    void func_8003471C() asm("func_8003471C");
    void func_80034884() asm("func_80034884");
    void func_80034B58(GolMaterial* material, Gfx** pgfx) asm("func_80034B58");
    void func_80034F64(GolMaterial* material, Gfx** pgfx) asm("func_80034F64");
    void func_80036158() asm("func_80036158");
    void func_800361E8() asm("func_800361E8");
    void func_800362D8(s32 a, s32 b) asm("func_800362D8");
    void func_8003631C(s32 bone) asm("func_8003631C");
    void func_80036360(GolMaterial* material) asm("func_80036360");
    void func_80036AEC(s32 on) asm("func_80036AEC");
    void func_80036D84(s32 flags, GolSurface* target, GolCameraBase* camera, ColorRGBA* clearColor) asm("func_80036D84");
    void func_80036E64() asm("func_80036E64");
    void func_80037000(GolCameraBase* camera) asm("func_80037000");
    void func_80037208(Mtx* m) asm("func_80037208");
    void func_800372A4() asm("func_800372A4");
    void func_800372D4() asm("func_800372D4");
    void func_80037378(GolModelEntity* entity, s32 idx) asm("func_80037378");
    void func_800376D4(s32 v) asm("func_800376D4");
    void func_800376DC(s32 v) asm("func_800376DC");
    void func_800376E4(s32 v) asm("func_800376E4");
    void func_800376EC(s32 v) asm("func_800376EC");
    s32 func_800376F4() asm("func_800376F4");
    s32 func_80037700() asm("func_80037700");
    s32 func_8003770C() asm("func_8003770C");
    s32 func_80037718() asm("func_80037718");
    void func_80037724(u32 v) asm("func_80037724");
    u32 func_8003772C() asm("func_8003772C");
    void func_80037738(GolSurface* v) asm("func_80037738");
    GolSurface* func_80037740() asm("func_80037740");
    void func_8003774C(s32 v) asm("func_8003774C");
    Unk_8002BD80* func_80037754() asm("func_80037754");
    s32 func_80037770() asm("func_80037770");
    void func_8003777C(FrustumData* frustum) asm("func_8003777C");
    Mtx* func_800377CC() asm("func_800377CC");
    Vp* func_800377F8() asm("func_800377F8");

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
