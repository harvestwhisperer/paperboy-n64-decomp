#ifndef SOUND_FRONT_END_H
#define SOUND_FRONT_END_H

/* The game's sound front end (sound_front_end, music_player, sfx_voice, sfx_set_table): global singletons that
 * load sound banks and play music and positional sound effects through the audio objects of
 * types/audio.h. Classes are named after their constructors. */

#include "common.h"
#include "types/audio.h"

/* The music player (music_player), singleton gMusicPlayer: the playing track's handle and volume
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

    void setTempoFlag(s32 flag);
    void clearTempoFlag(s32 flag);
};
SIZE_ASSERT(MusicPlayer, 0x10);

class SfxSet; // a sound bank (sfx_set)
class SfxPlayer; // the sound effect banks' owner (sfx_player)

/* The loaded sound sets (sfx_set_table), singleton gSfxSetTable; SfxPlayer holds one. An effect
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

/* The sound front end (sound_front_end), singleton gSoundFrontEnd: the sound effect banks ("General",
 * the level's, "ui") and the music player. */
class SoundFrontEnd {
  public:
    /* 0x00 */ s32 active;
    /* 0x04 */ s32 paused;
    /* 0x08 */ SfxPlayer* sounds;
    /* 0x0C */ MusicPlayer* music;
    /* 0x10 */ s32 unk10;

    void start();
    void stopAllSounds();
    s32 isPaused();
    void resume();
    void pause();
    void update(s32 dt);
    void shutdown();
    void attachListener();
    ~SoundFrontEnd();
    SoundFrontEnd();
};
SIZE_ASSERT(SoundFrontEnd, 0x14);

#endif
