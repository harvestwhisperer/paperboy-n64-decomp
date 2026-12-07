#ifndef UI_TITLE_SCREEN_H
#define UI_TITLE_SCREEN_H

// The vtable stays asm (INCLUDE_RODATA in ui_title_screen, before the float literals of the
// functions after it): this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/gol_camera_base.h"
#include "types/ui_element.h"

// ui_title_screen: the title screen's element (vtable D_8012B938, constructor func_8013C454, made by
// UiManager::makeTitleFlight): it flies the menu camera from the level's start view
// (gWorldLevelDb's eye, target and up) while turning the scene round `axis` by `angle` until the
// view has faced forward six times, closing the camera window to its final size; then it
// starts music track 0x38. After two seconds it shows "%VABT:GO", and while no Rumble Pak is
// found (gInputRouter->hasRumblePak, polled each second) "If Using a Rumble Pak%Cinsert it now".
class UiTitleScreen : public UiElement {
  public:
    /* 0x184 */ u8 pad184[4];
    /* 0x188 */ Vec3f eye;
    /* 0x194 */ Vec3f startEye;
    /* 0x1A0 */ Vec3f unk1A0;
    /* 0x1AC */ f32 unk1AC;      // 0.05
    /* 0x1B0 */ Vec3f axis;      // the camera's up
    /* 0x1BC */ Vec3f target;
    /* 0x1C8 */ Vec3f startTarget;
    /* 0x1D4 */ f32 angle;       // the scene's turn
    /* 0x1D8 */ CameraWindow window;
    /* 0x1E8 */ s32 unk1E8;
    /* 0x1EC */ s32 done;        // the window has reached its size
    /* 0x1F0 */ s32 prompt;      // "%VABT:GO" and the Rumble Pak prompt are up
    /* 0x1F4 */ s32 timer;       // ms until the prompt
    /* 0x1F8 */ s32 turning;
    /* 0x1FC */ s32 showTitle;   // draws gHeadlineDb's title
    /* 0x200 */ u32 facings;     // times the view faced forward
    /* 0x204 */ s32 rumbleTimer; // ms since the Rumble Pak was last looked for
    /* 0x208 */ s32 rumble;      // a Rumble Pak is in
    /* 0x20C */ s32 musicStarted;

    UiTitleScreen();
    virtual ~UiTitleScreen();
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
    void vfunc71() asm("func_8013C638");
    void vfunc72() asm("func_8013C630");
    void vfunc73() asm("func_8013C628");
    void vfunc74() asm("func_8013C620");

    void placeCamera();
    void skipFlight();
    void drawLevelObjects();
    void drawElements();
    s32 isDone();
};
SIZE_ASSERT(UiTitleScreen, 0x210);

#endif
