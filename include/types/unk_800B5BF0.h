#ifndef UNK_800B5BF0_H
#define UNK_800B5BF0_H

#include "common.h"
#include "types/unk_800B7570.h"

// tu_9F7C0's menu item (vtable _vt.12Unk_800B5BF0, constructor __12Unk_800B5BF0, destructor _._12Unk_800B5BF0),
// the base of tu_B13E0's. Stand-in: the slots from the ROM's vtables and what tu_B13E0 uses;
// tu_9F7C0's owner holds the rest.
class Unk_800B5BF0 : public Unk_800B7570 {
  public:
    /* 0x184 */ s32 unk184;

    Unk_800B5BF0() asm("__12Unk_800B5BF0");
    virtual ~Unk_800B5BF0();
    void vfunc24() asm("func_800D78A0");
    void vfunc26(s32 dt) asm("func_800D78BC");
    s32 vfunc27() asm("func_800D73E0");
    void vfunc57() asm("func_800D7928");
    void vfunc60() asm("func_800D74E4");
    void vfunc61() asm("func_800D77B4");
    void vfunc62() asm("func_800D75BC");
    s32 vfunc63() asm("func_800D7750");
    void vfunc64() asm("func_800D79B4");
    s32 vfunc65() asm("func_800D76EC");
    void vfunc66() asm("func_800D79AC");
    s32 vfunc67() asm("func_800D76BC");
    void vfunc68() asm("func_800D799C");
    s32 vfunc69() asm("func_800D768C");
    void vfunc70() asm("func_800D79A4");
    void vfunc71() asm("func_800D7994");
    void vfunc72() asm("func_800D798C");
    void vfunc73() asm("func_800D7984");
    void vfunc74() asm("func_800D797C");
};
SIZE_ASSERT(Unk_800B5BF0, 0x188);

#endif
