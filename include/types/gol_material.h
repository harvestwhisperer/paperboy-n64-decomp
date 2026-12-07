#ifndef GOL_MATERIAL_H
#define GOL_MATERIAL_H

#include "common.h"
#include "types/gol_texture.h"

struct Color4 {
    char c[4];
};

struct GolMaterialSettings {
    /* 0x00 */ u32 flags;
    /* 0x04 */ GolTexture* texture;
    /* 0x08 */ Color4 color2;
    /* 0x0C */ Color4 color1;
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 unk11;
    /* 0x12 */ u8 unk12;
    /* 0x13 */ u8 unk13;
};

struct GolRenderDeviceCaps {
    /* 0x00 */ u32 contextFlags;
};

class GolMaterial {
  public:
    /* 0x00 */ GolTexture* texture;
    /* 0x04 */ u32 flags;
    /* 0x08 */ Color4 color1;
    /* 0x0C */ Color4 color2;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ char unk14[8];
    /* 0x1C */ u8 unk1C;
    /* 0x1D */ u8 unk1D;
    /* 0x1E */ u8 unk1E;
    /* 0x1F */ u8 unk1F;
    // vptr at 0x20

    GolMaterial();
    virtual ~GolMaterial();

    void exportTo(GolMaterialSettings* dst);
    void importFrom(GolRenderDeviceCaps* ctx, GolMaterialSettings* src);
    u32 func_80021148() asm("func_80021148");
    u32 func_80021158() asm("func_80021158");
    u32 func_80021168() asm("func_80021168");
    void setTexture(GolTexture* texture);
    GolTexture* getTexture();
    u32 func_80021194() asm("func_80021194");
    s32 func_800211A4() asm("func_800211A4");
    void func_800211B0(s32 val) asm("func_800211B0");
    u32 getSrcBlend();
    void setDstBlend(u8* src);
    u32 getDstBlend();
    void getTextureName(char* dst);
    void setTextureName(char* src);
    u32 getDstBlendFactor();
    u32 getSrcBlendFactor();
    u32 func_80021254() asm("func_80021254");
    u32 isBlendedOrFogged();
    u32 isBlended();
    u32 isAlphaTested();
    u32 isFogged();
    u32 isPointFiltered();
    u32 func_8002129C() asm("func_8002129C");
    u32 func_800212AC() asm("func_800212AC");
    u32 func_800212BC() asm("func_800212BC");
    u32 func_800212C8() asm("func_800212C8");
    u32 func_800212D4() asm("func_800212D4");
    u32 isDecal();
    u32 isTextured();
    u32 isSmoothShaded();
    u32 isFlatShaded();
    u32 isUnshaded();
    u32 getAlphaFunc();
    u32 getAlphaRef();
    void getColor1(char* dst);
    void getColor2(char* dst);
    u32 func_80021368() asm("func_80021368");
    u32 getFlags();
};

#endif
