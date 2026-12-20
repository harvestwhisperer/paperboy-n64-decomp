#ifndef GOL_MATERIAL_H
#define GOL_MATERIAL_H

#include "common.h"
#include "types/gol_texture.h"

struct Color4 {
    char c[4];
};

// GolMaterial::flags bits (GolMaterialSettings::flags, TiledSurface::flags, and the render state
// N64RenderContext::stateFlags caches). Most choices are a pair of bits, one for each side.
#define MATERIAL_LOADED 0x1
#define MATERIAL_FLAT 0x2
#define MATERIAL_SMOOTH 0x4
#define MATERIAL_TEXTURED 0x8
#define MATERIAL_DECAL 0x10         // the texture's colour as it is
#define MATERIAL_MODULATE 0x20      // the texture's colour times the shade
#define MATERIAL_ALPHA_TEST 0x40    // alphaFunc, alphaRef
#define MATERIAL_NO_ALPHA_TEST 0x80
#define MATERIAL_BLEND 0x100        // srcBlend, dstBlend
#define MATERIAL_NO_BLEND 0x200
#define MATERIAL_BILINEAR 0x400
#define MATERIAL_POINT 0x800
#define MATERIAL_FOG 0x1000         // an opacity (dstBlend), drawn through the fog alpha
#define MATERIAL_NO_FOG 0x2000
#define MATERIAL_4000 0x4000
#define MATERIAL_8000 0x8000        // pair with 0x10000
#define MATERIAL_10000 0x10000
#define MATERIAL_20000 0x20000
#define MATERIAL_GROUND 0x40000     // unk10 is the material's ground (CollisionWorldObject)
#define MATERIAL_80000 0x80000      // pair with 0x100000
#define MATERIAL_100000 0x100000
#define MATERIAL_200000 0x200000    // pair with 0x400000
#define MATERIAL_400000 0x400000
// A new material, and the render state at the start of a frame.
#define MATERIAL_DEFAULT                                                                            \
    (MATERIAL_SMOOTH | MATERIAL_DECAL | MATERIAL_NO_ALPHA_TEST | MATERIAL_NO_BLEND |                \
     MATERIAL_BILINEAR | MATERIAL_NO_FOG | MATERIAL_8000 | MATERIAL_100000 | MATERIAL_400000)

// Blend factors (srcBlend, dstBlend); 2..5, 7, 9 and 10 have no known meaning.
#define BLEND_ZERO 0
#define BLEND_ONE 1
#define BLEND_SRC_ALPHA 6
#define BLEND_INV_SRC_ALPHA 8

struct GolMaterialSettings {
    /* 0x00 */ u32 flags;
    /* 0x04 */ GolTexture* texture;
    /* 0x08 */ Color4 ambient;
    /* 0x0C */ Color4 diffuse;
    /* 0x10 */ u8 alphaFunc;
    /* 0x11 */ u8 alphaRef;
    /* 0x12 */ u8 srcBlend;
    /* 0x13 */ u8 dstBlend;
};

class GolRenderDevice;

class GolMaterial {
  public:
    /* 0x00 */ GolTexture* texture;
    /* 0x04 */ u32 flags;
    /* 0x08 */ Color4 diffuse;
    /* 0x0C */ Color4 ambient;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ char name[8];
    /* 0x1C */ u8 alphaFunc;
    /* 0x1D */ u8 alphaRef;
    /* 0x1E */ u8 srcBlend;
    /* 0x1F */ u8 dstBlend;
    // vptr at 0x20

    GolMaterial();
    virtual ~GolMaterial();

    void exportTo(GolMaterialSettings* dst);
    void importFrom(GolRenderDevice* ctx, GolMaterialSettings* src);
    u32 func_80021148() asm("func_80021148");
    u32 func_80021158() asm("func_80021158");
    u32 getTextureParam();
    void setTexture(GolTexture* texture);
    GolTexture* getTexture();
    u32 func_80021194() asm("func_80021194");
    s32 func_800211A4() asm("func_800211A4");
    void func_800211B0(s32 val) asm("func_800211B0");
    u32 getSrcBlend();
    void setDstBlend(u8* src);
    u32 getDstBlend();
    void getName(char* dst);
    void setName(char* src);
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
    u32 isBilinear();
    u32 isModulated();
    u32 isDecal();
    u32 isTextured();
    u32 isSmoothShaded();
    u32 isFlatShaded();
    u32 isUnshaded();
    u32 getAlphaFunc();
    u32 getAlphaRef();
    void getDiffuse(char* dst);
    void getAmbient(char* dst);
    u32 isLoaded();
    u32 getFlags();
};

#endif
