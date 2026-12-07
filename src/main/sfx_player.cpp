#include "common.h"
#include "types/sound_front_end.h"
#include "types/sfx.h"
#include "types/gol_world_entity.h"
#include "src/main/sfx_player.h"
#include "src/main/sfx_voice.h"
#include "src/main/sfx_bank_list.h"
#include "src/main/sfx_registry.h"
#include "src/main/game_music.h"
#include "src/main/math.h"
#include "src/seg2/player.h"

#define NUM_VOICES 8

#ifdef NON_MATCHING
// Stops every voice and frees the voices, the bank list, the registry and the sound sets.
void SfxPlayer::shutdown() {  // differs: unverified draft
    u32 i;

    this->active = 0;
    gGameMusic->destroyListener(this->listener);
    for (i = 0; i < NUM_VOICES; i++) {
        if (this->voices[i].active != 0) {
            this->voices[i].release();
        }
    }
    if (this->voices != NULL) {
        delete[] this->voices;
    }
    this->banks->releaseAll();
    if (this->banks != NULL) {
        delete this->banks;
    }
    this->banks = NULL;
    this->sounds->releaseAll();
    if (this->sounds != NULL) {
        delete this->sounds;
    }
    this->sounds = NULL;
    this->sets->unloadAll();
    if (this->sets != NULL) {
        delete this->sets;
    }
    this->sets = NULL;
}
#else
INCLUDE_ASM("src/main/sfx_player", shutdown__9SfxPlayer);
#endif

#ifdef NON_MATCHING
// Starts `sound` on a voice unless it is already playing: a free voice, else one that has
// finished, else the oldest one that may be cut, else voice 0.
void SfxPlayer::play(GameObject* owner, Vec3f* pos, s32 effect, SfxSound* sound) {  // differs: voice search loops shaped differently
    u32 i;
    u32 j;
    u32 oldest;

    if (this->isSoundPlaying(owner, pos, effect, sound) != 0) {
        return;
    }
    for (i = 0; i < NUM_VOICES; i++) {
        if (this->voices[i].active == 0) {
            break;
        }
    }
    if (i == NUM_VOICES) {
        for (i = 0; i < NUM_VOICES; i++) {
            if (this->voices[i].isPlaying() == 0) {
                this->voices[i].release();
                break;
            }
        }
        if (i == NUM_VOICES) {
            oldest = (u32)-1;
            for (j = 0; j < NUM_VOICES; j++) {
                if (this->voices[j].isLooping() == 0 && this->voices[j].serial < oldest) {
                    i = j;
                    oldest = this->voices[j].serial;
                }
            }
            if (i < NUM_VOICES) {
                this->voices[i].release();
            }
            if (i == NUM_VOICES) {
                i = 0;
                this->voices[0].release();
            }
        }
    }
    this->voices[i].assign(owner, pos, effect, sound);
    this->voices[i].play();
    this->voices[i].setVolume(this->volume);
}
#else
INCLUDE_ASM("src/main/sfx_player", play__9SfxPlayerP10GameObjectP5Vec3flP8SfxSound);
#endif

INCLUDE_RODATA("src/main/sfx_player", sDefaultListenerForward);

INCLUDE_RODATA("src/main/sfx_player", sDefaultListenerUp);

#ifdef NON_MATCHING
// Moves the audio listener to the object at gPlayer (its position and orientation).
void SfxPlayer::updateListener() {  // differs: unverified draft (gPlayer used as a GolWorldEntity)
    static const Vec3f sDefaultListenerForward = { 0.0f, 0.0f, 1.0f };
    static const Vec3f sDefaultListenerUp = { 0.0f, 1.0f, 0.0f };
    Vec3f pos;
    Vec3f forward;
    Vec3f up;
    SoundListener* l;

    memset(&pos, 0, sizeof(pos));
    forward = sDefaultListenerForward;
    up = sDefaultListenerUp;
    if (gPlayer != NULL) {
        GolWorldEntity* e = (GolWorldEntity*)gPlayer;
        pos = e->pos;
        e->getAxes(&forward, &up);
    }
    this->listener->pos = pos;
    this->listener->unk44 = 1;
    l = this->listener;
    l->unk18 = forward;
    l->unk24 = up;
    l->unk30.x = l->unk24.y * l->unk18.z - l->unk24.z * l->unk18.y;
    l->unk30.y = l->unk24.z * l->unk18.x - l->unk24.x * l->unk18.z;
    l->unk30.z = l->unk24.x * l->unk18.y - l->unk24.y * l->unk18.x;
    vec3_normalize(&l->unk30, &l->unk30);
    l->unk44 = 1;
}
#else
INCLUDE_ASM("src/main/sfx_player", updateListener__9SfxPlayer);
#endif

void SfxPlayer::resumeAll() {
    u8 i = 0;

    do {
        this->voices[i].resume();
        i++;
    } while (i < NUM_VOICES);
}

void SfxPlayer::pauseAll() {
    u8 i = 0;

    do {
        this->voices[i].pause();
        i++;
    } while (i < NUM_VOICES);
}

#ifdef NON_MATCHING
// Sets the volume of the voices playing `data` for `group`.
void SfxPlayer::setSoundVolume(GameObject* owner, Vec3f* pos, s32 effect, SfxSound* sound, f32 volume) {  // differs: the data/group test is a flag variable in the ROM
    u32 i;

    for (i = 0; i < NUM_VOICES; i++) {
        SfxVoice* v = &this->voices[i];

        if (v->effect == effect && v->pos == pos && v->isPlaying() != 0) {
            this->voices[i].setVolume(this->volume * volume);
        }
    }
}
#else
INCLUDE_ASM("src/main/sfx_player", setSoundVolume__9SfxPlayerP10GameObjectP5Vec3flP8SfxSoundf);
#endif

#ifdef NON_MATCHING
// Whether a voice is playing `data` for `group`.
s32 SfxPlayer::isSoundPlaying(GameObject* owner, Vec3f* pos, s32 effect, SfxSound* sound) {  // differs: the data/group test is a flag variable in the ROM
    u32 i;

    for (i = 0; i < NUM_VOICES; i++) {
        SfxVoice* v = &this->voices[i];

        if (v->effect == effect && v->pos == pos && v->isPlaying() != 0) {
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("src/main/sfx_player", isSoundPlaying__9SfxPlayerP10GameObjectP5Vec3flP8SfxSound);
#endif

void SfxPlayer::stopAll() {
    u32 i = 0;

    do {
        if (this->voices[i].isPlaying() != 0) {
            this->voices[i].stop();
            this->voices[i].release();
        }
        i++;
    } while (i < NUM_VOICES);
}

void SfxPlayer::loadSounds(const char* name) {
    this->sounds->loadTable(name);
}

void SfxPlayer::setVolume(u8 volume) {
    u32 i = 0;

    this->volume = volume;
    do {
        if (this->voices[i].isPlaying() != 0) {
            this->voices[i].setVolume(volume);
        }
        i++;
    } while (i < NUM_VOICES);
}

void SfxPlayer::update(s32) {
    u32 i;

    this->updateListener();
    i = 0;
    do {
        this->voices[i].update();
        if (this->unk4 != 0) {
            this->voices[i].fadeOut();
        }
        i++;
    } while (i < NUM_VOICES);
}

void SfxPlayer::updateVoices() {
    u32 i = 0;

    do {
        this->voices[i].update();
        if (this->unk4 != 0) {
            this->voices[i].fadeOut();
        }
        i++;
    } while (i < NUM_VOICES);
}

#ifdef NON_MATCHING
// Stops the first playing voice of `group`.
void SfxPlayer::stopLoopingAt(Vec3f* pos) {  // differs: voice address operands swapped
    u32 i;

    for (i = 0; i < NUM_VOICES; i++) {
        SfxVoice* v = &this->voices[i];

        if (v->pos == pos && v->loop != 0) {
            v->release();
            return;
        }
    }
}
#else
INCLUDE_ASM("src/main/sfx_player", stopLoopingAt__9SfxPlayerP5Vec3f);
#endif

#ifdef NON_MATCHING
// Stops the first voice of `group`.
void SfxPlayer::stopAt(Vec3f* pos) {  // differs: loop shape (index and offset counters)
    u32 i;

    for (i = 0; i < NUM_VOICES; i++) {
        if (this->voices[i].pos == pos) {
            this->voices[i].release();
            return;
        }
    }
}
#else
INCLUDE_ASM("src/main/sfx_player", stopAt__9SfxPlayerP5Vec3f);
#endif

#ifdef NON_MATCHING
// Stops the voices playing `data` for `group`.
void SfxPlayer::stopSound(Vec3f* pos, s32 effect) {  // differs: the data/group test is a flag variable in the ROM
    u32 i;

    for (i = 0; i < NUM_VOICES; i++) {
        SfxVoice* v = &this->voices[i];

        if (v->effect == effect && v->pos == pos) {
            v->stop();
            this->voices[i].release();
        }
    }
}
#else
INCLUDE_ASM("src/main/sfx_player", stopSound__9SfxPlayerP5Vec3fl);
#endif

#ifdef NON_MATCHING
// Takes the audio driver's listener.
void SfxPlayer::attachListener() {  // differs: unverified now that vfunc11 takes the listener
    GameMusic* driver = gGameMusic;

    this->sets->freeAllNames();
    this->listener = driver->createListener();
    driver->activateListener(this->listener);
}
#else
INCLUDE_ASM("src/main/sfx_player", attachListener__9SfxPlayer);
#endif

void SfxPlayer::loadSet(const char* name) {
    this->sets->loadSet(name);
}

#ifdef NON_MATCHING
// Creates the sound sets, the registry, the bank list and the eight voices.
void SfxPlayer::startup() {  // differs: unverified draft
    this->active = 1;
    this->sets = new SfxSetTable;
    this->sets->activate();
    this->sounds = new SfxRegistry;
    this->sounds->activate();
    this->banks = new SfxBankList;
    this->banks->activate();
    this->voices = new SfxVoice[NUM_VOICES];
}
#else
INCLUDE_ASM("src/main/sfx_player", startup__9SfxPlayer);
#endif


SfxPlayer::~SfxPlayer() {
    gSfxPlayer = NULL;
}

SfxPlayer::SfxPlayer() {
    this->volume = 100;
    this->active = 0;
    this->unk4 = 0;
    this->sets = NULL;
    this->sounds = NULL;
    this->banks = NULL;
    gSfxPlayer = this;
}
