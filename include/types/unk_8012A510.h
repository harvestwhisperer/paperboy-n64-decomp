#ifndef UNK_8012A510_H
#define UNK_8012A510_H

// The vtable stays asm (INCLUDE_RODATA in tu_FE880): it keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/unk_800B7570.h"

// tu_FE880's menu item (vtable D_8012A510, constructor func_80136F20, destructor func_80136EFC;
// 0x1A4 bytes, the UI hub's kind 3, made by func_800DF25C): the name-entry screen's text field
// and its keys. A key (one with a link 8, the field) adds its caption to the field when pressed
// (vfunc62): "\x27" deletes a letter, "\x26" adds a space, " END" ends the entry
// (func_80136910); a caption "\xNN" is drawn as the character of decimal code NN. The field
// draws `name`.
class Unk_8012A510 : public Unk_800B7570 {
  public:
    /* 0x184 */ char name[10];  // what has been entered
    /* 0x18E */ char name2[10];
    /* 0x198 */ u8 len;         // letters in `name`
    /* 0x19C */ s32 unk19C;
    /* 0x1A0 */ s32 focused;

    Unk_8012A510() asm("func_80136F20");
    virtual ~Unk_8012A510();
    void vfunc24() asm("func_80136FC0");
    void vfunc26(s32 dt) asm("func_80136FDC");
    s32 vfunc27() asm("func_80136644");
    void vfunc57() asm("func_8013700C");
    void vfunc60() asm("func_80136550");
    void vfunc61() asm("func_80136E50");
    void vfunc62() asm("func_80136790");
    s32 vfunc63() asm("func_80136F68");
    s32 vfunc65() asm("func_80136F70");
    void vfunc64() asm("func_801370F0");
    void vfunc66() asm("func_801370E8");
    s32 vfunc69() asm("func_80136F80");
    void vfunc70() asm("func_801370E0");
    s32 vfunc67() asm("func_80136F78");
    void vfunc68() asm("func_801370D8");
    void vfunc71() asm("func_801370D0");
    void vfunc72() asm("func_801370C8");
    void vfunc73() asm("func_801370C0");
    void vfunc74() asm("func_801370B8");

    void func_80136910() asm("func_80136910");                    // ends the entry
    void func_80136D6C() asm("func_80136D6C");                    // one letter less
    void func_80136D84(const char* text) asm("func_80136D84");    // sets name2
    void func_80136DA0(const char* text) asm("func_80136DA0");    // sets name
    void func_80136DBC() asm("func_80136DBC");                    // deletes the last letter
    void func_80136DE4(const char* text) asm("func_80136DE4");    // appends (up to 10 letters)
    char* func_80136E44() asm("func_80136E44");                   // the caption
    void func_80137080() asm("func_80137080");
    void func_80137088() asm("func_80137088");
    u8 func_80137094() asm("func_80137094");                      // len
    char* func_801370A0() asm("func_801370A0");                   // name
    void func_801370A8() asm("func_801370A8");                    // one letter more
};
SIZE_ASSERT(Unk_8012A510, 0x1A4);

#endif
