#ifndef UNK_800D4674_H
#define UNK_800D4674_H

#include "common.h"
#include "types/vector.h"

class Unk_80003278;
class GolRenderDevice;
class N64Camera;
class Unk_800B4B20;

// tu_9C470's camera rig (constructor __12Unk_800D4674, 0x40 bytes, one instance D_80127670, built
// by tu_86D20): two cameras made by the platform's factory and registered with the render
// device (unk8 the game view, set up from the game's view angle and clip distances; unkC a
// fixed one), the start position and orientation of unk8, and the round objects
// (Unk_800B4B20) that drive them, one of them selected (unk3C).
class Unk_800D4674 {
  public:
    /* 0x00 */ Unk_80003278* factory;
    /* 0x04 */ GolRenderDevice* device;
    /* 0x08 */ N64Camera* unk8;
    /* 0x0C */ N64Camera* unkC;
    /* 0x10 */ Unk_800B4B20* unk10[2];
    /* 0x18 */ Vec3f unk18;
    /* 0x24 */ Vec3f unk24;
    /* 0x30 */ Vec3f unk30;
    /* 0x3C */ s32 unk3C;

    Unk_800D4674() asm("__12Unk_800D4674");
    ~Unk_800D4674();
    void func_800D4090() asm("func_800D4090");
    void func_800D4450(Vec3f* point, Vec3f* out) asm("func_800D4450");
    void func_800D447C(Mat3f* out) asm("func_800D447C");
    void func_800D44A8(Vec3f* out) asm("func_800D44A8");
    void func_800D44D4(Vec3f* out) asm("func_800D44D4");
    void func_800D4500(s32 i, Unk_800B4B20* obj) asm("func_800D4500");
    void func_800D452C(s32 i) asm("func_800D452C");
    void func_800D4564() asm("func_800D4564");
    void func_800D45C8(s32 dt) asm("func_800D45C8");
};
SIZE_ASSERT(Unk_800D4674, 0x40);

#endif
