#ifndef UNK_80148174_H
#define UNK_80148174_H

#include "common.h"

struct GolModelMaterialTable;
class GolMaterial;

// One key of a material track: the material shown from `time` (in frames) on.
struct Unk_80148174_Key {
    /* 0x0 */ GolMaterial* material;
    /* 0x4 */ u32 time;
};
SIZE_ASSERT(Unk_80148174_Key, 0x8);

// A material animation track (tu_110160): plays keys `first`..`first + count - 1` of a key
// array over `length` frames at `rate` frames per millisecond, setting entry `index` of a model's
// material table. Flags: 1 = set up, 2 = playing, 4 = looping.
class Unk_80148174 {
  public:
    /* 0x00 */ GolModelMaterialTable* target;
    /* 0x04 */ u16 index;
    /* 0x06 */ u16 first;
    /* 0x08 */ u16 count;
    /* 0x0A */ u16 length;
    /* 0x0C */ f32 rate;
    /* 0x10 */ f32 time;
    /* 0x14 */ u32 flags;

    GolMaterial* func_80147E30(s32 t, Unk_80148174_Key* keys) asm("func_80147E30");
    void func_80147EE0(s32 dt, Unk_80148174_Key* keys, s32 unused) asm("func_80147EE0");
    void func_80147FE4() asm("func_80147FE4");
    void func_80148008() asm("func_80148008");
    void func_80148010() asm("func_80148010");
    void func_80148024(GolModelMaterialTable* target, s32 index, s32 loop) asm("func_80148024");
    void func_8014805C() asm("func_8014805C");
    void func_80148080(Unk_80148174* src) asm("func_80148080");
    void func_801480EC(s32 first, s32 count, s32 length, s32 fps) asm("func_801480EC");
    Unk_80148174() asm("func_80148174");
};
SIZE_ASSERT(Unk_80148174, 0x18);

#endif
