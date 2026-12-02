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

// A hierarchy of `count` transforms by name (seg2 tu_ECC20): what a model entity's slot hangs
// off (GolModelEntity::vfunc23); slot 7 gives node i.
class Unk_800BD420 : public GolNameTable {
  public:
    /* 0x0C */ s32 frame;  // pose stamp: Unk_80001820 poses a hierarchy once per frame
    /* 0x10 */ u32 count;
    /* 0x14 */ s32 unk14;

    Unk_800BD420();
    virtual ~Unk_800BD420();
    virtual void vfunc2(u32 size) asm("func_80124FF4");
    virtual void vfunc3() asm("func_80124FC8");
    virtual void vfunc4() = 0;
    virtual void vfunc5(const char* name, s32 useBinaryParser) asm("func_80124840"); // loads `name`
    virtual void vfunc6() asm("func_801249BC");
    virtual GolTransform* vfunc7(s32 index) = 0;
    virtual s32 vfunc8(GolTransform* node) asm("func_80124E88");
    virtual void vfunc9(f32* root) asm("func_80124E80");
    virtual void vfunc10(Mat4f* root) asm("func_80124E78");
    virtual void vfunc11(s32 index, f32* out) asm("func_80124E70");
    virtual void vfunc12() asm("func_80124E68");
};
SIZE_ASSERT(Unk_800BD420, 0x18);

// A hierarchy of unk10 GolTransform nodes (a skeleton): world matrices from a root matrix, and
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
