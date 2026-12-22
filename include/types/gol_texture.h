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

// GolTexture::flags bits (TiledSurface::texFlags, GolFontBase::flags, GolTextureSource_Info::flags).
#define TEXTURE_PARAM 0x1
#define TEXTURE_2 0x2
#define TEXTURE_FLIPPED 0x4
#define TEXTURE_BMP 0x8
#define TEXTURE_TGA 0x10
#define TEXTURE_COLOR_KEYED 0x20
#define TEXTURE_40 0x40               // the device's vfunc68
#define TEXTURE_COLOR_KEY_ALPHA 0x80  // the key colour becomes zero alpha (RENDERDEV_COLOR_KEY_ALPHA)
#define TEXTURE_100 0x100
#define TEXTURE_200 0x200
#define TEXTURE_COLOR_KEY_SET 0x800   // colorKey was given
#define TEXTURE_1000 0x1000

struct GolTexture : public GolSurface {
    /* 0x30 */ ColorRGBA colorKey;
    /* 0x34 */ u16 param;
    /* 0x36 */ u16 flags;
    /* 0x38 */ GolResourceName imageName;

    GolTexture();
    virtual void create(GolRenderDevice* ctx, GolSurfaceFormat* pf, s32 a, s32 b) = 0;
    virtual void destroy() = 0;
    virtual void loadImage(GolRenderDevice* ctx, GolImgFile* arg2);

    void setParam(u16 val);
    u16 getFlags();
    void setFlags(u16 val);
    void getImageName(GolResourceName* dst);
    void setImageName(GolResourceName* src);
    void getColorKey(ColorRGBA* dst);
    void setColorKey(ColorRGBA* src);
    u16 func_8002923C() asm("func_8002923C");
    u16 isColorKeyed();
    u16 isTga();
    u16 isBmp();
    u16 func_8002926C() asm("func_8002926C");
    u16 func_80029278() asm("func_80029278");
    u16 isFlipped();
    u16 func_80029290() asm("func_80029290");
    u16 hasParam();
    u16 getParam();
};

#endif
