#ifndef TYPES_UNK_800BCEE0_H
#define TYPES_UNK_800BCEE0_H

#include "common.h"
#include "types/gol_img_file.h"

// A GolImgFile that opens its file for writing (GolStream mode 5): vfunc3 adds the extension
// vfunc5 gives when the name has none and keeps the path (unk5B0); vfunc4 frees it and closes
// the file. vfunc5 (the extension, made pure again) and the new vfunc10 are pure: a base of
// image writers.
class Unk_800BCEE0 : public GolImgFile {
  public:
    /* 0x5B0 */ char* path;

    Unk_800BCEE0() asm("__12Unk_800BCEE0");
    ~Unk_800BCEE0();
    void vfunc3(const char* filename) asm("func_80121360");
    void vfunc4() asm("func_801214DC");
    const char* vfunc5() = 0;
    virtual void vfunc10() = 0;
};
SIZE_ASSERT(Unk_800BCEE0, 0x5B4);

// A colour with a constructor (opaque white) and a by-value setter; seg3 constructs them in
// object arrays (func_80141D5C) and sets them from packed RGBA words (func_801455C8).
class Unk_801215CC {
  public:
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;

    Unk_801215CC() asm("__12Unk_801215CC");
    void func_801215B0(Unk_801215CC c) asm("func_801215B0");
};
SIZE_ASSERT(Unk_801215CC, 0x4);

#endif
