#ifndef MENU_SLIDER_H
#define MENU_SLIDER_H

// The vtable stays asm (INCLUDE_RODATA in menu_slider, before the float literals of the functions
// after it): this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/ui_element.h"

// menu_slider's menu item (vtable D_80129F60, constructor func_80135F44, destructor func_80135F20;
// 0x190 bytes): a slider. `value` (0..100, 50 at first) moves by `step` every update and picks
// the frame of the model's animation 0x4D (value / 100 of its length); the caption is drawn
// larger while the item has the focus. sound_menu_slider and ui_vertical_slider derive from it.
class MenuSlider : public UiElement {
  public:
    /* 0x184 */ s8 value;   // 0..100
    /* 0x185 */ s8 step;    // added to `value` every update
    /* 0x188 */ s32 changed; // pose the model at the next update even if `step` is 0
    /* 0x18C */ s32 focused;

    MenuSlider();
    virtual ~MenuSlider();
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
    void vfunc71() asm("func_801360E8");
    void vfunc72() asm("func_801360E0");
    void vfunc73() asm("func_801360D8");
    void vfunc74() asm("func_801360D0");

    void stepAndPose();          // steps the value, poses the model
    u8 getSliderValue();            // the value
    void setSliderValue(s8 value);  // sets the value
    void setSliderValue(u8 value) asm("setSliderValue__10MenuSliderSc"); // the callers' form
    void applyStep();          // adds the step, clamps to 0..100
    s8 getStep();            // the step
    void setStep(s8 step);   // sets the step
};
SIZE_ASSERT(MenuSlider, 0x190);

#endif
