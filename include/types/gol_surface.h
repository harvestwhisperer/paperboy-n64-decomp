#ifndef GOL_SURFACE_H
#define GOL_SURFACE_H

#include "common.h"
#include "types/gol_surface_format.h"
#include "types/surface/color.h"

// TODO: real names unknown. Looks like a Surface/Bitmap class with a virtual
// "lock/unlock" pair (slots 2/3), a palette accessor (slot 8) and a blit
// (slot 11). Local stubs while we work out the real hierarchy.
class GolSurface;
class GolDrawState;

class GolPaletteBase {
  public:
    virtual void vfunc1(u8* dst, s32 start, u32 num) = 0;
    virtual void vfunc2(ColorRGBA* colors, s32 start, u32 num) = 0;
    virtual void vfunc3(u8* dst, s32 index) = 0;
    virtual void vfunc4(GolPaletteBase* src) = 0;
    virtual s32 vfunc5(u8* color) = 0;
    virtual s32 vfunc6() = 0;
    virtual u32 vfunc7() = 0;
    virtual u32 vfunc8() = 0;
};

struct Rect16970 {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
};

class GolSurface {
  public:
    /* 0x00 */ GolSurfaceFormat hdr;
    /* 0x18 */ u8* unk18;
    /* 0x1C */ u32 unk1C;
    /* 0x20 */ u16 unk20;
    /* 0x22 */ u16 unk22;
    /* 0x24 */ u16 unk24;
    /* 0x26 */ u16 unk26;
    /* 0x28 */ u16 unk28;
    /* 0x2A */ u8 pad2A[2];
    /* 0x2C */ // vptr (SN places it after data)

    GolSurface();

    // slot 1 = dtor
    virtual ~GolSurface();
    // slot 2 — lock unk18
    virtual void vfunc2(u8** outAddr, s32* outPitch, s32 mode) asm("func_800164FC");
    // slot 3 — unlock unk22
    virtual void vfunc3() asm("func_800164E0");
    // slot 4 — lock unk1C
    virtual void vfunc4(u8** outAddr, s32* outPitch, s32 mode) asm("func_80016494");
    // slot 5 — unlock unk24
    virtual void vfunc5() asm("func_80016478");
    // slot 6 — empty stub (a display surface swaps its buffers)
    virtual void vfunc6(s32 arg) asm("func_80016470");
    // slot 7 — empty stub
    virtual void vfunc7() asm("func_80016468");
    // slot 8 — palette getter, base returns NULL
    virtual GolPaletteBase* vfunc8() asm("func_80016460");
    // slot 9 — fill
    virtual void vfunc9(u32 fillVal) asm("func_80015D70");
    // slot 10 — blit-with-rect
    virtual void vfunc10(s32 a, s32 b, GolSurface* src, Rect16970* clip) asm("func_800162D4");
    // slot 11 — raw blit with addr/pitch
    virtual void vfunc11(s32 a, s32 b, u8* addr, s32 pitch, Rect16970* clip) asm("func_80015FD4");
    // slot 12 — empty stub
    virtual void vfunc12() asm("func_80016458");
    // slot 13 — empty stub; signature from the subclass's buffer-init override
    virtual void vfunc13(void* ctx, s16 w, s16 h, s32 bpp) asm("func_80016450");
};

// The surface a GolDrawState shows (GolDrawState::unk10): unk30 is that draw state, unk34
// flags. vfunc14 opens it at the draw state's size and depth, vfunc15 closes it.
class GolDisplaySurface : public GolSurface {
  public:
    /* 0x30 */ GolDrawState* unk30;
    /* 0x34 */ s32 unk34;

    GolDisplaySurface();
    virtual ~GolDisplaySurface();
    virtual void vfunc14(GolDrawState* owner, s32 w, s32 h, u32 bpp) asm("func_80016BBC");
    virtual void vfunc15() asm("func_80016BB0");

    s32 func_80016C58() asm("func_80016C58");
    s32 func_80016C64() asm("func_80016C64");
    GolDrawState* func_80016C70() asm("func_80016C70");
};

#endif // GOL_SURFACE_H
