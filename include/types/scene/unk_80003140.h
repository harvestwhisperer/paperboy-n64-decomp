#ifndef SCENE_UNK_80003140_H
#define SCENE_UNK_80003140_H
// The vtable is an INCLUDE_RODATA in tu_38440 (its literals and vtable order is open): this keeps
// the compiler from emitting it where the destructor, the key function, is defined.
#pragma interface

#include "common.h"
#include <PR/mbi.h>
#include <PR/gbi.h>
#include "types/gol_name_table.h"
#include "types/camera/gol_transform.h"
#include "types/vector.h"
#include "types/unk_800BD420.h"

// A hierarchy of `count` GolTransform nodes (a skeleton): world matrices from a root matrix, and
// RSP matrices for drawing them.
class Unk_80003140 : public Unk_800BD420 {
  public:
    /* 0x18 */ GolTransform* nodes;

    virtual ~Unk_80003140();
    Unk_80003140() asm("__12Unk_80003140");
    void func_80037840(Mat4f* root, Mtx* out) asm("func_80037840");
    void func_800379A0(Mat4f* root, Mtx* out, f32 scale) asm("func_800379A0");
    s32 vfunc8(GolTransform* node) asm("func_80037C14");
    void vfunc12() asm("func_80037C4C");
    void vfunc11(s32 index, f32* out) asm("func_80037C54");
    void vfunc10(Mat4f* root) asm("func_80037CCC");
    void vfunc9(f32* root) asm("func_80037D54");
    GolTransform* vfunc7(s32 index) asm("func_80037E3C");
    void vfunc4() asm("func_80037E54");
    void vfunc3() asm("func_80037F04");
    GolTransform* func_80037FC4() asm("func_80037FC4");
};
SIZE_ASSERT(Unk_80003140, 0x1C);

#endif
