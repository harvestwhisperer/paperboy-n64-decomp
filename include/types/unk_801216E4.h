#ifndef TYPES_UNK_801216E4_H
#define TYPES_UNK_801216E4_H

#include "common.h"

class GolRenderDevice;
struct GolMaterial;

// A material looked up by name in a render device's material list, with a number read next to
// the name (seg3's func_80147864 reads an array of them: `new[]` of 8-byte elements).
class Unk_801216E4 {
  public:
    /* 0x00 */ GolMaterial* material;
    /* 0x04 */ s32 value;

    Unk_801216E4() asm("__12Unk_801216E4");
    void func_801215F0() asm("func_801215F0");
    void func_801215FC(GolRenderDevice* dev, const char* name, s32 value) asm("func_801215FC");
};
SIZE_ASSERT(Unk_801216E4, 0x8);

#endif
