#ifndef UNK_800B7570_H
#define UNK_800B7570_H

// The vtable stays asm (INCLUDE_RODATA in tu_AFA30, between the strings and the float literals):
// this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/unk_800B9300.h"

// Slots of Unk_800B7570::links: the elements a menu item leads to, found by name on first use.
#define UI_LINK_NEXT 1  // the next element of the same screen
#define UI_LINK_BACK 2  // the screen the "back" action opens
#define UI_LINK_CHILD 3 // the element group shown with this one
#define UI_LINK_COUNT 11

// A UI element's properties block (Unk_800B8BC8::props): the names of up to eleven linked
// elements, then the element's text.
struct Unk_800B7570_Props {
    /* 0x00 */ char links[UI_LINK_COUNT][5];
    /* 0x37 */ char text[0x50 - 0x37];
    /* 0x50 */ s32 hidden;
    /* 0x54 */ s32 unk54;
    /* 0x58 */ u8 pad58[0x6C - 0x58];
    /* 0x6C */ char unk6C[1];
};

// tu_AFA30: a menu screen's element (constructor __12Unk_800B7570, vtable _vt.12Unk_800B7570): the base
// of the menu items of tu_9F5C0, tu_9F7C0, tu_9FDA0, tu_AEDE0, tu_B1680, tu_B1CC0 and seg3.
// Its properties block (props, Unk_800B7570_Props) names up to eleven linked elements;
// tu_A2C70's screen manager walks a screen's elements through links[UI_LINK_NEXT] and routes
// the pad's actions to the focused one through the virtuals from vfunc60 on.
class Unk_800B7570 : public Unk_800B9300 {
  public:
    /* 0x14C */ s32 unk14C;
    /* 0x150 */ char unk150[8];
    /* 0x158 */ Unk_800B7570* links[UI_LINK_COUNT];

    Unk_800B7570() asm("__12Unk_800B7570");
    virtual ~Unk_800B7570();
    virtual void vfunc24() asm("func_800E7C94");
    virtual void vfunc26(s32 steps) asm("func_800E7CB0");
    virtual s32 vfunc27() asm("func_800E7AE0");
    virtual void vfunc57() asm("func_800E7CCC");
    virtual void vfunc60() = 0; // gains the focus
    virtual void vfunc61() = 0; // loses the focus
    virtual void vfunc62() = 0; // action 0
    virtual s32 vfunc63() = 0;  // action 3: nonzero moves the focus to links[7]
    virtual void vfunc64() = 0; // action 4
    virtual s32 vfunc65() = 0;  // action 1: nonzero moves the focus to links[6]
    virtual void vfunc66() = 0; // action 2
    virtual s32 vfunc67() = 0;  // action 5: nonzero moves the focus to links[4]
    virtual void vfunc68() = 0; // action 6
    virtual s32 vfunc69() = 0;  // action 7: nonzero moves the focus to links[5]
    virtual void vfunc70() = 0; // action 8
    virtual void vfunc71() = 0; // action 11
    virtual void vfunc72() = 0; // action 13
    virtual void vfunc73() = 0; // action 15
    virtual void vfunc74() = 0; // action 17
    virtual void vfunc75() asm("func_800E7C0C");
    virtual void vfunc76() asm("func_800E7B84");

    Unk_800B7570* func_800E7650(s32 slot) asm("func_800E7650");
    void func_800E7730(const char* text, f32 lineHeight) asm("func_800E7730");
    void func_800E787C(const char* name) asm("func_800E787C");
    void func_800E78D8() asm("func_800E78D8");
    void func_800E7918() asm("func_800E7918");
    void func_800E7958(Vec3f* v) asm("func_800E7958");
    void func_800E7974(Vec3f* out) asm("func_800E7974");
    void func_800E7990(s32 value) asm("func_800E7990");
    void func_800E7998(u8* rgba) asm("func_800E7998");
    Unk_800B7570_Props* func_800E79BC() asm("func_800E79BC");
    s32 func_800E79C8() asm("func_800E79C8");
    s32 func_800E7A04() asm("func_800E7A04");
    void func_800E7A18() asm("func_800E7A18");
    void func_800E7A40() asm("func_800E7A40");
    void func_800E7AFC(s32 id) asm("func_800E7AFC");
};
SIZE_ASSERT(Unk_800B7570, 0x184);

#endif
