#ifndef MENU_NAME_ENTRY_H
#define MENU_NAME_ENTRY_H

// The vtable stays asm (INCLUDE_RODATA in menu_name_entry): it keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/ui_element.h"

// menu_name_entry's menu item (vtable D_8012A510, constructor func_80136F20, destructor func_80136EFC;
// 0x1A4 bytes, the UI hub's kind 3, made by makeNameEntry): the name-entry screen's text field
// and its keys. A key (one with a link 8, the field) adds its caption to the field when pressed
// (vfunc62): "\x27" deletes a letter, "\x26" adds a space, " END" ends the entry
// (finishEntry); a caption "\xNN" is drawn as the character of decimal code NN. The field
// draws `name`.
class MenuNameEntry : public UiElement {
  public:
    /* 0x184 */ char name[10];  // what has been entered
    /* 0x18E */ char name2[10];
    /* 0x198 */ u8 len;         // letters in `name`
    /* 0x19C */ s32 unk19C;
    /* 0x1A0 */ s32 focused;

    MenuNameEntry();
    virtual ~MenuNameEntry();
    void release();
    void advance(s32 dt);
    s32 render();
    void reset();
    void focusIn();
    void focusOut();
    void select();
    s32 pressRight();
    s32 pressLeft();
    void releaseRight();
    void releaseLeft();
    s32 pressDown();
    void releaseDown();
    s32 pressUp();
    void releaseUp();
    void vfunc71() asm("func_801370D0");
    void vfunc72() asm("func_801370C8");
    void vfunc73() asm("func_801370C0");
    void vfunc74() asm("func_801370B8");

    void finishEntry();                    // ends the entry
    void decLength();                    // one letter less
    void func_80136D84(const char* text) asm("func_80136D84");    // sets name2
    void setName(const char* text);    // sets name
    void deleteLetter();                    // deletes the last letter
    void appendText(const char* text);    // appends (up to 10 letters)
    char* getCaption();                   // the caption
    void func_80137080() asm("func_80137080");
    void func_80137088() asm("func_80137088");
    u8 getLength();                      // len
    char* getName();                   // name
    void incLength();                    // one letter more
};
SIZE_ASSERT(MenuNameEntry, 0x1A4);

#endif
