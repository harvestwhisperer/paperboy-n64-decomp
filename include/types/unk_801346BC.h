#ifndef UNK_801346BC_H
#define UNK_801346BC_H

#include "common.h"

class Unk_8013419C;
class GolMaterial;
class GolRenderDevice;
struct GolCameraBase;

// seg3's fade pool (tu_FC500): the cinema player (tu_F5C80) owns one, sizes it, updates and draws
// it; Unk_80129D60 elements start and stop its fades (Unk_8013419C).
class Unk_801346BC {
  public:
    /* 0x00 */ Unk_8013419C* fades;  // new[]
    /* 0x04 */ u32 count;

    Unk_801346BC() asm("func_801346BC");
    ~Unk_801346BC();  // func_80134678

    void func_801341D0(s32 count) asm("func_801341D0");
    void func_80134338() asm("func_80134338");
    void func_801343A8(GolRenderDevice* dev) asm("func_801343A8");
    void func_80134428(s32 dt) asm("func_80134428");
    s32 func_801344A8() asm("func_801344A8");
    void func_801344F0(Unk_8013419C* fade) asm("func_801344F0");
    Unk_8013419C* func_80134520(u32 duration, s32 fadeIn, GolMaterial* material, GolCameraBase* camera) asm("func_80134520");
    void func_801345B8() asm("func_801345B8");
};
SIZE_ASSERT(Unk_801346BC, 0x8);

#endif
