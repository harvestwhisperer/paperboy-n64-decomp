#ifndef UNK_800BD420_H
#define UNK_800BD420_H

#include "common.h"
#include "types/gol_name_table.h"
#include "types/camera/gol_transform.h"
#include "types/vector.h"

class GolFileParser;

// A skeleton database (".sdb", seg2 tu_ECC20): a GolNameTable of `count` named transforms that
// the subclass owns (vfunc4 allocates them, vfunc7 returns one), linked into a hierarchy.
// vfunc5 reads it from a text or binary file, vfunc6 copies another one; `frame` counts up
// (func_8012514C, wrapping before -1).
class Unk_800BD420 : public GolNameTable {
  public:
    /* 0x0C */ s32 frame;  // pose stamp: Unk_80001820 poses a hierarchy once per frame
    /* 0x10 */ s32 count;  // the number of transforms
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

#endif
