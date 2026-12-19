#ifndef UI_LEVEL_INTRO_H
#define UI_LEVEL_INTRO_H

#include "common.h"
#include "types/game.h"
#include "types/ui_element.h"

class LevelInfo;

// ui_level_intro: the level intro screen's element (made by UiManager::makeLevelIntro): draws the level's goal text (gLevelGoalTexts, one per level;
// "RACE TIME!...", "Collect fireflies!", ...), the "BY" character's caption from the level
// table, the gold/silver/bronze targets with the level's unit ("SECONDS", "FIREFLIES", ...),
// "%VABT:GO", and the route map's houses still to hit ("HIT %d" by the "MBOX" object) or
// "LEVEL COMPLETE! PLAY FOR HIGH SCORES!". Gaining the focus keeps some of the round's state
// (the map's placement: GameSubContext::mapAngle..miniMapOffset, RouteMap::mapOffset) and shows the map; action 0 (slot 62) hides
// it and sets gLevelIntroStartRequest, which makes the next draw set `started`.
class UiLevelIntro : public UiElement {
  public:
    /* 0x184 */ s32 focused;
    /* 0x188 */ s32 unk188;
    /* 0x18C */ s32 unk18C;              // 1000
    /* 0x190 */ s32 started;             // set by a draw after action 0
    /* 0x194 */ Vec3f mapEye;
    /* 0x1A0 */ f32 mapAngle;
    /* 0x1A4 */ Vec2f mapOffset;
    /* 0x1AC */ Vec3f miniMapOffset;
    /* 0x1B8 */ Vec3f mapScreenEye;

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
    void pressCLeft();
    void pressCUp();
    void pressCDown();
    void pressCRight();

    void drawHousesToHit(LevelInfo* level);
    void drawGoalAndTargets();
    void func_8013B6AC() asm("func_8013B6AC");
    s32 isStarted();
};
SIZE_ASSERT(UiLevelIntro, 0x1C4);

#endif
