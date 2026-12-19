#ifndef TYPES_RENDER_UNK_80003560_H
#define TYPES_RENDER_UNK_80003560_H

#include "common.h"
#include "types/render/gol_render_device.h"

// What N64OffscreenDevice::beginFrame gets by value; only the last word (frame flags) is used.
struct N64OffscreenDevice_BeginArgs {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 flags;
};

// A render device that attaches to a draw state's device list (vtable _vt.16GolSurfaceDevice, seg2's
// gol_surface_device): vfunc69 attaches it with a surface, vfunc7 detaches it.
class GolSurfaceDevice : public GolRenderDevice {
  public:
    /* 0x130 */ GolCommonDrawState* drawState;
    /* 0x134 */ GolSurface* surface;

    GolSurfaceDevice();
    GolSurface* getSurface();
    void close();
    void beginScene(s32 flags);
    virtual void attach(GolCommonDrawState* drawState, GolSurface* surface);
    virtual void beginFrame(N64OffscreenDevice_BeginArgs arg) = 0;

    void setSurface(GolSurface* surface);
};

// A render device that draws through the draw state's N64RenderContext (ctx) into its own
// surface, with its own camera and clear colour.
class N64OffscreenDevice : public GolSurfaceDevice {
  public:
    /* 0x138 */ N64RenderContext* ctx;
    /* 0x13C */ ColorRGBA clearColor;

    N64OffscreenDevice();
    void findFormat(GolSurfaceFormat* req, GolSurfaceFormat* out, s32 flag);
    GolCommonDrawState* getDrawState();
    void close();
    void setClearColor(ColorRGBA* color);
    void setCamera(GolCameraBase* camera);
    void applyCamera();
    void drawCString(void* a1, GolFontBase* font, UNK a3, UNK a4, f32 a5, f32 a6, UNK a7, UNK a8);
    void drawString(void* a1, GolFontBase* font, UNK a3, UNK a4, f32 a5, f32 a6, UNK a7, UNK a8);
    void drawStringFitted(void* a1, GolFontBase* font, UNK a3, UNK a4, f32 a5, f32 a6, UNK a7, UNK a8);
    void drawImageRegionClipped(void* src, f32 a2, GolRect* a3, GolRect* a4, GolRect* a5);
    void drawImageClipped(void* src, f32 a2, GolRect* a3, GolRect* a4);
    void drawImageRegion(void* src, f32 a2, s32 x, s32 y, s32 w, s32 h, s32 x2, s32 y2, s32 w2, s32 h2);
    void drawImage(void* src, f32 a2, s32 x, s32 y, s32 w, s32 h);
    void vfunc33() asm("func_80039D58");
    void drawScreenTriangle(ScreenVertex* v0, ScreenVertex* v1, ScreenVertex* v2, GolMaterial* material, s32 arg4)
        asm("drawScreenTriangle__18N64OffscreenDeviceP12ScreenVertexN21P11GolMaterial");
    void drawModel(GolModelEntity* entity);
    void drawSortedModel(GolBspModelEntity* entity);
    void drawModelCulled(GolModelEntity* entity, GolWorldEntity_FrustumResult* result);
    void drawBillboard(GolBillboard* billboard);
    void vfunc52() asm("func_80039F40");
    void vfunc53() asm("func_80039F14");
    void vfunc54() asm("func_80039EE8");
    void enableDither();
    void disableDither();
    void enableZBuffer();
    void disableZBuffer(UNK arg);
    void endScene();
    u32 getMinTextureWidth(u32 bitDepth);
    u32 getMaxTextureWidth(u32 bitDepth);
    u32 getMinTextureHeight(u32 bitDepth);
    u32 getMaxTextureHeight(u32 bitDepth);
    s32 needsPow2Textures();
    s32 needsSquareTextures();
    void attach(GolCommonDrawState* drawState, GolSurface* surface);
    void beginFrame(N64OffscreenDevice_BeginArgs arg);
    ~N64OffscreenDevice();
};
SIZE_ASSERT(N64OffscreenDevice, 0x140);

#endif
