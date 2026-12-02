#ifndef GOL_TEXTURE_H
#define GOL_TEXTURE_H

#include "common.h"
#include "types/gol_surface.h"
#include "types/surface/color.h"

struct GolTexture_Track {
    u8 data[8];
};

class GolRenderDevice;
struct GolImgFile;

struct GolTexture : public GolSurface {
    /* 0x30 */ ColorRGBA unk30;
    /* 0x34 */ u16 unk34;
    /* 0x36 */ u16 flags;
    /* 0x38 */ GolTexture_Track unk38;

    GolTexture();
    virtual void vfunc14(GolRenderDevice* ctx, GolSurfaceFormat* pf, s32 a, s32 b) = 0;
    virtual void vfunc15() = 0;
    virtual void vfunc16(GolRenderDevice* ctx, GolImgFile* arg2) asm("func_80028F80");

    void func_80029194(u16 val) asm("func_80029194");
    u16 func_8002919C() asm("func_8002919C");
    void func_800291A8(u16 val) asm("func_800291A8");
    void func_800291B0(GolTexture_Track* dst) asm("func_800291B0");
    void func_800291D8(GolTexture_Track* src) asm("func_800291D8");
    void func_80029200(ColorRGBA* dst) asm("func_80029200");
    void func_80029218(ColorRGBA* src) asm("func_80029218");
    u16 func_8002923C() asm("func_8002923C");
    u16 func_80029248() asm("func_80029248");
    u16 func_80029254() asm("func_80029254");
    u16 func_80029260() asm("func_80029260");
    u16 func_8002926C() asm("func_8002926C");
    u16 func_80029278() asm("func_80029278");
    u16 func_80029284() asm("func_80029284");
    u16 func_80029290() asm("func_80029290");
    u16 func_8002929C() asm("func_8002929C");
    u16 func_800292A8() asm("func_800292A8");
};

#endif
