#ifndef MENU_INPUT_H
#define MENU_INPUT_H

#include "common.h"
#include "types/input_handler.h"

class UiManager;

// The menus' input handler (menu_input): vfunc3 drains the input queue into the UI hub
// (gUiManager, handleAction) as navigation codes. Built by game_session (0x70 bytes).
class MenuInput : public InputHandler {
  public:
    /* 0x68 */ UiManager* unk68;
    /* 0x6C */ s32 unk6C;

    void reset();
    void clearState();
    s32 processEvents();
    void updateAnalog(s32 a);
    void vfunc5() asm("func_800D60D8");

    void func_800D6148(s32 value) asm("func_800D6148");
};
SIZE_ASSERT(MenuInput, 0x70);

#endif
