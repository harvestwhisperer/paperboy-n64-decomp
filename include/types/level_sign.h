#ifndef LEVEL_SIGN_H
#define LEVEL_SIGN_H

// The vtable stays asm (INCLUDE_RODATA in level_sign): it keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/ui_element.h"
#include "types/vector.h"

class LevelSlotFlags;
class LevelRecord;
class LevelInfo;

// level_sign's menu item (vtable D_8012AC58, constructor func_80139A14, destructor func_801399F0;
// 0x190 bytes, made by the UI hub's makeLevelSign): a level's sign on the level-select screen.
// While shown it draws the level's name, its medal ("BRONZE"/"SILVER"/"GOLD"), the points it
// still needs or its "TOTAL"/"of %d" counts and "LEVEL COMPLETE!", the arrows to the
// neighbouring levels ("LRAR"/"LGAR"/"RRAR"/"RGAR", links 6 and 7) and its button prompts;
// the actions turn to a neighbour (playing one of four turn animations, gLevelSignTurn) or start
// the level (vfunc62).
class LevelSign : public UiElement {
  public:
    /* 0x184 */ s32 shown;    // the sign is the shown one
    /* 0x188 */ s32 turning;  // a turn animation is playing
    /* 0x18C */ s32 unk18C;

    LevelSign();
    virtual ~LevelSign();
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
    void vfunc71() asm("func_80139DAC");
    void vfunc72() asm("func_80139DA4");
    void vfunc73() asm("func_80139D9C");
    void vfunc74() asm("func_80139D94");

    void drawArrows();  // the arrows and the points still needed
    void drawMedal();  // the medal
    void drawCounts(LevelSlotFlags* save, LevelRecord* rec, LevelInfo* level, s32 index);                   // the counts, "LEVEL COMPLETE!"
    void drawScore(LevelRecord* rec); // "SCORE"/"TOTAL"
    void drawInfoPanel(UiElement* info, s8 index); // the info panel
    void findNextLocked();  // finds the first level not yet open
    static void setTextScale();
    void func_80139A7C() asm("func_80139A7C");
    void updateArrows(s32 dt);
    static void placeSbhp(Vec3f* pos);
    void func_80139BF4() asm("func_80139BF4");
    void drawName(const char* text);
    void func_80139C90() asm("func_80139C90");
    static void clearPromptTimers();
    static char* getNextLevelName();
    static void setNextLevelName(const char* name);
    static s32 func_80139D74() asm("func_80139D74");
    static s8 getNextLevel();
};
SIZE_ASSERT(LevelSign, 0x190);

#endif
