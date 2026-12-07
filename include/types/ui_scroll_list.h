#ifndef UI_SCROLL_LIST_H
#define UI_SCROLL_LIST_H

// The vtable stays asm (INCLUDE_RODATA in ui_scroll_list, before the float literals of the
// functions after it): this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/ui_element.h"

// ui_scroll_list: a scrolling list of captions (vtable D_8012AF28, constructor func_8013AC24, made by
// UiManager::makeCaptionList): its items are the element chain under links[UI_LINK_CHILD],
// `rows` of them shown at a time, `spacing` apart; up/down (vfunc67/vfunc69) move the
// selection and scroll, and the "SCUA"/"SCDA" arrows show whether there is more above or
// below. Its properties block is type 3 (spacing at 0x54, rows at 0x58).
class UiScrollList : public UiElement {
  public:
    /* 0x184 */ u8 selected;
    /* 0x185 */ u8 count;   // items with a caption
    /* 0x186 */ u8 top;     // the first item shown
    /* 0x187 */ u8 bottom;  // the last item shown
    /* 0x188 */ f32 spacing;

    UiScrollList();
    virtual ~UiScrollList();
    void release();
    void advance(s32 steps);
    s32 render();
    void reset();
    void focusIn();
    void focusOut();
    void select();
    s32 pressRight();
    void releaseRight();
    s32 pressLeft();
    void releaseLeft();
    s32 pressUp(); // up
    void releaseUp();
    s32 pressDown(); // down
    void releaseDown();
    void vfunc71() asm("func_8013ADD0");
    void vfunc72() asm("func_8013ADC8");
    void vfunc73() asm("func_8013ADC0");
    void vfunc74() asm("func_8013ADB8");

    void updateScrollArrows();
    void scrollItems(s8 dir);
    void insertItem(u8 index, s32 kind, const char* desc, const char* name, const char* link8);
    void removeItem(s8 index);
    UiElement* getItem(s8 index);
    void placeItems(f32 y);
    s32 isItemShown(u8 index);
    u8 getRowsShown();
    f32 getRowSpacing();
    u8 getItemCount();
    u8 getSelected();
};
SIZE_ASSERT(UiScrollList, 0x18C);

#endif
