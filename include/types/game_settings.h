#ifndef GAME_SETTINGS_H
#define GAME_SETTINGS_H

#include "common.h"
#include "ids/levels.h"

// The 0x14-byte member at GameSettings::roundSummary (built by __12RoundSummary, cleared by
// clear).
struct RoundSummary {
    /* 0x00 */ u8 kind;
    /* 0x01 */ u8 level;
    /* 0x02 */ u8 bestGrade;
    /* 0x03 */ u8 gradeBefore;
    /* 0x04 */ s32 newBest;
    /* 0x08 */ s32 firstCoin;
    /* 0x0C */ s32 secondCoin;
    /* 0x10 */ u8 deliveryPct;

    RoundSummary();
    ~RoundSummary();
    void clear();
};
SIZE_ASSERT(RoundSummary, 0x14);

// game_settings: the game's settings (paperboy-n64 `ObjA8`/`ObjF`), GameSubContext::settings and the one
// instance gGameSettings: sound and music volumes, the difficulty (its LEVELS\<difficulty>.UDB),
// the player's name, and the camera zoom (cameraZoom, per level with overrides in gLevelZoomOverrides).
class GameSettings {
  public:
    /* 0x00 */ u8 sfxVolume;   // 0x55; to the sound player (setVolume)
    /* 0x01 */ u8 musicVolume; // 0x5A; to the music player (setVolume)
    /* 0x04 */ s32 difficulty; // 0..2: LEVELS\EASY.UDB, MEDIUM.UDB, HARD.UDB
    /* 0x08 */ s32 unk8;
    /* 0x0C */ char name[12]; // "PLAYER"
    /* 0x18 */ s32 girl;      // 0 or 1: picks the "BY"/"BYWV" animations
    /* 0x1C */ u8 cameraZoom;
    /* 0x1D */ u8 throwAngle;
    /* 0x1E */ u8 turnSensitivity;
    /* 0x20 */ u32 goalMet[LEVEL_COUNT];
    /* 0x90 */ RoundSummary roundSummary;
    /* 0xA4 */ s32 loadedFromPak;
    /* 0xA8 */ s32 hintsOn;
    /* 0xAC */ s32 mailboxHintDone;
    /* 0xB0 */ s32 porchHintDone;
    /* 0xB4 */ s32 unkB4;
    /* 0xB8 */ s32 unkB8;
    /* 0xBC */ s32 poseHintDone;

    void applyCharacterAnims();
    void blendCharacterAnims();
    void setSfxVolume(u8 volume);
    void setMusicVolume(u8 volume);
    u8 getThrowAngle();
    void setDifficulty(s32 difficulty);
    void setGirl(s32 v);
    ~GameSettings();
    void setName(const char* name);
    GameSettings();
    void setCameraZoom(u8 v, s8 index);
    s32 getCameraZoom(s8 index);
};
SIZE_ASSERT(GameSettings, 0xC0);

#endif
