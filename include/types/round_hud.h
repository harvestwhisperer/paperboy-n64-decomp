#ifndef ROUND_HUD_H
#define ROUND_HUD_H

#include "common.h"

class GameObject;
class UiManager;
class ObjectNameTable;
class TextRenderer;
class RoundClock;

// ui_manager: the round's HUD (constructor __8RoundHud, one instance gRoundHud), owned by the
// screen manager (UiManager::hud): score, time, papers, power-ups, the medal and the
// "READY/SET/GO" count, drawn on the UI elements it finds by name (findElements).
class RoundHud {
  public:
    /* 0x00 */ s32 unk0;       // the "IHLT" icon's flash count
    /* 0x04 */ s32 unk4;       // frames the power-up icon keeps its offset
    /* 0x08 */ u8 powerUp;     // the power-up shown
    /* 0x09 */ u8 hintIndex;
    /* 0x0C */ f32 unkC;       // the "IHLT" icon's pulse
    /* 0x10 */ f32 unk10;      // the "IBOS" icon's pulse
    /* 0x14 */ s32 unk14;      // last bonus count
    /* 0x18 */ s32 unk18;      // last paper count
    /* 0x1C */ u32 medal;      // medal reached
    /* 0x20 */ s32 unk20;      // houses at the start
    /* 0x24 */ f32 unk24;      // score text offset
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;      // "SUB" text offset
    /* 0x30 */ f32 unk30;
    /* 0x34 */ f32 unk34;      // power-up icon offset
    /* 0x38 */ f32 unk38;
    /* 0x3C */ GameObject* dumy;  // "DUMY"
    /* 0x40 */ GameObject* puIcon; // "PU3".."PU9"
    /* 0x44 */ GameObject* puf;   // "PUF"
    /* 0x48 */ GameObject* ibos;  // "IBOS"
    /* 0x4C */ GameObject* ihlt;  // "IHLT"
    /* 0x50 */ GameObject* sub;   // "SUB"
    /* 0x54 */ GameObject* scor;  // "SCOR"
    /* 0x58 */ GameObject* time;  // "TIME"

    RoundHud();
    ~RoundHud();

    void draw();
    void updateTimeWarning();
    void drawTime(TextRenderer* font, RoundClock* clock, ObjectNameTable* names);
    void drawCrashQuip(TextRenderer* font, ObjectNameTable* names);
    void drawScore(TextRenderer* font, ObjectNameTable* names);
    void drawPapers(TextRenderer* font, ObjectNameTable* names);
    void drawPowerUp(ObjectNameTable* names);
    void drawBonusIcons(ObjectNameTable* names, UiManager* ui);
    void setBar(u32 value, u32 max, const char* name);
    void flashHighlight();
    void resetBar(const char* name);
    void formatTally(u8 n, char* out);
    void drawCountdown(TextRenderer* font, ObjectNameTable* names, UiManager* ui);
    void func_800DC160() asm("func_800DC160");
    void func_800DC1EC() asm("func_800DC1EC");
    void release();
    void drawMiniMap();
    void drawMapScreen();
    void drawScoreNote(TextRenderer* font, ObjectNameTable* names, UiManager* ui);
    void offsetPowerUpIcon();
    void offsetSubText();
    void offsetScoreText();
    void drawCameraMode();
    void findElements();
    void initHouseCount();
    void pulseIbos();
    void pulseIhlt();
};
SIZE_ASSERT(RoundHud, 0x5C);

#endif
