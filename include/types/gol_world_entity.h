#ifndef GOL_WORLD_ENTITY_H
#define GOL_WORLD_ENTITY_H

#include "common.h"
#include "types/vector.h"

struct GolWorldEntity_FrustumResult {
    s32 result;
    s32 pad;
};

class GolRenderDevice;
struct FrustumData;

struct GolWorldEntity {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ f32 halfExtent;
    /* 0x10 */ f32 minBound;
    /* 0x14 */ f32 maxBound;
    /* 0x18 */ Vec3f vel;
    /* 0x24 */ Vec3f target;
    /* 0x30 */ // vtable

    GolWorldEntity();
    virtual void vfunc1() asm("func_801223FC");
    virtual void vfunc2(Vec3f* out) asm("func_8012249C");
    virtual void vfunc3(Vec3f* v) asm("func_80122480");
    virtual void vfunc4(s32 steps) asm("func_8012277C");
    virtual void vfunc5(f32 dt) asm("func_801226B4");
    virtual void vfunc6(FrustumData* frustum, GolWorldEntity_FrustumResult* out) asm("func_8012263C");
    virtual s32 vfunc7(GolWorldEntity* other) asm("func_801224B8");
    virtual void vfunc8(GolRenderDevice* dev) asm("func_8012230C");
    virtual s32 vfunc9() asm("func_801221F0");
    virtual void vfunc10(void* arg) asm("func_80122200");
    virtual void vfunc11() asm("func_801221F8");
    virtual void vfunc12(Vec3f* a, Vec3f* out) asm("func_801222D8");
    virtual void vfunc13(Vec3f* a, Vec3f* out) asm("func_801222A4");
    virtual void vfunc14(Vec3f* src, Vec3f* dst) asm("func_80122288");
    virtual void vfunc15(Vec3f* src, Vec3f* dst) asm("func_8012226C");
    virtual void vfunc16(Vec3f* dir, Vec3f* up) asm("func_80122264");
    virtual void vfunc17(Vec3f* scale, Vec3f* translation) asm("func_80122240");
    virtual void vfunc18(Mat3f* out) asm("func_80122210");
    virtual void vfunc19(Mat3f* mat) asm("func_80122208");

    void func_80122314(Vec3f* v) asm("func_80122314");
    void func_80122330(f32 halfExtent) asm("func_80122330");
    void func_80122354(Vec3f* v) asm("func_80122354");
    void func_80122390(Vec3f* out) asm("func_80122390");
    f32 func_801223AC() asm("func_801223AC");
    void func_80122414(Vec3f* out) asm("func_80122414");
    f32 func_801225B0(Vec3f* point) asm("func_801225B0");
    f32 func_8012288C() asm("func_8012288C");
    f32 func_801228DC() asm("func_801228DC");
    void func_8012292C(Vec3f* v) asm("func_8012292C");
    void func_80122948(Vec3f* out) asm("func_80122948");
};

#endif
