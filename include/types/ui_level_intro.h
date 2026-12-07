#ifndef UI_LEVEL_INTRO_H
#define UI_LEVEL_INTRO_H

// The vtable stays asm (INCLUDE_RODATA in ui_level_intro): this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/game.h"
#include "types/ui_element.h"

class LevelInfo;

// Two words of the route map (RouteMap, at 0x648) that the level intro keeps.
struct UiLevelIntro_Pair {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ s32 unk4;
};

// ui_level_intro: the level intro screen's element (vtable D_8012B5E8, constructor func_8013B890,
// made by UiManager::makeLevelIntro): draws the level's goal text (gLevelGoalTexts, one per level;
// "RACE TIME!...", "Collect fireflies!", ...), the "BY" character's caption from the level
// table, the gold/silver/bronze targets with the level's unit ("SECONDS", "FIREFLIES", ...),
// "%VABT:GO", and the route map's houses still to hit ("HIT %d" by the "MBOX" object) or
// "LEVEL COMPLETE! PLAY FOR HIGH SCORES!". Gaining the focus keeps some of the round's state
// (GameSubContext 0x188..0x1AF, the map's 0x648) and shows the map; action 0 (slot 62) hides
// it and sets gLevelIntroStartRequest, which makes the next draw set `started`.
class UiLevelIntro : public UiElement {
  public:
    /* 0x184 */ s32 focused;
    /* 0x188 */ s32 unk188;
    /* 0x18C */ s32 unk18C;              // 1000
    /* 0x190 */ s32 started;             // set by a draw after action 0
    /* 0x194 */ GameSubContext_Sub unk194; // GameSubContext::unk18C
    /* 0x1A0 */ f32 unk1A0;              // GameSubContext::unk188
    /* 0x1A4 */ UiLevelIntro_Pair unk1A4; // the map's 0x648
    /* 0x1AC */ GameSubContext_Sub unk1AC; // GameSubContext::unk1A4
    /* 0x1B8 */ GameSubContext_Sub unk1B8; // GameSubContext 0x198

    UiLevelIntro();
    virtual ~UiLevelIntro();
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
    void vfunc71() asm("func_8013B6D4");
    void vfunc72() asm("func_8013B6CC");
    void vfunc73() asm("func_8013B6C4");
    void vfunc74() asm("func_8013B6DC");

    void drawHousesToHit(LevelInfo* level);
    void drawGoalAndTargets();
    void func_8013B6AC() asm("func_8013B6AC");
    s32 isStarted();
};
SIZE_ASSERT(UiLevelIntro, 0x1C4);

#endif
