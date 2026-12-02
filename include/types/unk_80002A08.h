#ifndef UNK_80002A08_H
#define UNK_80002A08_H

#include "common.h"
#include "types/gol_font_base.h"
#include "types/unk_800037A8.h"
#include "PR/gbi.h"

// The N64 font: its glyph surfaces are Unk_800037A8 textures, drawn as RDP texture rectangles
// into a display list reserved from the device's (tu_2D1C0).
class Unk_80002A08 : public GolFontBase {
  public:
    /* 0x40 */ Unk_800037A8* surfaces;
    /* 0x44 */ GolRenderDevice* device;
    /* 0x48 */ Gfx* dlStart;
    /* 0x4C */ Gfx* dl;

    Unk_80002A08() asm("__12Unk_80002A08");
    virtual void vfunc2(GolRenderDevice* device, GolSurfaceFormat* format) asm("func_8002C5C0");
    virtual GolSurface* vfunc3(s32 idx) asm("func_8002CEC0");
    virtual void vfunc4(GolRenderDevice* device, u32 numChars) asm("func_8002C778");
    virtual void vfunc5(s32 idx) asm("func_8002CABC");
    virtual void vfunc6(Rect16970* src, Rect16970* dst) asm("func_8002CD78");
    virtual void vfunc7() asm("func_8002CCD8");
    virtual ~Unk_80002A08();
    virtual void vfunc9() asm("func_8002CEE0");
};
SIZE_ASSERT(Unk_80002A08, 0x50);

#endif
