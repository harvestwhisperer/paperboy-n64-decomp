#include "common.h"
#include "types/audio.h"
#include "types/game.h"
#include "types/sfx.h"
#include "types/unk_80004090.h"
#include "types/unk_8004b74c.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_4C630.h"
#include "src/main/tu_4D0D0.h"
#include "src/seg2/tu_B00E0.h"
#include "src/seg2/tu_BFF50.h"
#include "src/seg2/tu_CA860.h"

// Whether the voice is still sounding (a looping one counts while it waits to restart).
static inline s32 isPlaying(Unk_8004C158* v) {
    if (v->source == NULL) {
        return FALSE;
    }
    if (v->restartDelay != 0) {
        return TRUE;
    }
    return v->source->vfunc3() != 0;
}

// Squared distances: full volume up to minDist, silent from maxDist.
static inline void setDistances(Unk_80003CE8* s, f32 minDist, f32 maxDist) {
    s->minDist2 = minDist * minDist;
    s->maxDist2 = maxDist * maxDist;
}

// Starts the voice's source at full fade (a looping one gets 5 frames before it counts as
// stopped) and gives it the next serial.
static inline void play(Unk_8004C158* v) {
    if (v->source != NULL) {
        v->fade = 1.0f;
        setDistances(v->source, 4.0f, 80.0f);
        if (v->loop != 0) {
            v->restartDelay = 5;
        }
        v->source->vfunc1(v->loop);
        v->stopped = FALSE;
        v->paused = FALSE;
        v->serial = D_80076D30++;
    }
}

// Clamps a volume to 0..1 and gives it to the source.
static inline void setVolume(Unk_8004C158* v, f32 volume) {
    if (volume < 0.0f) {
        volume = 0.0f;
    } else if (volume > 1.0f) {
        volume = 1.0f;
    }
    if (v->source != NULL) {
        v->source->func_8003CEE8(volume);
    }
}

// Per frame: counts down a looping voice's restart delay, restarts a looping voice that ended,
// and moves the source to the voice's position (or the listener's, for sounds flagged so).
void Unk_8004C158::func_8004BA30() {
    if (this->source != NULL) {
        if (this->restartDelay != 0) {
            if (this->source->vfunc3() != 0) {
                this->restartDelay = 0;
            } else {
                this->restartDelay--;
            }
        } else if (this->loop != 0 && this->stopped == 0 && this->paused == 0 && this->source->vfunc3() == 0) {
            play(this);
        }
        {
            Vec3f listener;
            if (D_80128FD8 != NULL) {
                if (this->sound->flag != 0) {
                    listener = *(Vec3f*)D_80128FD8;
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
void Unk_8004C158::func_8004BBE4() {
    if (isPlaying(this)) {
        s32 fade = FALSE;
        if (!((this->owner->flags >> 9) & 1)) {
            fade = func_800F9458(this->owner) == 0;
        }
        if (fade) {
            this->fade *= 0.9f;
            setVolume(this, this->sound->volume * this->fade / 150.0f);
        }
    }
}

// Resumes a paused looping voice.
void Unk_8004C158::func_8004BCE0() {
    if (this->paused != 0) {
        this->paused = FALSE;
        if (this->loop != 0) {
            play(this);
        }
    }
}

// Pauses the voice.
void Unk_8004C158::func_8004BD90() {
    if (this->paused == 0) {
        this->paused = TRUE;
        if (this->source != NULL) {
            this->source->vfunc2();
        }
        this->restartDelay = 0;
        this->stopped = TRUE;
    }
}

s32 Unk_8004C158::func_8004BDEC() {
    return this->loop;
}

// Frees the voice: its source goes back to the bank.
void Unk_8004C158::func_8004BDF8() {
    this->active = FALSE;
    if (this->source != NULL) {
        this->bank->vfunc10(this->source);
        this->source = NULL;
        this->pos = NULL;
        this->bank = NULL;
    }
    this->stopped = TRUE;
}

// The sound set loaded in a slot.
static inline Unk_8004C4B0* soundSet(u8 slot) {
    return D_80076D40->banks[slot];
}

// Takes a source for `effect` from its set's bank, at `pos`.
void Unk_8004C158::func_8004BE54(Unk_8004C158_Owner* owner, Vec3f* pos, s32 effect, Unk_8004DB70* sound) {
    Unk_8004C4B0* set;
    u16 index;

    this->active = TRUE;
    if (D_80128620->unk248 != 0 && (effect & 0xFFFF) != 0) {
        effect--;
    }
    this->effect = effect;
    this->owner = owner;
    this->sound = sound;
    set = soundSet((u32)effect >> 16);
    this->bank = set->bank;
    index = effect;
    this->source = this->bank->vfunc9(index);
    if (this->source != NULL) {
        this->pos = pos;
        this->source->pos = *pos;
    }
    this->loop = set->flags[index];
}

void Unk_8004C158::func_8004BF3C(f32 pitch) {
    if (this->source != NULL) {
        this->source->pitch = pitch;
    }
}

void func_8004BF54(void) {
}

void Unk_8004C158::func_8004BF5C(f32 volume) {
    if (this->source != NULL) {
        this->source->func_8003CEE8(volume);
    }
}

// Sets the volume: the sound's own (percent) times the fade times `volume` (percent).
void Unk_8004C158::func_8004BF88(f32 volume) {
    setVolume(this, this->sound->volume * this->fade * volume / 150.0f);
}

s32 Unk_8004C158::func_8004C00C() {
    Unk_80004090* source = this->source;
    if (source == NULL) {
        return FALSE;
    }
    if (this->restartDelay != 0) {
        return TRUE;
    }
    return source->vfunc3() != 0;
}

// Stops the source.
void Unk_8004C158::func_8004C050() {
    if (this->source != NULL) {
        this->source->vfunc2();
    }
    this->restartDelay = 0;
    this->stopped = TRUE;
}

void Unk_8004C158::func_8004C09C() {
    play(this);
}

#ifdef NON_MATCHING
Unk_8004C158::~Unk_8004C158() {  // differs: matches as _._12Unk_8004C158 (atlas: func_8004C134)
}
#else
INCLUDE_ASM("src/main/tu_4C630", func_8004C134);
#endif

Unk_8004C158::Unk_8004C158() {
    this->active = FALSE;
    this->restartDelay = 0;
    this->stopped = TRUE;
    this->paused = FALSE;
    this->pos = NULL;
    this->source = NULL;
    this->serial = 0;
    this->fade = 1.0f;
}
