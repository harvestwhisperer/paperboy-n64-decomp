#ifndef UNK_800D4674_H
#define UNK_800D4674_H

#include "common.h"
#include "types/vector.h"

struct GolCameraBase;
class Unk_800B4B20;

// tu_9C470's camera rig (constructor func_800D4674, 0x40 bytes, one instance D_80127670, built by
// tu_86D20): two cameras made by the scene, and the vehicles (Unk_800B4B20) that can drive
// them, one of them selected (unk3C).
class Unk_800D4674 {
  public:
    /* 0x00 */ void* unk0;
    /* 0x04 */ void* unk4;
    /* 0x08 */ GolCameraBase* unk8;
    /* 0x0C */ GolCameraBase* unkC;
    /* 0x10 */ Unk_800B4B20* unk10[2];
    /* 0x18 */ Vec3f unk18;
    /* 0x24 */ Vec3f unk24;
    /* 0x30 */ Vec3f unk30;
    /* 0x3C */ s32 unk3C;

    Unk_800D4674() asm("func_800D4674");
    ~Unk_800D4674();
};
SIZE_ASSERT(Unk_800D4674, 0x40);

#endif
