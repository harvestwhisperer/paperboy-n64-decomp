#ifndef UNK_800B7570_H
#define UNK_800B7570_H

#include "common.h"
#include "types/unk_800B9300.h"

// tu_AFA30's class (vtable D_800B7570, constructor func_800E7A84, destructor func_800E7A60): the
// abstract base of the menu and HUD items (tu_9F5C0, tu_9F7C0, tu_AEDE0, tu_B13E0, tu_B1680,
// tu_B1CC0, seg3's front-end items). Its unk6C is the item's description: eleven 5-byte object
// names first (func_800E7650 looks them up and keeps the objects in unk158), then data each
// subclass reads its own way. Stand-in: the slots from the ROM's vtables and the members
// tu_B1680/tu_B1CC0/tu_B13E0 use; tu_AFA30's owner holds the rest.
class Unk_800B7570 : public Unk_800B9300 {
  public:
    /* 0x14C */ s32 unk14C;
    /* 0x150 */ s32 unk150;
    /* 0x154 */ u8 pad154[4];
    /* 0x158 */ Unk_800B8BC8* unk158[11];

    Unk_800B7570() asm("func_800E7A84");
    virtual ~Unk_800B7570();
    void vfunc24() asm("func_800E7C94");
    void vfunc26(s32 dt) asm("func_800E7CB0");
    s32 vfunc27() asm("func_800E7AE0");
    void vfunc57() asm("func_800E7CCC");
    virtual void vfunc60() = 0;
    virtual void vfunc61() = 0;
    virtual void vfunc62() = 0;
    virtual s32 vfunc63() = 0;
    virtual void vfunc64() = 0;
    virtual s32 vfunc65() = 0;
    virtual void vfunc66() = 0;
    virtual s32 vfunc67() = 0;
    virtual void vfunc68() = 0;
    virtual s32 vfunc69() = 0;
    virtual void vfunc70() = 0;
    virtual void vfunc71() = 0;
    virtual void vfunc72() = 0;
    virtual void vfunc73() = 0;
    virtual void vfunc74() = 0;
    virtual void vfunc75() asm("func_800E7C0C");
    virtual void vfunc76() asm("func_800E7B84");

    Unk_800B8BC8* func_800E7650(s32 index) asm("func_800E7650");
    void func_800E7730(const char* text, f32 spacing) asm("func_800E7730");
    char* func_800E79BC() asm("func_800E79BC");
};
SIZE_ASSERT(Unk_800B7570, 0x184);

#endif
