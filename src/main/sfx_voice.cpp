#include "common.h"
#include "types/audio.h"
#include "types/game.h"
#include "types/sfx.h"
#include "types/mus_sound_source.h"
#include "types/sound_front_end.h"
#include "src/main/heap_pool_global.h"
#include "src/main/sfx_voice.h"
#include "src/main/sfx_set_table.h"
#include "src/seg2/cheat_codes.h"
#include "types/game_object.h"
#include "src/seg2/player.h"

u32 gSfxVoiceSerial = 0;

// Whether the voice is still sounding (a looping one counts while it waits to restart).
static inline s32 isPlaying(SfxVoice* v) {
    if (v->source == NULL) {
        return FALSE;
    }
    if (v->restartDelay != 0) {
        return TRUE;
    }
    return v->source->isPlaying() != 0;
}

// Squared distances: full volume up to minDist, silent from maxDist.
static inline void setDistances(SoundSource* s, f32 minDist, f32 maxDist) {
    s->minDist2 = minDist * minDist;
    s->maxDist2 = maxDist * maxDist;
}

// Starts the voice's source at full fade (a looping one gets 5 frames before it counts as
// stopped) and gives it the next serial.
static inline void play(SfxVoice* v) {
    if (v->source != NULL) {
        v->fade = 1.0f;
        setDistances(v->source, 4.0f, 80.0f);
        if (v->loop != 0) {
            v->restartDelay = 5;
        }
        v->source->start(v->loop);
        v->stopped = FALSE;
        v->paused = FALSE;
        v->serial = gSfxVoiceSerial++;
    }
}

// Clamps a volume to 0..1 and gives it to the source.
static inline void setVolume(SfxVoice* v, f32 volume) {
    if (volume < 0.0f) {
        volume = 0.0f;
    } else if (volume > 1.0f) {
        volume = 1.0f;
    }
    if (v->source != NULL) {
        v->source->setVolume(volume);
    }
}

// Per frame: counts down a looping voice's restart delay, restarts a looping voice that ended,
// and moves the source to the voice's position (or the listener's, for sounds flagged so).
void SfxVoice::update() {
    if (this->source != NULL) {
        if (this->restartDelay != 0) {
            if (this->source->isPlaying() != 0) {
                this->restartDelay = 0;
            } else {
                this->restartDelay--;
            }
        } else if (this->loop != 0 && this->stopped == 0 && this->paused == 0 && this->source->isPlaying() == 0) {
            ::play(this);
        }
        {
            Vec3f listener;
            if (gPlayer != NULL) {
                if (this->sound->atPlayer != 0) {
                    listener = *(Vec3f*)gPlayer;
                    this->source->pos = listener;
                } else {
                    this->source->pos = *this->pos;
                }
            } else {
                memset(&listener, 0, sizeof(listener));
                this->source->pos = listener;
            }
        }
    }
}

// Fades the voice out (x0.9 per frame) unless its owner keeps its sounds or is still around.
void SfxVoice::fadeOut() {
    if (::isPlaying(this)) {
        s32 fade = FALSE;
        if (!((this->owner->flags >> 9) & 1)) {
            fade = this->owner->isBoss() == 0;
        }
        if (fade) {
            this->fade *= 0.9f;
            ::setVolume(this, this->sound->volume * this->fade / 150.0f);
        }
    }
}

// Resumes a paused looping voice.
void SfxVoice::resume() {
    if (this->paused != 0) {
        this->paused = FALSE;
        if (this->loop != 0) {
            ::play(this);
        }
    }
}

// Pauses the voice.
void SfxVoice::pause() {
    if (this->paused == 0) {
        this->paused = TRUE;
        if (this->source != NULL) {
            this->source->stop();
        }
        this->restartDelay = 0;
        this->stopped = TRUE;
    }
}

s32 SfxVoice::isLooping() {
    return this->loop;
}

// Frees the voice: its source goes back to the bank.
void SfxVoice::release() {
    this->active = FALSE;
    if (this->source != NULL) {
        this->bank->destroySource(this->source);
        this->source = NULL;
        this->pos = NULL;
        this->bank = NULL;
    }
    this->stopped = TRUE;
}

// The sound set loaded in a slot.
static inline SfxSet* soundSet(u8 slot) {
    return gSfxSetTable->banks[slot];
}

// Takes a source for `effect` from its set's bank, at `pos`.
void SfxVoice::assign(GameObject* owner, Vec3f* pos, s32 effect, SfxSound* sound) {
    SfxSet* set;
    u16 index;

    this->active = TRUE;
    if (gCheatCodes->jumble != 0 && (effect & 0xFFFF) != 0) {
        effect--;
    }
    this->effect = effect;
    this->owner = owner;
    this->sound = sound;
    set = soundSet((u32)effect >> 16);
    this->bank = set->bank;
    index = effect;
    this->source = this->bank->createSource(index);
    if (this->source != NULL) {
        this->pos = pos;
        this->source->pos = *pos;
    }
    this->loop = set->loops[index];
}

void SfxVoice::setPitch(f32 pitch) {
    if (this->source != NULL) {
        this->source->pitch = pitch;
    }
}

void func_8004BF54(void) {
}

void SfxVoice::setSourceVolume(f32 volume) {
    if (this->source != NULL) {
        this->source->setVolume(volume);
    }
}

// Sets the volume: the sound's own (percent) times the fade times `volume` (percent).
void SfxVoice::setVolume(f32 volume) {
    ::setVolume(this, this->sound->volume * this->fade * volume / 150.0f);
}

s32 SfxVoice::isPlaying() {
    MusSoundSource* source = this->source;
    if (source == NULL) {
        return FALSE;
    }
    if (this->restartDelay != 0) {
        return TRUE;
    }
    return source->isPlaying() != 0;
}

// Stops the source.
void SfxVoice::stop() {
    if (this->source != NULL) {
        this->source->stop();
    }
    this->restartDelay = 0;
    this->stopped = TRUE;
}

void SfxVoice::play() {
    ::play(this);
}

SfxVoice::~SfxVoice() {
}

SfxVoice::SfxVoice() {
    this->active = FALSE;
    this->restartDelay = 0;
    this->stopped = TRUE;
    this->paused = FALSE;
    this->pos = NULL;
    this->source = NULL;
    this->serial = 0;
    this->fade = 1.0f;
}
