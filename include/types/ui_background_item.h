#ifndef UI_BACKGROUND_ITEM_H
#define UI_BACKGROUND_ITEM_H

#include "common.h"
#include "types/ui_element.h"

// ui_background_item's UI element (made by ui_manager's
// makeBackgroundItem): a screen's backdrop model. Drawing it sets the clear colour from its properties
// (type 7, ObjectRecord_Props7::color2); it takes no focus and ignores the pad (empty actions,
// the presses return 1).
class UiBackgroundItem : public UiElement {
  public:
    UiBackgroundItem();
    virtual ~UiBackgroundItem();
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
    s32 pressUp();
    void releaseUp();
    s32 pressDown();
    void releaseDown();
    void pressCLeft();
    void pressCUp();
    void pressCDown();
    void pressCRight();
};
SIZE_ASSERT(UiBackgroundItem, 0x184);

#endif
