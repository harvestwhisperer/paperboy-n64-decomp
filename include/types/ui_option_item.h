#ifndef UI_OPTION_ITEM_H
#define UI_OPTION_ITEM_H

// The vtable stays asm (INCLUDE_RODATA in ui_option_item): compiled, it would follow literals that
// come after it in the ROM. This keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/ui_command_item.h"

// ui_option_item's menu item (vtable _vt.12UiOptionItem, constructor __12UiOptionItem, destructor _._12UiOptionItem):
// an option that steps through its list when chosen; "Paperboy" and "Papergirl" select the
// player's character (setGirl). Its properties block is type 2
// (ObjectRecord_Props2).
class UiOptionItem : public UiCommandItem {
  public:
    UiOptionItem();
    virtual ~UiOptionItem();
    void select();
    void reset();
    s32 render();
    void advance(s32 dt);
    void release();
};

#endif
