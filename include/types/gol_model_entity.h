#ifndef GOL_MODEL_ENTITY_H
#define GOL_MODEL_ENTITY_H

// The vtable is still asm (INCLUDE_RODATA in tu_24A30): this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/gol_oriented_entity.h"
#include "types/gol_model_base.h"
#include "types/gol_transform_base.h"

#define N_ANIM_SLOTS 1

class Unk_800BD420;

// A world entity drawn with a model (GolModelBase), with a scale and yaw/pitch spin.
struct GolModelEntity : public GolOrientedEntity {
    /* 0x64 */ f32 scale;
    /* 0x68 */ s32 flags;
    /* 0x6C */ u16 yawRate;
    /* 0x6E */ u16 pitchRate;
    /* 0x70 */ s32 yawVel;
    /* 0x74 */ s32 pitchVel;
    /* 0x78 */ GolModelBase* overrideAnim[N_ANIM_SLOTS];
    /* 0x7C */ GolModelBase* anim[N_ANIM_SLOTS];
    /* 0x80 */ f32 animRadius[N_ANIM_SLOTS];

    GolModelEntity();

    void vfunc1() asm("func_800243A4");
    void vfunc4(s32 dt) asm("func_800241D4");
    void vfunc6(FrustumData* frustum, GolWorldEntity_FrustumResult* result) asm("func_80024418");
    void vfunc8(GolRenderDevice* dev) asm("func_80024090");
    s32 vfunc9() asm("func_80023E30");
    void vfunc10(void* arg) asm("func_80024028");
    void vfunc11() asm("func_80023FD0");

    virtual void vfunc20(s32 index) asm("func_800242D4");
    virtual void vfunc21(GolModelBase* model, f32 radius) asm("func_800246C8");
    virtual void vfunc22() asm("func_80024664");
    virtual Unk_800BD420* vfunc23(s32 idx) asm("func_80024410");  // the hierarchy (skeleton) of model slot idx
    virtual void vfunc24(s32 idx) asm("func_80024408");            // poses the hierarchy of slot idx

    void func_80023EA8(f32 val) asm("func_80023EA8");
    void func_80023ED4(f32 val) asm("func_80023ED4");
    f32 func_80023F00() asm("func_80023F00");
    f32 func_80023F1C() asm("func_80023F1C");
    void func_80023F38(f32 val) asm("func_80023F38");
    void func_80023F64(f32 val) asm("func_80023F64");
    f32 func_80023F90() asm("func_80023F90");
    f32 func_80023FB0() asm("func_80023FB0");
    void func_8002414C(s32 index, Vec3f* outPos, f32* outRadius) asm("func_8002414C");
    void func_800243D0(Mat4f* out, s32 index) asm("func_800243D0");
    void func_8002453C(Vec3f* point, GolWorldEntity_FrustumResult* result) asm("func_8002453C");
    void func_80024648(GolModelBase* model, f32 radius) asm("func_80024648");
    void func_800247DC(f32* out) asm("func_800247DC");
    void func_800248BC() asm("func_800248BC");
    s32 func_800248CC() asm("func_800248CC");
    void func_800248D8() asm("func_800248D8");
    void func_800248EC() asm("func_800248EC");
    s32 func_800248FC() asm("func_800248FC");
    void func_80024908() asm("func_80024908");
    void func_8002491C() asm("func_8002491C");
    s32 func_8002492C() asm("func_8002492C");
    s32 func_80024938() asm("func_80024938");
    s32 func_8002495C() asm("func_8002495C");
    s32 func_80024980(f32 dist) asm("func_80024980");
    void func_800249B4(f32 s) asm("func_800249B4");
    f32 func_800249C8(s32 index) asm("func_800249C8");
    f32 func_800249E8() asm("func_800249E8");
    void func_800249F4(s32 index, f32 radius) asm("func_800249F4");
    f32 func_80024A04(s32 index) asm("func_80024A04");
    GolModelBase* func_80024A18(s32 index) asm("func_80024A18");
    void func_80024A2C(GolModelBase* model, s32 index) asm("func_80024A2C");
    GolModelBase* func_80024A3C(s32 index) asm("func_80024A3C");
    GolModelBase* func_80024A50(s32 index) asm("func_80024A50");
    s32 func_80024A78() asm("func_80024A78");
};

// A model entity GolRenderDevice::vfunc36 draws: it adds an object per model slot that
// func_8011DC28 tests against the frustum. Its vtable (_vt.12Unk_800316E4) and constructor are in
// tu_E5930, so its placeholder name would be Unk_800BCB00.
struct Unk_800316E4 : public GolModelEntity {
    /* 0x84 */ void* unk84[N_ANIM_SLOTS];

    Unk_800316E4() asm("func_8011D668");
    void vfunc8(GolRenderDevice* dev) asm("func_8011D5AC");
    void vfunc22() asm("func_8011D5FC");
    virtual void vfunc25(GolModelBase* model, void* node, f32 radius) asm("func_8011D630");

    void func_8011D550() asm("func_8011D550");
    void func_8011D5DC(GolModelBase* model, void* node, f32 radius) asm("func_8011D5DC");
    void* func_8011D6B4(s32 index) asm("func_8011D6B4");
};

#endif
