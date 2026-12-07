#ifndef CONTROLLER_PAK_MENU_H
#define CONTROLLER_PAK_MENU_H

// The vtable stays asm (INCLUDE_RODATA in controller_pak_menu): compiled, it would follow literals that
// come after it in the ROM. This keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/ui_element.h"

struct PakFileSystem;
class TextRenderer;

// A note of the Controller Pak as the menu lists it.
struct ControllerPakMenu_Entry {
    /* 0x00 */ char name[0x20]; // "EMPTY" when the slot is free
    /* 0x20 */ u8 pages;
};

// controller_pak_menu's menu item, the CONTROLLER PAK MENU (vtable _vt.17ControllerPakMenu, constructor __17ControllerPakMenu,
// destructor _._17ControllerPakMenu; 0x3A8 bytes, made by the UI hub's makePakMenu): the pak's 16
// notes and free pages, a cursor, and the delete dialogue ("MCB7"/"MCB6" are its buttons,
// "MCB0" the menu's).
class ControllerPakMenu : public UiElement {
  public:
    /* 0x184 */ ControllerPakMenu_Entry entries[16];
    /* 0x394 */ u8 cursor;
    /* 0x395 */ u8 freePages;
    /* 0x398 */ s32 unk398;
    /* 0x39C */ s32 refresh; // read the pak's notes at the next update
    /* 0x3A0 */ s32 state;   // -1 none, 0 "Delete file?", 1 confirm, 2 aborted, 3 deleted
    /* 0x3A4 */ s32 unk3A4;

    ControllerPakMenu();
    virtual ~ControllerPakMenu();
    s32 render();
    void focusIn();
    s32 pressDown();
    s32 pressUp();
    void select();
    void release();
    void advance(s32 dt);
    void reset();
    void vfunc74() asm("func_800E75C8");
    void vfunc73() asm("func_800E75D0");
    void vfunc72() asm("func_800E75D8");
    void vfunc71() asm("func_800E75E0");
    void releaseUp();
    void releaseDown();
    void releaseLeft();
    void releaseRight();
    s32 pressLeft();
    s32 pressRight();
    void focusOut();

    void drawDialogue();                    // draws the dialogue
    void readNotes(PakFileSystem* pak);   // reads the notes
    void deleteNote();                    // asks, then deletes
    void showDeleteButtons();
    void abortDelete();                    // aborts the delete
    void hideDeleteButtons();                    // hides the buttons
    void drawFreePages(TextRenderer* text); // draws the free pages
    void setState(s32 state);
};
SIZE_ASSERT(ControllerPakMenu, 0x3A8);

#endif
