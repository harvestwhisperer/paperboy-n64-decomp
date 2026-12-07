#ifndef UNK_8012AF28_H
#define UNK_8012AF28_H

// The vtable stays asm (INCLUDE_RODATA in tu_102110, before the float literals of the
// functions after it): this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/unk_800B7570.h"

// tu_102110: a scrolling list of captions (vtable D_8012AF28, constructor func_8013AC24, made by
// Unk_800B6950::func_800DF8BC): its items are the element chain under links[UI_LINK_CHILD],
// `rows` of them shown at a time, `spacing` apart; up/down (vfunc67/vfunc69) move the
// selection and scroll, and the "SCUA"/"SCDA" arrows show whether there is more above or
// below. Its properties block is type 3 (spacing at 0x54, rows at 0x58).
class Unk_8012AF28 : public Unk_800B7570 {
  public:
    /* 0x184 */ u8 selected;
    /* 0x185 */ u8 count;   // items with a caption
    /* 0x186 */ u8 top;     // the first item shown
    /* 0x187 */ u8 bottom;  // the last item shown
    /* 0x188 */ f32 spacing;

    Unk_8012AF28() asm("func_8013AC24");
    virtual ~Unk_8012AF28();
    void vfunc24() asm("func_8013AC70");
    void vfunc26(s32 steps) asm("func_8013AC8C");
    s32 vfunc27() asm("func_8013AB80");
    void vfunc57() asm("func_8013AD64");
    void vfunc60() asm("func_8013AB38");
    void vfunc61() asm("func_8013AB30");
    void vfunc62() asm("func_8013ADF8");
    s32 vfunc63() asm("func_8013AB00");
    void vfunc64() asm("func_8013ADF0");
    s32 vfunc65() asm("func_8013AAD0");
    void vfunc66() asm("func_8013ADE8");
    s32 vfunc67() asm("func_80139DE0"); // up
    void vfunc68() asm("func_8013ADD8");
    s32 vfunc69() asm("func_80139FD4"); // down
    void vfunc70() asm("func_8013ADE0");
    void vfunc71() asm("func_8013ADD0");
    void vfunc72() asm("func_8013ADC8");
    void vfunc73() asm("func_8013ADC0");
    void vfunc74() asm("func_8013ADB8");

    void func_80139EC8() asm("func_80139EC8");
    void func_8013A0D0(s8 dir) asm("func_8013A0D0");
    void func_8013A284(u8 index, s32 kind, const char* desc, const char* name, const char* link8)
        asm("func_8013A284");
    void func_8013A5B8(s8 index) asm("func_8013A5B8");
    Unk_800B7570* func_8013A938(s8 index) asm("func_8013A938");
    void func_8013A9B0(f32 y) asm("func_8013A9B0");
    s32 func_8013AAA8(u8 index) asm("func_8013AAA8");
    u8 func_8013ACBC() asm("func_8013ACBC");
    f32 func_8013ACCC() asm("func_8013ACCC");
    u8 func_8013ACF8() asm("func_8013ACF8");
    u8 func_8013ADAC() asm("func_8013ADAC");
};
SIZE_ASSERT(Unk_8012AF28, 0x18C);

#endif
