#ifndef UI_VERTICAL_SLIDER_H
#define UI_VERTICAL_SLIDER_H

// The vtable stays asm (INCLUDE_RODATA in ui_vertical_slider): it keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/menu_slider.h"

// ui_vertical_slider's slider (vtable D_8012C538, constructor func_8013F3F4, destructor func_8013F3D0;
// 0x190 bytes, made by the UI hub's makeSlider): action 5 moves the value up and action 7
// down (`step` +1/-1); actions 6 and 8 stop it and report the value (events 0x5B/0x5C).
class UiVerticalSlider : public MenuSlider {
  public:
    UiVerticalSlider();
    virtual ~UiVerticalSlider();
    void release();
    void advance(s32 dt);
    s32 render();
    void reset();
    void focusIn();
    void focusOut();
    s32 pressUp();
    void releaseUp();
    s32 pressDown();
    void releaseDown();
};
SIZE_ASSERT(UiVerticalSlider, 0x190);

#endif
