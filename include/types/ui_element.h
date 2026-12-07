#ifndef UI_ELEMENT_H
#define UI_ELEMENT_H

// The vtable stays asm (INCLUDE_RODATA in ui_element, between the strings and the float literals):
// this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/scripted_object.h"
#include "types/unk_800F1B78_props.h"

// ui_element: a menu screen's element (constructor __9UiElement, vtable _vt.9UiElement): the base
// of the menu items of ui_background_item, ui_command_item, ui_commands, controller_pak_menu, ui_model_item, ui_caption and seg3.
// Its properties block (props) names up to eleven linked elements (UI_LINK_*);
// ui_manager's screen manager walks a screen's elements through links[UI_LINK_NEXT] and routes
// the pad's actions to the focused one through the virtuals from vfunc60 on.
class UiElement : public ScriptedObject {
  public:
    /* 0x14C */ s32 unk14C;
    /* 0x150 */ char unk150[8];
    /* 0x158 */ UiElement* links[UI_LINK_COUNT];

    UiElement();
    virtual ~UiElement();
    virtual void release();
    virtual void advance(s32 steps);
    virtual s32 render();
    virtual void reset();
    virtual void focusIn() = 0; // gains the focus
    virtual void focusOut() = 0; // loses the focus
    virtual void select() = 0; // action 0
    virtual s32 pressRight() = 0;  // action 3: nonzero moves the focus to links[7]
    virtual void releaseRight() = 0; // action 4
    virtual s32 pressLeft() = 0;  // action 1: nonzero moves the focus to links[6]
    virtual void releaseLeft() = 0; // action 2
    virtual s32 pressUp() = 0;  // action 5: nonzero moves the focus to links[4]
    virtual void releaseUp() = 0; // action 6
    virtual s32 pressDown() = 0;  // action 7: nonzero moves the focus to links[5]
    virtual void releaseDown() = 0; // action 8
    virtual void vfunc71() = 0; // action 11
    virtual void vfunc72() = 0; // action 13
    virtual void vfunc73() = 0; // action 15
    virtual void vfunc74() = 0; // action 17
    virtual void vfunc75() asm("func_800E7C0C");
    virtual void playIdleAnim();

    UiElement* getLink(s32 slot);
    void drawTextLines(const char* text, f32 lineHeight);
    void setCallerName(const char* name);
    void showAll();
    void hideAll();
    ObjectRecord_Props* getProps();
    s32 isListItem();
    s32 isList();
    void clearLinks();
    void playAnim(s32 id);
};
SIZE_ASSERT(UiElement, 0x184);

#endif
