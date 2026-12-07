#ifndef SOUND_FRONT_END_H
#define SOUND_FRONT_END_H

/* The game's sound front end (tu_4C060, tu_4C370, tu_4C630, tu_4D0D0): global singletons that
 * load sound banks and play music and positional sound effects through the audio objects of
 * types/audio.h. Classes are named after their constructors. */

#include "common.h"
#include "types/audio.h"

/* The music player (tu_4C370), singleton gMusicPlayer: the playing track's handle and volume
 * flags. */
class MusicPlayer {
  public:
    /* 0x0 */ s32 active;
    /* 0x4 */ MusSong* music;
    /* 0x8 */ u8 flags; // 0x01..0x08: reasons to lower the volume; 0x20: volume to update
    /* 0xC */ s32 track;

    void applyTempo();
    void setVolume(u8 volume);
    void stop();
    void play(s32 track, s32 loop);
    void reset();
    void activate();
    ~MusicPlayer();
    MusicPlayer();
};
SIZE_ASSERT(MusicPlayer, 0x10);

class SfxSet; // a sound bank (tu_4CD90)
class SfxPlayer; // the sound effect banks' owner (tu_4D370)

/* The loaded sound sets (tu_4D0D0), singleton gSfxSetTable; SfxPlayer holds one. An effect
 * id is (set << 16) | index. */
class SfxSetTable {
  public:
    /* 0x0 */ s32 active;
    /* 0x4 */ u8 count;
    /* 0x8 */ SfxSet* banks[3];

    void allocateNames(u8 slot, u32 count);
    void setEffectName(const char* name, u8 slot, u16 i, s32 flag);
    void freeAllNames();
    s32 findEffect(const char* name);
    void loadSet(const char* name);
    void unloadAll();
    void activate();
    ~SfxSetTable();
    SfxSetTable();
};
SIZE_ASSERT(SfxSetTable, 0x14);

/* The sound front end (tu_4C060), singleton gSoundFrontEnd: the sound effect banks ("General",
 * the level's, "ui") and the music player. */
class SoundFrontEnd {
  public:
    /* 0x00 */ s32 active;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ SfxPlayer* sounds;
    /* 0x0C */ MusicPlayer* music;
    /* 0x10 */ s32 unk10;

    void start();
    void stopAllSounds();
    s32 isPaused();
    void resume();
    void pause();
    void update(s32 arg);
    void shutdown();
    void attachListener();
    ~SoundFrontEnd();
    SoundFrontEnd();
};
SIZE_ASSERT(SoundFrontEnd, 0x14);

#endif
