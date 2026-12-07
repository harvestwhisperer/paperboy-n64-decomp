#ifndef UI_COMMAND_ITEM_H
#define UI_COMMAND_ITEM_H

#include "common.h"
#include "types/ui_element.h"

// ui_command_item's menu item (vtable _vt.13UiCommandItem, constructor __13UiCommandItem, destructor _._13UiCommandItem),
// the base of ui_option_item's. Stand-in: the slots from the ROM's vtables and what ui_option_item uses;
// ui_command_item's owner holds the rest.
class UiCommandItem : public UiElement {
  public:
    /* 0x184 */ s32 unk184;

    UiCommandItem();
    virtual ~UiCommandItem();
    void release();
    void advance(s32 dt);
    s32 render();
    void reset();
    void focusIn();
    void focusOut();
    void select();
    s32 pressRight();
    void releaseRight();
    s32 pressLeft();
    void releaseLeft();
    s32 pressUp();
    void releaseUp();
    s32 pressDown();
    void releaseDown();
    void vfunc71() asm("func_800D7994");
    void vfunc72() asm("func_800D798C");
    void vfunc73() asm("func_800D7984");
    void vfunc74() asm("func_800D797C");
};
SIZE_ASSERT(UiCommandItem, 0x188);

#endif
