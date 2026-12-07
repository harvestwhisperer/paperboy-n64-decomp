#ifndef UNK_800B72C0_H
#define UNK_800B72C0_H

// The vtable stays asm (INCLUDE_RODATA in tu_AEDE0) until the class's constructor, destructor
// and vtable carry their mangled names: this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/unk_800B7570.h"

struct Unk_800051A0;
class Unk_801158A8;

// A note of the Controller Pak as the menu lists it.
struct Unk_800B72C0_Entry {
    /* 0x00 */ char name[0x20]; // "EMPTY" when the slot is free
    /* 0x20 */ u8 pages;
};

// tu_AEDE0's menu item, the CONTROLLER PAK MENU (vtable _vt.12Unk_800B72C0, constructor __12Unk_800B72C0,
// destructor _._12Unk_800B72C0; 0x3A8 bytes, made by the UI hub's func_800DF69C): the pak's 16
// notes and free pages, a cursor, and the delete dialogue ("MCB7"/"MCB6" are its buttons,
// "MCB0" the menu's).
class Unk_800B72C0 : public Unk_800B7570 {
  public:
    /* 0x184 */ Unk_800B72C0_Entry entries[16];
    /* 0x394 */ u8 cursor;
    /* 0x395 */ u8 freePages;
    /* 0x398 */ s32 unk398;
    /* 0x39C */ s32 refresh; // read the pak's notes at the next update
    /* 0x3A0 */ s32 state;   // -1 none, 0 "Delete file?", 1 confirm, 2 aborted, 3 deleted
    /* 0x3A4 */ s32 unk3A4;

    Unk_800B72C0() asm("__12Unk_800B72C0");
    virtual ~Unk_800B72C0();
    s32 vfunc27() asm("func_800E6A00");
    void vfunc60() asm("func_800E7140");
    s32 vfunc69() asm("func_800E72FC");
    s32 vfunc67() asm("func_800E7318");
    void vfunc62() asm("func_800E7330");
    void vfunc24() asm("func_800E73C4");
    void vfunc26(s32 dt) asm("func_800E73E0");
    void vfunc57() asm("func_800E7548");
    void vfunc74() asm("func_800E75C8");
    void vfunc73() asm("func_800E75D0");
    void vfunc72() asm("func_800E75D8");
    void vfunc71() asm("func_800E75E0");
    void vfunc68() asm("func_800E75E8");
    void vfunc70() asm("func_800E75F0");
    void vfunc66() asm("func_800E75F8");
    void vfunc64() asm("func_800E7600");
    s32 vfunc65() asm("func_800E7608");
    s32 vfunc63() asm("func_800E7610");
    void vfunc61() asm("func_800E7618");

    void func_800E6BBC() asm("func_800E6BBC");                    // draws the dialogue
    void func_800E6E74(Unk_800051A0* pak) asm("func_800E6E74");   // reads the notes
    void func_800E6FF8() asm("func_800E6FF8");                    // asks, then deletes
    void func_800E716C() asm("func_800E716C");
    void func_800E7214() asm("func_800E7214");                    // aborts the delete
    void func_800E72A8() asm("func_800E72A8");                    // hides the buttons
    void func_800E74C4(Unk_801158A8* text) asm("func_800E74C4"); // draws the free pages
    void func_800E75C0(s32 state) asm("func_800E75C0");
};
SIZE_ASSERT(Unk_800B72C0, 0x3A8);

#endif
