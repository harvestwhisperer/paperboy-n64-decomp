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

SfxPlayer* gSfxPlayer = NULL;

// Whether the voice plays `effect` at `pos`.
static inline s32 Voice_plays(SfxVoice* v, Vec3f* pos, s32 effect) {
    return v->effect == effect && v->pos == pos;
}

static inline Vec3f* Voice_pos(SfxVoice* v) {
    return v->pos;
}

static inline s32 Voice_isActive(SfxVoice* v) {
    return v->active;
}

static inline void vec3_cross(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Listener_setPos(SoundListener* l, Vec3f* pos) {
    l->pos = *pos;
    l->changed = 1;
}

static inline void Listener_setAxes(SoundListener* l, Vec3f* forward, Vec3f* up) {
    l->forward = *forward;
    l->up = *up;
    vec3_cross(&l->left, &l->up, &l->forward);
    vec3_normalize(&l->left, &l->left);
    l->changed = 1;
}

SfxPlayer::SfxPlayer() {
    this->volume = 100;
    this->active = 0;
    this->fadeVoices = 0;
    this->sets = NULL;
    this->sounds = NULL;
    this->banks = NULL;
    gSfxPlayer = this;
}

SfxPlayer::~SfxPlayer() {
    gSfxPlayer = NULL;
}

// Creates the sound sets, the registry, the bank list and the eight voices.
void SfxPlayer::startup() {
    this->active = 1;
    this->sets = new SfxSetTable;
    this->sets->activate();
    this->sounds = new SfxRegistry;
    this->sounds->activate();
    this->banks = new SfxBankList;
    this->banks->activate();
    this->voices = new SfxVoice[NUM_VOICES];
}

void SfxPlayer::loadSet(const char* name) {
    this->sets->loadSet(name);
}

// Takes the audio driver's listener.
void SfxPlayer::attachListener() {
    GameMusic* driver = gGameMusic;

    this->sets->freeAllNames();
    this->listener = driver->createListener();
    driver->activateListener(this->listener);
}

// Stops the voices playing `effect` at `pos`.
void SfxPlayer::stopSound(Vec3f* pos, s32 effect) {
    u32 i;

    for (i = 0; i < NUM_VOICES; i++) {
        if (Voice_plays(&this->voices[i], pos, effect)) {
            this->voices[i].stop();
            this->voices[i].release();
        }
    }
}

// Stops the first voice at `pos`.
void SfxPlayer::stopAt(Vec3f* pos) {
    u32 i;

    for (i = 0; i < NUM_VOICES; i++) {
        if (Voice_pos(&this->voices[i]) == pos) {
            this->voices[i].release();
            break;
        }
    }
}

// Stops the first looping voice at `pos`.
void SfxPlayer::stopLoopingAt(Vec3f* pos) {
    u32 i;

    for (i = 0; i < NUM_VOICES; i++) {
        if (Voice_pos(&this->voices[i]) == pos) {
            if (this->voices[i].loop != 0) {
                this->voices[i].release();
                return;
            }
        }
    }
}

void SfxPlayer::updateVoices() {
    u32 i;

    for (i = 0; i < NUM_VOICES; i++) {
        this->voices[i].update();
        if (this->fadeVoices != 0) {
            this->voices[i].fadeOut();
        }
    }
}

void SfxPlayer::update(s32) {
    this->updateListener();
    this->updateVoices();
}

void SfxPlayer::setVolume(u8 volume) {
    u32 i;

    this->volume = volume;
    for (i = 0; i < NUM_VOICES; i++) {
        if (this->voices[i].isPlaying() != 0) {
            this->voices[i].setVolume(volume);
        }
    }
}

void SfxPlayer::loadSounds(const char* name) {
    this->sounds->loadTable(name);
}

void SfxPlayer::stopAll() {
    u32 i;

    for (i = 0; i < NUM_VOICES; i++) {
        if (this->voices[i].isPlaying() != 0) {
             this->voices[i].stop();
            this->voices[i].release();
        }
    }
}

// Stops every voice and frees the voices, the bank list, the registry and the sound sets.
void SfxPlayer::shutdown() {
    u32 i;

    this->active = 0;
    gGameMusic->destroyListener(this->listener);
    for (i = 0; i < NUM_VOICES; i++) {
        if (Voice_isActive(&this->voices[i]) != 0) {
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

// Starts `sound` on a voice unless it is already playing: a free voice, else one that has
// finished, else the oldest one that may be cut, else voice 0.
void SfxPlayer::play(GameObject* owner, Vec3f* pos, s32 effect, SfxSound* sound) {
    u32 i;
    u32 j;
    u32 oldest;

    if (this->isSoundPlaying(owner, pos, effect, sound) != 0) {
        return;
    }
    for (i = 0; i < NUM_VOICES; i++) {
        if (Voice_isActive(&this->voices[i]) == 0) {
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
                if (this->voices[j].isLooping() == 0) {
                    u32 serial = this->voices[j].serial;
                    if (serial < oldest) {
                        i = j;
                        oldest = serial;
                    }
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

// Moves the audio listener to the object at gPlayer (its position and orientation).
void SfxPlayer::updateListener() {
    Vec3f pos;
    memset(&pos, 0, sizeof(pos));
    Vec3f forward = { 0.0f, 0.0f, 1.0f };
    Vec3f up = { 0.0f, 1.0f, 0.0f };

    if (gPlayer != NULL) {
        GolWorldEntity* e = (GolWorldEntity*)gPlayer;
        pos = e->pos;
        e->getAxes(&forward, &up);
    }
    Listener_setPos(this->listener, &pos);
    Listener_setAxes(this->listener, &forward, &up);
}

// Whether a voice is playing `effect` at `pos`.
s32 SfxPlayer::isSoundPlaying(GameObject* owner, Vec3f* pos, s32 effect, SfxSound* sound) {
    u32 i;

    for (i = 0; i < NUM_VOICES; i++) {
        if (Voice_plays(&this->voices[i], pos, effect)) {
            if (this->voices[i].isPlaying() != 0) {
                return 1;
            }
        }
    }
    return 0;
}

// Sets the volume of the voices playing `effect` at `pos`.
void SfxPlayer::setSoundVolume(GameObject* owner, Vec3f* pos, s32 effect, SfxSound* sound, f32 volume) {
    u32 i;

    for (i = 0; i < NUM_VOICES; i++) {
        if (Voice_plays(&this->voices[i], pos, effect)) {
            if (this->voices[i].isPlaying() != 0) {
                this->voices[i].setVolume(this->volume * volume);
            }
        }
    }
}

void SfxPlayer::pauseAll() {
    for (u8 i = 0; i < NUM_VOICES; i++) {
        this->voices[i].pause();
    }
}

void SfxPlayer::resumeAll() {
    for (u8 i = 0; i < NUM_VOICES; i++) {
        this->voices[i].resume();
    }
}
