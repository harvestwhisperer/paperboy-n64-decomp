#ifndef MENU_TEXT_SCROLLER_H
#define MENU_TEXT_SCROLLER_H

#include "common.h"
#include "types/ui_element.h"

// menu_text_scroller's menu item (0x198 bytes, made by the UI hub's makeScrollLines): text that scrolls up. Its properties block
// (type 6) holds the lines (ObjectRecord_Props6::entries, 0x20 bytes each) and their count; the
// lines fade out at the top and bottom of the window and the hub is told (handleAction) when
// the last one has gone.
class MenuTextScroller : public UiElement {
  public:
    /* 0x184 */ u32 first;      // the first line drawn
    /* 0x188 */ u32 count;      // the number of lines
    /* 0x18C */ f32 pos;        // the height of the first line
    /* 0x190 */ f32 lineHeight;
    /* 0x194 */ f32 end;        // `pos` at which the last line has left

    MenuTextScroller();
    virtual ~MenuTextScroller();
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
    void pressCLeft();
    void pressCUp();
    void pressCDown();
    void pressCRight();
};
SIZE_ASSERT(MenuTextScroller, 0x198);

#endif
