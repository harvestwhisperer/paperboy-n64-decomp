#ifndef UI_MANAGER_H
#define UI_MANAGER_H

// The vtable stays asm (INCLUDE_RODATA in ui_manager): this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/object_table.h"
#include "types/vector.h"

class UiElement;
class ObjectNameTable;
class RoundHud;
class ObjectRecord;
struct InputRouter;

// The result code that ends an action table (pal has two more codes).
#if defined(VERSION_PAL)
#define UI_ACTIONS_END 0x70
#else
#define UI_ACTIONS_END 0x6E
#endif

// One entry of a screen manager's action tables (D_80128014..D_80128028, UI_ACTIONS_END ends a
// table): a result code, an element's name and the element, found by name when the table is
// chosen.
struct UiManager_Action {
    /* 0x0 */ s32 result;
    /* 0x4 */ const char* name;
    /* 0x8 */ UiElement* element;
};
SIZE_ASSERT(UiManager_Action, 0xC);

// ui_manager: the menu/HUD screen manager (constructor __9UiManager, one instance gUiManager):
// each game state makes one; it builds the UI's elements from the level data (buildElements),
// shows a screen's elements (a chain through links[UI_LINK_NEXT]) by its four-letter name
// (showScreen), routes the pad's actions to the focused element and draws the round's HUD
// (RoundHud). pal's is 4 bytes larger (a word at 0x12C).
class UiManager : public ObjectTable {
  public:
    /* 0x020 */ s32 unk20;
    /* 0x024 */ s32 actionCounts[6]; // entries of the action tables D_80128014..D_80128028
    /* 0x03C */ s32 result;
    /* 0x040 */ InputRouter* unk40; // gInputRouter
    /* 0x044 */ ObjectNameTable* names; // gObjectNameTable
    /* 0x048 */ UiElement* screen;  // first element of the shown screen
    /* 0x04C */ UiElement* focus;
    /* 0x050 */ UiElement* prevFocus;
    /* 0x054 */ UiElement* prevScreen;
    /* 0x058 */ RoundHud* hud;
    /* 0x05C */ UiElement* unk5C;
    /* 0x060 */ s32 unk60;
    /* 0x064 */ s32 unk64;
    /* 0x068 */ f32 unk68;
    /* 0x06C */ s32 unk6C;
    /* 0x070 */ s32 unk70;
    /* 0x074 */ s32 unk74;
    /* 0x078 */ s32 unk78;
    /* 0x07C */ s32 unk7C;
    /* 0x080 */ char unk80[0x9E - 0x80];
    /* 0x09E */ char unk9E[0xAA - 0x9E];
    /* 0x0AA */ char unkAA[0xB0 - 0xAA];
    /* 0x0B0 */ s32 unkB0;
    /* 0x0B4 */ s32 unkB4;
    /* 0x0B8 */ s32 unkB8;
    /* 0x0BC */ s32 unkBC;
    /* 0x0C0 */ s32 unkC0;
    /* 0x0C4 */ s32 unkC4;
    /* 0x0C8 */ s32 unkC8;
    /* 0x0CC */ char unkCC[0xD6 - 0xCC];
    /* 0x0D6 */ char unkD6[0xEC - 0xD6];
    /* 0x0EC */ Vec3f camForward;   // the HUD camera saved by saveCamera, set by setHudCamera
    /* 0x0F8 */ Vec3f camUp;
    /* 0x104 */ Vec3f camPos;
    /* 0x110 */ u8 pad110[0x128 - 0x110];
    /* 0x128 */ f32 camFar;
#if defined(VERSION_PAL)
    /* 0x12C */ s32 unk12C;
    /* 0x130 */ s32 timer;
#else
    /* 0x12C */ s32 timer;
#endif

    UiManager();
    virtual ~UiManager();
    virtual void update(s32 dt);
    virtual void draw();
    virtual void startObjects();

    void setHudCamera();
    UiElement* buildElements(ObjectRecord* desc, s32 a2);
    void showScreen(const char* name);
    s32 updateResult();
    void updateIntro(u32 dt);
    s32 findResult(UiElement* element);
    void handleAction(u32 action);
    void enterScreen(UiElement* screen);
    void showLevelSelect();
    void placeAtPlayer(UiElement* e, GameObject* anchor, f32 x, f32 y, f32 z) asm("placeAtPlayer");
    void setTrickScore(const char* text);
    void setTrickPoints(const char* text);
    void setTrickName(const char* text);
    void returnToLevelSelect();
    void setTimeValue(s32 value);
    UiElement* getChild(UiElement* e);
    UiElement* getList(UiElement* e);
    void enterScreenByName(const char* name);
    void moveFocus(UiElement* e);
    void hideScreen();
    void showScreenById(s32 id);
    void destroyElements();
    void usePaperActions();
    void usePreGameActions();
    void usePakCheckActions();
    void useCinemaActions();
    void useLevelActions();
    void useFrontEndActions();
    void setup();
    GameObject* findElement(const char* name);
    void hideScreenElements();
    void hideChain(UiElement* e);
    void hideElement(GameObject* e);
    void reshowScreen();
    void showChain(UiElement* e);
    void showElement(UiElement* e);
    void destroyElement(GameObject* e);
    UiElement* makeModelItem(ObjectRecord* desc);
    void addElement(ObjectRecord* desc, UiElement* e);
    UiElement* makeNameEntry(ObjectRecord* desc);
    UiElement* makeSlider(ObjectRecord* desc);
    UiElement* makeSoundSlider(ObjectRecord* desc);
    UiElement* makeOptionItem(ObjectRecord* desc);
    UiElement* makeLevelSign(ObjectRecord* desc);
    UiElement* func_800DF504(ObjectRecord* desc) asm("func_800DF504");
    UiElement* makeScrollLines(ObjectRecord* desc);
    UiElement* makeTitleFlight(ObjectRecord* desc);
    UiElement* makePakMenu(ObjectRecord* desc);
    UiElement* makeCaption(ObjectRecord* desc);
    UiElement* makeResults(ObjectRecord* desc);
    UiElement* makeLevelIntro(ObjectRecord* desc);
    UiElement* makeCaptionList(ObjectRecord* desc);
    UiElement* makeCommandItem(ObjectRecord* desc);
    void saveCamera();
    void setResult(s32 value);
    UiElement* getKeptFocus();
    char* getScoreNoteText();
    char* getScoreNoteTitle();
    s32 isScoreNoteShown();
    s32 isMapShown();
    s32 getIntroStep();
    char* getTrickScore();
    char* getTrickPoints();
    char* getTrickName();
    s32 isIntroRunning();
    s32 func_800DFB48() asm("func_800DFB48");
    UiElement* getPrevScreen();
    UiElement* getPrevFocus();
    s32 func_800DFB6C() asm("func_800DFB6C");
    s32 func_800DFB78() asm("func_800DFB78");
    s32 isPaused();
    s32 isScreenShown();
    s32 isTrickShown();
    f32 func_800DFBA8() asm("func_800DFBA8");
    void setKeptFocus(UiElement* e);
    void clearTrick();
    void setScoreNoteText(const char* text);
    void setScoreNoteTitle(const char* text);
    void setScoreNoteShown(s32 value);
    void setMapShown(s32 value);
    void setIntroStep(s32 value);
    void setIntroRunning(s32 value);
    void setPrevScreen(UiElement* e);
    void setPrevFocus(UiElement* e);
    void func_800DFC54(s32 value) asm("func_800DFC54");
    void func_800DFC5C(s32 value) asm("func_800DFC5C");
    void func_800DFC64(s32 value) asm("func_800DFC64");
    void setPaused(s32 value);
    void setScreenShown(s32 value);
    void func_800DFC7C(s32 value) asm("func_800DFC7C");
    void func_800DFC84(s32 value) asm("func_800DFC84");
    void func_800DFC8C(f32 value) asm("func_800DFC8C");
    void setFocus(UiElement* e);
    UiElement* getFocus();
    UiElement* getScreen();
    static UiManager* getInstance();
#if defined(VERSION_PAL)
    s32 func_pal_800DFCAC() asm("func_pal_800DFCAC");
#endif
#if defined(VERSION_PAL)
    void func_pal_800DFCB8(s32 value) asm("func_pal_800DFCB8");
#endif
    s32 isLevelPlayable(u8 level);
    s32 getTimeValue();
    u32 getHouseCount(const char* level);
};
#if defined(VERSION_PAL)
SIZE_ASSERT(UiManager, 0x134);
#else
SIZE_ASSERT(UiManager, 0x130);
#endif

#endif
