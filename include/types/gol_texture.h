#ifndef GOL_TEXTURE_H
#define GOL_TEXTURE_H

#include "common.h"
#include "types/gol_surface.h"
#include "types/surface/color.h"

struct GolResourceName {
    u8 data[8];
};

class GolRenderDevice;
struct GolImgFile;

struct GolTexture : public GolSurface {
    /* 0x30 */ ColorRGBA colorKey;
    /* 0x34 */ u16 param;
    /* 0x36 */ u16 flags;
    /* 0x38 */ GolResourceName imageName;

    GolTexture();
    virtual void create(GolRenderDevice* ctx, GolSurfaceFormat* pf, s32 a, s32 b) = 0;
    virtual void destroy() = 0;
    virtual void loadImage(GolRenderDevice* ctx, GolImgFile* arg2);

    void func_80029194(u16 val) asm("func_80029194");
    u16 getFlags();
    void setFlags(u16 val);
    void func_800291B0(GolResourceName* dst) asm("func_800291B0");
    void func_800291D8(GolResourceName* src) asm("func_800291D8");
    void getColorKey(ColorRGBA* dst);
    void setColorKey(ColorRGBA* src);
    u16 func_8002923C() asm("func_8002923C");
    u16 isColorKeyed();
    u16 func_80029254() asm("func_80029254");
    u16 func_80029260() asm("func_80029260");
    u16 func_8002926C() asm("func_8002926C");
    u16 func_80029278() asm("func_80029278");
    u16 isFlipped();
    u16 func_80029290() asm("func_80029290");
    u16 func_8002929C() asm("func_8002929C");
    u16 func_800292A8() asm("func_800292A8");
};

#endif
