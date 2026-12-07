#ifndef UNK_80129ED0_H
#define UNK_80129ED0_H

// The vtable stays asm (INCLUDE_RODATA in tu_FD0A0) while the constructor and destructor wait
// for their names: this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/vector.h"
#include "types/gol_name_table.h"
#include "types/unk_80134CFC.h"

class Unk_80003278;
class Unk_8012D0D0;
class Unk_80135CAC;
class GolRenderDevice;

#define UNK_80129ED0_SLOTS 100

// A particle-effect set loaded from an `.emb` file (tu_FD0A0): a GolNameTable of named
// emitter descriptions (Unk_80135CAC) and a pool of emitters (Unk_80134CFC) that run them;
// func_80135090 starts the named effect on a free emitter (or the lowest-priority one) and, for
// one that runs until stopped, returns the slot that holds it.
class Unk_80129ED0 : public GolNameTable {
  public:
    /* 0x00C */ Unk_80134CFC* emitters;
    /* 0x010 */ Unk_80135CAC* descs;
    /* 0x014 */ Unk_80134D5C slots[UNK_80129ED0_SLOTS];
    /* 0x334 */ u32 descCount;
    /* 0x338 */ u32 emitterCount;

    Unk_80129ED0();                                  // func_80135734
    virtual ~Unk_80129ED0();                         // func_801356B0
    virtual void vfunc3() asm("func_801355C4");      // frees the descriptions and emitters

    void func_80134D70(u32 count, Unk_80003278* platform, GolRenderDevice* dev, Unk_8012D0D0* maf, const char* path,
                       s32 binary) asm("func_80134D70");
    Unk_80134D5C* func_80135090(const char* name, Vec3f* pos, Vec3f* forward, Vec3f* up) asm("func_80135090");
    void func_8013530C(GolRenderDevice* dev) asm("func_8013530C");
    void func_8013538C(GolRenderDevice* dev) asm("func_8013538C");
    void func_8013540C(s32 dt) asm("func_8013540C");
    void func_8013548C() asm("func_8013548C");
    void func_801354FC(Unk_80134D5C* slot) asm("func_801354FC");
    void func_80135540(Unk_80134D5C* slot) asm("func_80135540");
    s32 func_80135584(const char* name) asm("func_80135584");
    Unk_80134CFC* func_801355A4(u32 index) asm("func_801355A4");
    static s32 func_801357CC() asm("func_801357CC");
    s32 func_801357DC() asm("func_801357DC");
    u32 func_801357E8() asm("func_801357E8");
    u32 func_801357F4() asm("func_801357F4");
};
SIZE_ASSERT(Unk_80129ED0, 0x33C);

#endif
