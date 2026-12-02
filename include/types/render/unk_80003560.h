#ifndef TYPES_RENDER_UNK_80003560_H
#define TYPES_RENDER_UNK_80003560_H

#include "common.h"
#include "types/render/gol_render_device.h"

// What Unk_80003560::vfunc70 gets by value; only the last word (frame flags) is used.
struct Unk_8003A0D4 {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 flags;
};

// A render device that attaches to a draw state's device list (vtable _vt.12Unk_800BD560, seg2's
// tu_EDB10): vfunc69 attaches it with a surface, vfunc7 detaches it.
class Unk_800BD560 : public GolRenderDevice {
  public:
    /* 0x130 */ GolCommonDrawState* drawState;
    /* 0x134 */ GolSurface* surface;

    Unk_800BD560() asm("__12Unk_800BD560");
    GolSurface* vfunc6() asm("func_80125738");
    void vfunc7() asm("func_80125744");
    void vfunc23(s32 flags) asm("func_80125730");
    virtual void vfunc69(GolCommonDrawState* drawState, GolSurface* surface) asm("func_8012577C");
    virtual void vfunc70(Unk_8003A0D4 arg) = 0;

    void func_8012582C(GolSurface* surface) asm("func_8012582C");
};

// A render device that draws through the draw state's N64RenderContext (ctx) into its own
// surface, with its own camera and clear colour.
class Unk_80003560 : public Unk_800BD560 {
  public:
    /* 0x138 */ N64RenderContext* ctx;
    /* 0x13C */ ColorRGBA clearColor;

    Unk_80003560();
    void vfunc4(GolSurfaceFormat* req, GolSurfaceFormat* out, s32 flag) asm("func_80039DC4");
    GolCommonDrawState* vfunc5() asm("func_80039D98");
    void vfunc7() asm("func_8003A228");
    void vfunc8(ColorRGBA* color) asm("func_8003A210");
    void vfunc9(GolCameraBase* camera) asm("func_8003A1E8");
    void vfunc24() asm("func_8003A0AC");
    void vfunc26(void* a1, GolFontBase* font, UNK a3, UNK a4, f32 a5, f32 a6, UNK a7, UNK a8) asm("func_80039D90");
    void vfunc27(void* a1, GolFontBase* font, UNK a3, UNK a4, f32 a5, f32 a6, UNK a7, UNK a8) asm("func_80039D88");
    void vfunc28(void* a1, GolFontBase* font, UNK a3, UNK a4, f32 a5, f32 a6, UNK a7, UNK a8) asm("func_80039D80");
    void vfunc29(void* src, f32 a2, Rect16970* a3, Rect16970* a4, Rect16970* a5) asm("func_80039D78");
    void vfunc30(void* src, f32 a2, Rect16970* a3, Rect16970* a4) asm("func_80039D70");
    void vfunc31(void* src, f32 a2, s32 x, s32 y, s32 w, s32 h, s32 x2, s32 y2, s32 w2, s32 h2) asm("func_80039D68");
    void vfunc32(void* src, f32 a2, s32 x, s32 y, s32 w, s32 h) asm("func_80039D60");
    void vfunc33() asm("func_80039D58");
    void vfunc34(Unk_80033098* v0, Unk_80033098* v1, Unk_80033098* v2, GolMaterial* material) asm("func_80039D50");
    void vfunc35(GolModelEntity* entity) asm("func_8003A038");
    void vfunc36(Unk_800316E4* entity) asm("func_80039F9C");
    void vfunc44(GolModelEntity* entity, GolWorldEntity_FrustumResult* result) asm("func_80039FCC");
    void vfunc45(GolBillboard* billboard) asm("func_80039F6C");
    void vfunc52() asm("func_80039F40");
    void vfunc53() asm("func_80039F14");
    void vfunc54() asm("func_80039EE8");
    void vfunc55() asm("func_80039EBC");
    void vfunc56() asm("func_80039E90");
    void vfunc57() asm("func_80039E64");
    void vfunc58(UNK arg) asm("func_80039E34");
    void vfunc60() asm("func_8003A0A4");
    u32 vfunc62(u32 bitDepth) asm("func_80039E2C");
    u32 vfunc63(u32 bitDepth) asm("func_80039E24");
    u32 vfunc64(u32 bitDepth) asm("func_80039E1C");
    u32 vfunc65(u32 bitDepth) asm("func_80039E04");
    s32 vfunc66() asm("func_80039DFC");
    s32 vfunc67() asm("func_80039DF4");
    void vfunc69(GolCommonDrawState* drawState, GolSurface* surface) asm("func_8003A26C");
    void vfunc70(Unk_8003A0D4 arg) asm("func_8003A0D4");
    ~Unk_80003560();
};
SIZE_ASSERT(Unk_80003560, 0x140);

#endif
