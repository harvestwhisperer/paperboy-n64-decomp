#ifndef UI_CAPTION_H
#define UI_CAPTION_H

// The vtable stays asm (INCLUDE_RODATA in ui_caption): the compiler does not emit it where the
// ROM has it. This keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/ui_element.h"

// ui_caption's menu item (vtable _vt.9UiCaption, constructor __9UiCaption, destructor _._9UiCaption):
// a caption that blinks (on/off times) or scrolls between two heights, for a time, after a
// delay. Its properties block is type 5 (ObjectRecord_Props5).
class UiCaption : public UiElement {
  public:
    /* 0x184 */ s32 shown;
    /* 0x188 */ s32 timer;
    /* 0x18C */ f32 pos;
    /* 0x190 */ f32 delay;
    /* 0x194 */ s32 elapsed;

    UiCaption();
    virtual ~UiCaption();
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
    void vfunc71() asm("func_800E9DDC");
    void vfunc72() asm("func_800E9DD4");
    void vfunc73() asm("func_800E9DCC");
    void vfunc74() asm("func_800E9DC4");

    void updateBlink(s32 dt, ObjectRecord_Props5* desc); // blinks
    void updateScroll(s32 dt, ObjectRecord_Props5* desc); // scrolls
    void setElapsed(s32 elapsed);
};
SIZE_ASSERT(UiCaption, 0x198);

#endif
