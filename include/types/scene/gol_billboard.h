#ifndef SCENE_GOL_BILLBOARD_H
#define SCENE_GOL_BILLBOARD_H

#include "types/gol_world_entity.h"

struct FennecEntry {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 flags;
};

struct FennecAnimData {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ FennecEntry** entries;
};

struct GolBillboard : GolWorldEntity {
    /* 0x34 */ FennecEntry* unk34;
    /* 0x38 */ FennecAnimData* unk38;
    /* 0x3C */ Vec3f unk3C;
    /* 0x48 */ f32 unk48;
    /* 0x4C */ f32 unk4C;
    /* 0x50 */ f32 unk50;
    /* 0x54 */ u16 unk54;
    /* 0x56 */ u16 unk56;

    GolBillboard();

    s32 vfunc9() asm("func_80125180");
    void vfunc8(GolRenderDevice* dev) asm("func_801251BC");
    void vfunc6(FrustumData* frustum, GolWorldEntity_FrustumResult* out) asm("func_801252D8");
    void vfunc3(Vec3f* v) asm("func_80125580");
    virtual void vfunc20(void* obj, f32 width, f32 height, f32 radius) asm("func_80125434");
    virtual void vfunc21() asm("func_801253B8");

    FennecEntry* func_801251EC() asm("func_801251EC");
    void func_80125224(Vec3f* point, GolWorldEntity_FrustumResult* out) asm("func_80125224");
    void func_801253CC(FennecAnimData* data, s32 index, f32 width, f32 height, f32 radius) asm("func_801253CC");
    void* func_80125524() asm("func_80125524");
    void func_80125530(f32 val) asm("func_80125530");
    f32 func_80125538() asm("func_80125538");
    void func_80125544() asm("func_80125544");
    void func_80125554(Vec3f* v) asm("func_80125554");
    void func_8012559C(f32 val) asm("func_8012559C");
    void func_801255A4(f32 val) asm("func_801255A4");
    void func_801255AC(Vec3f* out) asm("func_801255AC");
    f32 func_801255C8() asm("func_801255C8");
    f32 func_801255D4() asm("func_801255D4");
    void func_801255E0(FennecEntry* val) asm("func_801255E0");
    s32 func_801255E8() asm("func_801255E8");
    s32 func_801255F4() asm("func_801255F4");
    s32 func_80125600() asm("func_80125600");
};

#endif
