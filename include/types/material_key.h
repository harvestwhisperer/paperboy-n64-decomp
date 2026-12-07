#ifndef TYPES_UNK_801216E4_H
#define TYPES_UNK_801216E4_H

#include "common.h"

class GolRenderDevice;
struct GolMaterial;

// A material looked up by name in a render device's material list, with a number read next to
// the name (seg3's readKeys reads an array of them: `new[]` of 8-byte elements).
class MaterialKey {
  public:
    /* 0x00 */ GolMaterial* material;
    /* 0x04 */ s32 value;

    MaterialKey();
    void clear();
    void setByName(GolRenderDevice* dev, const char* name, s32 value);
};
SIZE_ASSERT(MaterialKey, 0x8);

#endif
