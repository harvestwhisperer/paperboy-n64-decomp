#ifndef GAME_SETTINGS_H
#define GAME_SETTINGS_H

#include "common.h"

// A class game_settings defines only an empty destructor of (_._12Unk_800CE8FC); nothing in the ROM
// constructs or deletes one.
struct Unk_800CE8FC {
    ~Unk_800CE8FC();
};

// The 0x14-byte member at GameSettings::unk90 (built by __12RoundSummary, cleared by
// clear).
struct RoundSummary {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ u8 unk10;

    RoundSummary();
    void clear();
};
SIZE_ASSERT(RoundSummary, 0x14);

// game_settings: the game's settings (paperboy-n64 `ObjA8`/`ObjF`), GameSubContext::unkA8 and the one
// instance gGameSettings: sound and music volumes, the difficulty (its LEVELS\<difficulty>.UDB),
// the player's name, and a per-level byte (unk1C, with overrides in gLevelZoomOverrides).
class GameSettings {
  public:
    /* 0x00 */ u8 sfxVolume;   // 0x55; to the sound player (setVolume)
    /* 0x01 */ u8 musicVolume; // 0x5A; to the music player (setVolume)
    /* 0x04 */ s32 difficulty; // 0..2: LEVELS\EASY.UDB, MEDIUM.UDB, HARD.UDB
    /* 0x08 */ s32 unk8;
    /* 0x0C */ char name[0xC]; // "PLAYER"
    /* 0x18 */ s32 unk18;      // 0 or 1: picks the "BY"/"BYWV" animations
    /* 0x1C */ u8 unk1C;
    /* 0x1D */ u8 unk1D;
    /* 0x1E */ u8 unk1E;
    /* 0x20 */ u32 unk20[0x1C];
    /* 0x90 */ RoundSummary unk90;
    /* 0xA4 */ s32 unkA4;
    /* 0xA8 */ s32 unkA8;
    /* 0xAC */ s32 unkAC;
    /* 0xB0 */ s32 unkB0;
    /* 0xB4 */ s32 unkB4;
    /* 0xB8 */ s32 unkB8;
    /* 0xBC */ s32 unkBC;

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
