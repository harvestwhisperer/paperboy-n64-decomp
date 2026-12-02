#include "common.h"
#include "types/unk_8004b74c.h"
#include "types/sfx.h"
#include "types/gol_world_entity.h"
#include "src/main/tu_4D370.h"
#include "src/main/tu_4C630.h"
#include "src/main/tu_4E3C0.h"
#include "src/main/tu_4E790.h"
#include "src/main/tu_9E10.h"
#include "src/main/tu_E2C0.h"
#include "src/seg2/tu_CA860.h"

#define NUM_VOICES 8

#ifdef NON_MATCHING
// Stops every voice and frees the voices, the bank list, the registry and the sound sets.
void Unk_8004D350::func_8004C770() {  // differs: unverified draft
    u32 i;

    this->active = 0;
    D_8006AB20->vfunc10((Unk_8003C700*)this->listener);
    for (i = 0; i < NUM_VOICES; i++) {
        if (this->voices[i].active != 0) {
            this->voices[i].func_8004BDF8();
        }
    }
    if (this->voices != NULL) {
        delete[] this->voices;
    }
    this->banks->func_8004DA68();
    if (this->banks != NULL) {
        delete this->banks;
    }
    this->banks = NULL;
    this->sounds->func_8004DCF4();
    if (this->sounds != NULL) {
        delete this->sounds;
    }
    this->sounds = NULL;
    this->sets->func_8004C67C();
    if (this->sets != NULL) {
        delete this->sets;
    }
    this->sets = NULL;
}
#else
INCLUDE_ASM("src/main/tu_4D370", func_8004C770);
#endif

#ifdef NON_MATCHING
// Starts `sound` on a voice unless it is already playing: a free voice, else one that has
// finished, else the oldest one that may be cut, else voice 0.
void Unk_8004D350::func_8004C8B8(Unk_8004C158_Owner* owner, Vec3f* pos, s32 effect, Unk_8004DB70* sound) {  // differs: voice search loops shaped differently
    u32 i;
    u32 j;
    u32 oldest;

    if (this->func_8004CDC0(owner, pos, effect, sound) != 0) {
        return;
    }
    for (i = 0; i < NUM_VOICES; i++) {
        if (this->voices[i].active == 0) {
            break;
        }
    }
    if (i == NUM_VOICES) {
        for (i = 0; i < NUM_VOICES; i++) {
            if (this->voices[i].func_8004C00C() == 0) {
                this->voices[i].func_8004BDF8();
                break;
            }
        }
        if (i == NUM_VOICES) {
            oldest = (u32)-1;
            for (j = 0; j < NUM_VOICES; j++) {
                if (this->voices[j].func_8004BDEC() == 0 && this->voices[j].serial < oldest) {
                    i = j;
                    oldest = this->voices[j].serial;
                }
            }
            if (i < NUM_VOICES) {
                this->voices[i].func_8004BDF8();
            }
            if (i == NUM_VOICES) {
                i = 0;
                this->voices[0].func_8004BDF8();
            }
        }
    }
    this->voices[i].func_8004BE54(owner, pos, effect, sound);
    this->voices[i].func_8004C09C();
    this->voices[i].func_8004BF88(this->volume);
}
#else
INCLUDE_ASM("src/main/tu_4D370", func_8004C8B8);
#endif

INCLUDE_RODATA("src/main/tu_4D370", D_800054D0);

INCLUDE_RODATA("src/main/tu_4D370", D_800054DC);

#ifdef NON_MATCHING
// Moves the audio listener to the object at D_80128FD8 (its position and orientation).
void Unk_8004D350::func_8004CAA4() {  // differs: unverified draft (D_80128FD8 used as a GolWorldEntity)
    static const Vec3f D_800054D0 = { 0.0f, 0.0f, 1.0f };
    static const Vec3f D_800054DC = { 0.0f, 1.0f, 0.0f };
    Vec3f pos;
    Vec3f forward;
    Vec3f up;
    Unk_8004D350_Listener* l;

    memset(&pos, 0, sizeof(pos));
    forward = D_800054D0;
    up = D_800054DC;
    if (D_80128FD8 != NULL) {
        GolWorldEntity* e = (GolWorldEntity*)D_80128FD8;
        pos = e->pos;
        e->vfunc17(&forward, &up);
    }
    this->listener->pos = pos;
    this->listener->dirty = 1;
    l = this->listener;
    l->forward = forward;
    l->up = up;
    l->right.x = l->up.y * l->forward.z - l->up.z * l->forward.y;
    l->right.y = l->up.z * l->forward.x - l->up.x * l->forward.z;
    l->right.z = l->up.x * l->forward.y - l->up.y * l->forward.x;
    vec3_normalize(&l->right, &l->right);
    l->dirty = 1;
}
#else
INCLUDE_ASM("src/main/tu_4D370", func_8004CAA4);
#endif

void Unk_8004D350::func_8004CC2C() {
    u8 i = 0;

    do {
        this->voices[i].func_8004BCE0();
        i++;
    } while (i < NUM_VOICES);
}

void Unk_8004D350::func_8004CC90() {
    u8 i = 0;

    do {
        this->voices[i].func_8004BD90();
        i++;
    } while (i < NUM_VOICES);
}

#ifdef NON_MATCHING
// Sets the volume of the voices playing `data` for `group`.
void Unk_8004D350::func_8004CCF4(Unk_8004C158_Owner* owner, Vec3f* pos, s32 effect, Unk_8004DB70* sound, f32 volume) {  // differs: the data/group test is a flag variable in the ROM
    u32 i;

    for (i = 0; i < NUM_VOICES; i++) {
        Unk_8004C158* v = &this->voices[i];

        if (v->effect == effect && v->pos == pos && v->func_8004C00C() != 0) {
            this->voices[i].func_8004BF88(this->volume * volume);
        }
    }
}
#else
INCLUDE_ASM("src/main/tu_4D370", func_8004CCF4);
#endif

#ifdef NON_MATCHING
// Whether a voice is playing `data` for `group`.
s32 Unk_8004D350::func_8004CDC0(Unk_8004C158_Owner* owner, Vec3f* pos, s32 effect, Unk_8004DB70* sound) {  // differs: the data/group test is a flag variable in the ROM
    u32 i;

    for (i = 0; i < NUM_VOICES; i++) {
        Unk_8004C158* v = &this->voices[i];

        if (v->effect == effect && v->pos == pos && v->func_8004C00C() != 0) {
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("src/main/tu_4D370", func_8004CDC0);
#endif

void Unk_8004D350::func_8004CE60() {
    u32 i = 0;

    do {
        if (this->voices[i].func_8004C00C() != 0) {
            this->voices[i].func_8004C050();
            this->voices[i].func_8004BDF8();
        }
        i++;
    } while (i < NUM_VOICES);
}

void Unk_8004D350::func_8004CED4(const char* name) {
    this->sounds->func_8004DB90(name);
}

void Unk_8004D350::func_8004CEF4(u8 volume) {
    u32 i = 0;

    this->volume = volume;
    do {
        if (this->voices[i].func_8004C00C() != 0) {
            this->voices[i].func_8004BF88(volume);
        }
        i++;
    } while (i < NUM_VOICES);
}

void Unk_8004D350::func_8004CF78(s32) {
    u32 i;

    this->func_8004CAA4();
    i = 0;
    do {
        this->voices[i].func_8004BA30();
        if (this->unk4 != 0) {
            this->voices[i].func_8004BBE4();
        }
        i++;
    } while (i < NUM_VOICES);
}

void Unk_8004D350::func_8004CFE8() {
    u32 i = 0;

    do {
        this->voices[i].func_8004BA30();
        if (this->unk4 != 0) {
            this->voices[i].func_8004BBE4();
        }
        i++;
    } while (i < NUM_VOICES);
}

#ifdef NON_MATCHING
// Stops the first playing voice of `group`.
void Unk_8004D350::func_8004D054(Vec3f* pos) {  // differs: voice address operands swapped
    u32 i;

    for (i = 0; i < NUM_VOICES; i++) {
        Unk_8004C158* v = &this->voices[i];

        if (v->pos == pos && v->loop != 0) {
            v->func_8004BDF8();
            return;
        }
    }
}
#else
INCLUDE_ASM("src/main/tu_4D370", func_8004D054);
#endif

#ifdef NON_MATCHING
// Stops the first voice of `group`.
void Unk_8004D350::func_8004D0B8(Vec3f* pos) {  // differs: loop shape (index and offset counters)
    u32 i;

    for (i = 0; i < NUM_VOICES; i++) {
        if (this->voices[i].pos == pos) {
            this->voices[i].func_8004BDF8();
            return;
        }
    }
}
#else
INCLUDE_ASM("src/main/tu_4D370", func_8004D0B8);
#endif

#ifdef NON_MATCHING
// Stops the voices playing `data` for `group`.
void Unk_8004D350::func_8004D11C(Vec3f* pos, s32 effect) {  // differs: the data/group test is a flag variable in the ROM
    u32 i;

    for (i = 0; i < NUM_VOICES; i++) {
        Unk_8004C158* v = &this->voices[i];

        if (v->effect == effect && v->pos == pos) {
            v->func_8004C050();
            this->voices[i].func_8004BDF8();
        }
    }
}
#else
INCLUDE_ASM("src/main/tu_4D370", func_8004D11C);
#endif

#ifdef NON_MATCHING
// Takes the audio driver's listener.
void Unk_8004D350::func_8004D1C0() {  // differs: unverified now that vfunc11 takes the listener
    Unk_80000830* driver = D_8006AB20;

    this->sets->func_8004C530();
    this->listener = (Unk_8004D350_Listener*)driver->vfunc9();
    driver->vfunc11((Unk_8003C700*)this->listener);
}
#else
INCLUDE_ASM("src/main/tu_4D370", func_8004D1C0);
#endif

void Unk_8004D350::func_8004D22C(const char* name) {
    this->sets->func_8004C618(name);
}

#ifdef NON_MATCHING
// Creates the sound sets, the registry, the bank list and the eight voices.
void Unk_8004D350::func_8004D24C() {  // differs: unverified draft
    this->active = 1;
    this->sets = new Unk_8004C74C;
    this->sets->func_8004C714();
    this->sounds = new Unk_8004DDA0;
    this->sounds->func_8004DD68();
    this->banks = new Unk_8004DB44;
    this->banks->func_8004DB0C();
    this->voices = new Unk_8004C158[NUM_VOICES];
}
#else
INCLUDE_ASM("src/main/tu_4D370", func_8004D24C);
#endif


Unk_8004D350::~Unk_8004D350() {
    D_80076D50 = NULL;
}

Unk_8004D350::Unk_8004D350() {
    this->volume = 100;
    this->active = 0;
    this->unk4 = 0;
    this->sets = NULL;
    this->sounds = NULL;
    this->banks = NULL;
    D_80076D50 = this;
}
