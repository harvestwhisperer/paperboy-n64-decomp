#ifndef UNK_80129F60_H
#define UNK_80129F60_H

// The vtable stays asm (INCLUDE_RODATA in tu_FE010, before the float literals of the functions
// after it): this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/unk_800B7570.h"

// tu_FE010's menu item (vtable D_80129F60, constructor func_80135F44, destructor func_80135F20;
// 0x190 bytes): a slider. `value` (0..100, 50 at first) moves by `step` every update and picks
// the frame of the model's animation 0x4D (value / 100 of its length); the caption is drawn
// larger while the item has the focus. tu_FF430 and tu_107570 derive from it.
class Unk_80129F60 : public Unk_800B7570 {
  public:
    /* 0x184 */ s8 value;   // 0..100
    /* 0x185 */ s8 step;    // added to `value` every update
    /* 0x188 */ s32 changed; // pose the model at the next update even if `step` is 0
    /* 0x18C */ s32 focused;

    Unk_80129F60() asm("func_80135F44");
    virtual ~Unk_80129F60();
    void vfunc24() asm("func_80135F88");
    void vfunc26(s32 dt) asm("func_80135FA4");
    s32 vfunc27() asm("func_80136034");
    void vfunc57() asm("func_80135FF0");
    void vfunc60() asm("func_80135EE8");
    void vfunc61() asm("func_80135EE0");
    void vfunc62() asm("func_80135ED8");
    s32 vfunc63() asm("func_80136128");
    s32 vfunc65() asm("func_80136120");
    void vfunc64() asm("func_80136118");
    void vfunc66() asm("func_80136110");
    s32 vfunc69() asm("func_80136108");
    void vfunc70() asm("func_80136100");
    s32 vfunc67() asm("func_801360F8");
    void vfunc68() asm("func_801360F0");
    void vfunc71() asm("func_801360E8");
    void vfunc72() asm("func_801360E0");
    void vfunc73() asm("func_801360D8");
    void vfunc74() asm("func_801360D0");

    void func_80135CE0() asm("func_80135CE0");          // steps the value, poses the model
    u8 func_80135E84() asm("func_80135E84");            // the value
    void func_80135E90(s8 value) asm("func_80135E90");  // sets the value
    void func_80135EA0() asm("func_80135EA0");          // adds the step, clamps to 0..100
    s8 func_801360C4() asm("func_801360C4");            // the step
    void func_80136130(s8 step) asm("func_80136130");   // sets the step
};
SIZE_ASSERT(Unk_80129F60, 0x190);

#endif
