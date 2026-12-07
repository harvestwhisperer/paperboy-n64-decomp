#ifndef SOUND_MENU_SLIDER_H
#define SOUND_MENU_SLIDER_H

// The vtable stays asm (INCLUDE_RODATA in sound_menu_slider): it keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/menu_slider.h"

// sound_menu_slider's slider (vtable D_8012A7B8, constructor func_801374D4, destructor func_801374B0;
// 0x190 bytes, made by the UI hub's makeSoundSlider): the sound menu's "SDSE" and "SDM" sliders,
// placed on the skeleton root of the "SDRD" element ("SDM" also draws "BACK" there). Action 3
// moves the value up and action 1 down (`step` +1/-1, reported every update as event 0x5D/0x5E
// with the value); the other actions stop it and play gSfxPlayer's stopAll.
class SoundMenuSlider : public MenuSlider {
  public:
    SoundMenuSlider();
    virtual ~SoundMenuSlider();
    void release();
    void advance(s32 dt);
    s32 render();
    void reset();
    void focusIn();
    void focusOut();
    s32 pressRight();
    void releaseRight();
    s32 pressLeft();
    void releaseLeft();
    s32 pressUp();
    s32 pressDown();
};
SIZE_ASSERT(SoundMenuSlider, 0x190);

#endif
