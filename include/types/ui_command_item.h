#ifndef UI_COMMAND_ITEM_H
#define UI_COMMAND_ITEM_H

// The vtable stays asm (INCLUDE_RODATA in ui_command_item, after the float literals): this keeps the
// compiler from emitting it, so every body is ordinary, in ROM order.
#pragma interface

#include "common.h"
#include "types/ui_element.h"

// ui_command_item's menu item (vtable _vt.13UiCommandItem, constructor __13UiCommandItem, destructor _._13UiCommandItem),
// the base of ui_option_item's: a named command button. Its actions run the UI commands of its
// name (gUiCommandRegistry, kinds 0x58 select, 0x5D right, 0x5E left, 0x7A focus, 0x98 every frame)
// and play the menu sounds; focus plays the model's highlight animations.
class UiCommandItem : public UiElement {
  public:
    /* 0x184 */ s32 focused; // set by focusIn, cleared by focusOut; select only acts while set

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
