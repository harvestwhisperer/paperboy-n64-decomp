#ifndef SCENE_UNK_80003140_H
#define SCENE_UNK_80003140_H

#include "common.h"
#include <PR/mbi.h>
#include <PR/gbi.h>
#include "types/gol_name_table.h"
#include "types/camera/gol_transform.h"
#include "types/vector.h"

class GolFileParser;

// A skeleton database (".sdb", seg2 tu_ECC20): a GolNameTable of unk10 named transforms that
// the subclass owns (vfunc4 allocates them, vfunc7 returns one), linked into a hierarchy.
// vfunc5 reads it from a text or binary file, vfunc6 copies another one; unkC counts up
// (func_8012514C, wrapping before -1).
class Unk_800BD420 : public GolNameTable {
  public:
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10; // the number of transforms
    /* 0x14 */ s32 unk14;

    Unk_800BD420();
    virtual ~Unk_800BD420();
    virtual void vfunc2(u32 size) asm("func_80124FF4");
    virtual void vfunc3() asm("func_80124FC8");
    virtual void vfunc4() = 0;
    virtual void vfunc5(const char* path, s32 binary) asm("func_80124840");
    virtual void vfunc6(Unk_800BD420* src) asm("func_801249BC");
    virtual GolTransform* vfunc7(s32 index) = 0;
    virtual s32 vfunc8(GolTransform* node) asm("func_80124E88");
    virtual void vfunc9(f32* root) asm("func_80124E80");
    virtual void vfunc10(Mat4f* root) asm("func_80124E78");
    virtual void vfunc11(s32 index, f32* out) asm("func_80124E70");
    virtual void vfunc12() asm("func_80124E68");

    void func_80124B08(GolFileParser* file) asm("func_80124B08");
    void func_80124D58() asm("func_80124D58");
    void func_80124E90(s32 index, Vec3f* src, Vec3f* out) asm("func_80124E90");
    void func_80124F2C(s32 index, Vec3f* src, Vec3f* out) asm("func_80124F2C");
    void func_80125104(s32 v) asm("func_80125104");
    s32 func_8012510C() asm("func_8012510C");
    s32 func_80125118() asm("func_80125118");
    GolTransform* func_80125124(const char* name) asm("func_80125124");
    s32 func_80125140() asm("func_80125140");
    s32 func_8012514C() asm("func_8012514C");
    s32 func_80125170() asm("func_80125170");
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
