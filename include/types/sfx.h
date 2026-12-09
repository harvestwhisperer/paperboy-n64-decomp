#ifndef SFX_H
#define SFX_H

#include "common.h"
#include "types/vector.h"

// The sound-effect layer over the audio driver (sfx_player .. sfx_registry): named sounds
// (SfxSound) in one registry (SfxRegistry), banks mapping 16-bit sound ids to them
// (SfxBank, loaded from "GAMEDATA\AUDIO\<name>.SRB" by srb_reader's SfxBank_ReadSrb) in one
// bank list (SfxBankList), and per-object handles (SfxHandle) that play a bank's sounds
// through the global player gSfxPlayer (sfx_player).

class SfxSetTable;
class SoundListener;
class SfxBank;
class SfxBankList;
class SfxRegistry;
class SfxSound;

class MusSoundSource;
class MusSoundBank;

class GameObject; // the game object a sound belongs to (seg2)

// One of the player's eight voices (sfx_voice, constructor __8SfxVoice): a positioned sound of a
// loaded bank that follows a position (or the listener), restarts when it loops and fades out
// while its owner allows it.
class SfxVoice {
  public:
    /* 0x00 */ s32 active;
    /* 0x04 */ s32 loop;         // the effect's flag in its set: looping
    /* 0x08 */ u8 restartDelay;  // frames before a looping sound counts as stopped
    /* 0x0C */ s32 stopped;
    /* 0x10 */ s32 paused;
    /* 0x14 */ Vec3f* pos;
    /* 0x18 */ GameObject* owner;
    /* 0x1C */ MusSoundSource* source;
    /* 0x20 */ MusSoundBank* bank;
    /* 0x24 */ SfxSound* sound;
    /* 0x28 */ s32 effect;       // set << 16 | index
    /* 0x2C */ f32 fade;
    /* 0x30 */ u32 serial;       // start order (gSfxVoiceSerial)

    void update();
    void fadeOut();
    void resume();
    void pause();
    s32 isLooping();
    void release();
    void assign(GameObject* owner, Vec3f* pos, s32 effect, SfxSound* sound);
    void setPitch(f32 pitch);
    void setSourceVolume(f32 volume);
    void setVolume(f32 volume);
    s32 isPlaying();
    void stop();
    void play();
    ~SfxVoice();
    SfxVoice();
};
SIZE_ASSERT(SfxVoice, 0x34);

// The sound player (singleton gSfxPlayer): eight voices (0x34-byte objects of sfx_voice), the
// sound registry and the bank list.
class SfxPlayer {
  public:
    /* 0x00 */ s32 active;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ SoundListener* listener; // the audio driver's (GameMusic::createListener)
    /* 0x0C */ SfxSetTable* sets;
    /* 0x10 */ SfxRegistry* sounds;
    /* 0x14 */ SfxBankList* banks;
    /* 0x18 */ SfxVoice* voices;
    /* 0x1C */ u8 volume;
    /* 0x1D */ u8 pad1D[3];

    void shutdown();
    void play(GameObject* owner, Vec3f* pos, s32 effect, SfxSound* sound);
    void updateListener();
    void resumeAll();
    void pauseAll();
    void setSoundVolume(GameObject* owner, Vec3f* pos, s32 effect, SfxSound* sound, f32 volume);
    s32 isSoundPlaying(GameObject* owner, Vec3f* pos, s32 effect, SfxSound* sound);
    void stopAll();
    void loadSounds(const char* name);
    void setVolume(u8 volume);
    void update(s32 arg);
    void updateVoices();
    void stopLoopingAt(Vec3f* pos);
    void stopAt(Vec3f* pos);
    void stopSound(Vec3f* pos, s32 effect);
    void attachListener();
    void loadSet(const char* name);
    void startup();
    ~SfxPlayer();
    SfxPlayer();
};
SIZE_ASSERT(SfxPlayer, 0x20);

// A named sound of the `.SPB` table (filled by spb_reader): an effect of a sound set with its
// volume; sounds with the same name chain as variants through `variant`.
class SfxSound {
  public:
    /* 0x00 */ SfxSound* next;      // next name in the table
    /* 0x04 */ SfxSound* variant;   // next sound with this name
    /* 0x08 */ char name[8];
    /* 0x10 */ s32 effect;              // set << 16 | effect index (findEffect)
    /* 0x14 */ f32 volume;
    /* 0x18 */ s32 atPlayer;
    /* 0x1C */ s32 variantCount;

    SfxSound();
};
SIZE_ASSERT(SfxSound, 0x20);

// The sound registry (singleton gSfxRegistry).
class SfxRegistry {
  public:
    /* 0x00 */ s32 active;
    /* 0x04 */ SfxSound* head;

    void loadTable(const char* name);
    SfxSound* findInSet(const char* set, const char* name);
    SfxSound* find(const char* name);
    SfxSound* add(const char* name);
    void releaseAll();
    void activate();
    ~SfxRegistry();
    SfxRegistry();
};
SIZE_ASSERT(SfxRegistry, 0x8);

// A sound bank: `count` sound ids and the sounds they play.
class SfxBank {
  public:
    /* 0x00 */ s32 loaded;
    /* 0x04 */ u16 count;
    /* 0x06 */ u16 unk6;
    /* 0x08 */ SfxSound** sounds;
    /* 0x0C */ u16* ids;
    /* 0x10 */ char name[8];

    void setEntry(s32 index, u16 id, SfxSound* sound);
    SfxSound* find(u16 id);
    void allocate(s32 count);
    void release();
    void setName(const char* name);
    ~SfxBank();
    SfxBank();
};
SIZE_ASSERT(SfxBank, 0x18);

// The loaded banks (singleton gSfxBankList), grown 20 at a time.
class SfxBankList {
  public:
    /* 0x00 */ s32 active;
    /* 0x04 */ SfxBank** banks;
    /* 0x08 */ u16 count;
    /* 0x0A */ u16 capacity;

    SfxBank* get(const char* name);
    void load(const char* name);
    void grow();
    void releaseAll();
    void activate();
    ~SfxBankList();
    SfxBankList();
};
SIZE_ASSERT(SfxBankList, 0xC);

// An object's handle on a bank: plays its sounds at the object's position `pos`.
class SfxHandle {
  public:
    /* 0x00 */ s32 active;
    /* 0x04 */ Vec3f* pos;
    /* 0x08 */ SfxBank* bank;

    void setVolume(GameObject* owner, s32 id, f32 volume);
    s32 isPlaying(GameObject* owner, s32 id);
    void stopLooping();
    void stop();
    s32 hasSound(s32 id);
    void play(GameObject* owner, s32 id);
    void close();
    void open(const char* bankName, Vec3f* pos);
    ~SfxHandle();
    SfxHandle();
};
SIZE_ASSERT(SfxHandle, 0xC);

#endif
