#include "common.h"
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
// Stops every voice and frees the voices, the bank list, the registry and the unkC object.
void Unk_8004D350::func_8004C770() {  // differs: unverified draft (the voice array has a cookie)
    u32 i;

    this->active = 0;
    D_8006AB20->vfunc10((Unk_8003C700*)this->listener);
    for (i = 0; i < NUM_VOICES; i++) {
        if (this->voices[i].unk0 != 0) {
            func_8004BDF8(&this->voices[i]);
        }
    }
    if (this->voices != NULL) {
        Unk_8004D350_Voice* v = this->voices + ((s32*)this->voices)[-2];

        while (v != this->voices) {
            v--;
            func_8004C134(v, 2);
        }
        delete[] (u8*)((s32*)this->voices - 2);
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
    func_8004C67C(this->unkC);
    if (this->unkC != NULL) {
        func_8004C720(this->unkC, 3);
    }
    this->unkC = NULL;
}
#else
INCLUDE_ASM("src/main/tu_4D370", func_8004C770);
#endif

#ifdef NON_MATCHING
// Starts `sound` on a voice unless it is already playing: a free voice, else one that has
// finished, else the oldest one that may be cut, else voice 0.
void Unk_8004D350::func_8004C8B8(s32 arg1, s32 group, s32 data, Unk_8004DB70* sound) {  // differs: voice search loops shaped differently
    u32 i;
    u32 j;
    u32 oldest;

    if (this->func_8004CDC0(arg1, group, data, sound) != 0) {
        return;
    }
    for (i = 0; i < NUM_VOICES; i++) {
        if (this->voices[i].unk0 == 0) {
            break;
        }
    }
    if (i == NUM_VOICES) {
        for (i = 0; i < NUM_VOICES; i++) {
            if (func_8004C00C(&this->voices[i]) == 0) {
                func_8004BDF8(&this->voices[i]);
                break;
            }
        }
        if (i == NUM_VOICES) {
            oldest = (u32)-1;
            for (j = 0; j < NUM_VOICES; j++) {
                if (func_8004BDEC(&this->voices[j]) == 0 && this->voices[j].startTime < oldest) {
                    i = j;
                    oldest = this->voices[j].startTime;
                }
            }
            if (i < NUM_VOICES) {
                func_8004BDF8(&this->voices[i]);
            }
            if (i == NUM_VOICES) {
                i = 0;
                func_8004BDF8(&this->voices[0]);
            }
        }
    }
    func_8004BE54(&this->voices[i], arg1, group, data, sound);
    func_8004C09C(&this->voices[i]);
    func_8004BF88(&this->voices[i], this->volume);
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
        func_8004BCE0(&this->voices[i]);
        i++;
    } while (i < NUM_VOICES);
}

void Unk_8004D350::func_8004CC90() {
    u8 i = 0;

    do {
        func_8004BD90(&this->voices[i]);
        i++;
    } while (i < NUM_VOICES);
}

#ifdef NON_MATCHING
// Sets the volume of the voices playing `data` for `group`.
void Unk_8004D350::func_8004CCF4(s32 arg1, s32 group, s32 data, Unk_8004DB70* sound, f32 arg5) {  // differs: the data/group test is a flag variable in the ROM
    u32 i;

    for (i = 0; i < NUM_VOICES; i++) {
        Unk_8004D350_Voice* v = &this->voices[i];

        if (v->data == data && v->group == group && func_8004C00C(v) != 0) {
            func_8004BF88(&this->voices[i], this->volume * arg5);
        }
    }
}
#else
INCLUDE_ASM("src/main/tu_4D370", func_8004CCF4);
#endif

#ifdef NON_MATCHING
// Whether a voice is playing `data` for `group`.
s32 Unk_8004D350::func_8004CDC0(s32 arg1, s32 group, s32 data, Unk_8004DB70* sound) {  // differs: the data/group test is a flag variable in the ROM
    u32 i;

    for (i = 0; i < NUM_VOICES; i++) {
        Unk_8004D350_Voice* v = &this->voices[i];

        if (v->data == data && v->group == group && func_8004C00C(v) != 0) {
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
        if (func_8004C00C(&this->voices[i]) != 0) {
            func_8004C050(&this->voices[i]);
            func_8004BDF8(&this->voices[i]);
        }
        i++;
    } while (i < NUM_VOICES);
}

void Unk_8004D350::func_8004CED4(s32 arg) {
    this->sounds->func_8004DB90(arg);
}

void Unk_8004D350::func_8004CEF4(u8 volume) {
    u32 i = 0;

    this->volume = volume;
    do {
        if (func_8004C00C(&this->voices[i]) != 0) {
            func_8004BF88(&this->voices[i], volume);
        }
        i++;
    } while (i < NUM_VOICES);
}

void Unk_8004D350::func_8004CF78() {
    u32 i;

    this->func_8004CAA4();
    i = 0;
    do {
        func_8004BA30(&this->voices[i]);
        if (this->unk4 != 0) {
            func_8004BBE4(&this->voices[i]);
        }
        i++;
    } while (i < NUM_VOICES);
}

void Unk_8004D350::func_8004CFE8() {
    u32 i = 0;

    do {
        func_8004BA30(&this->voices[i]);
        if (this->unk4 != 0) {
            func_8004BBE4(&this->voices[i]);
        }
        i++;
    } while (i < NUM_VOICES);
}

#ifdef NON_MATCHING
// Stops the first playing voice of `group`.
void Unk_8004D350::func_8004D054(s32 group) {  // differs: voice address operands swapped
    u32 i;

    for (i = 0; i < NUM_VOICES; i++) {
        Unk_8004D350_Voice* v = &this->voices[i];

        if (v->group == group && v->unk4 != 0) {
            func_8004BDF8(v);
            return;
        }
    }
}
#else
INCLUDE_ASM("src/main/tu_4D370", func_8004D054);
#endif

#ifdef NON_MATCHING
// Stops the first voice of `group`.
void Unk_8004D350::func_8004D0B8(s32 group) {  // differs: loop shape (index and offset counters)
    u32 i;

    for (i = 0; i < NUM_VOICES; i++) {
        if (this->voices[i].group == group) {
            func_8004BDF8(&this->voices[i]);
            return;
        }
    }
}
#else
INCLUDE_ASM("src/main/tu_4D370", func_8004D0B8);
#endif

#ifdef NON_MATCHING
// Stops the voices playing `data` for `group`.
void Unk_8004D350::func_8004D11C(s32 group, s32 data) {  // differs: the data/group test is a flag variable in the ROM
    u32 i;

    for (i = 0; i < NUM_VOICES; i++) {
        Unk_8004D350_Voice* v = &this->voices[i];

        if (v->data == data && v->group == group) {
            func_8004C050(v);
            func_8004BDF8(&this->voices[i]);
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

    func_8004C530(this->unkC);
    this->listener = (Unk_8004D350_Listener*)driver->vfunc9();
    driver->vfunc11((Unk_8003C700*)this->listener);
}
#else
INCLUDE_ASM("src/main/tu_4D370", func_8004D1C0);
#endif

void Unk_8004D350::func_8004D22C() {
    func_8004C618(this->unkC);
}

#ifdef NON_MATCHING
// Creates the unkC object, the registry, the bank list and the eight voices.
void Unk_8004D350::func_8004D24C() {  // differs: unverified draft (the voice array has a cookie)
    s32* block;
    s32 i;

    this->active = 1;
    this->unkC = func_8004C74C(operator new(0x14));
    func_8004C714(this->unkC);
    this->sounds = new Unk_8004DDA0;
    this->sounds->func_8004DD68();
    this->banks = new Unk_8004DB44;
    this->banks->func_8004DB0C();
    block = (s32*)operator new[](8 + NUM_VOICES * sizeof(Unk_8004D350_Voice));
    block[1] = NUM_VOICES;
    for (i = 0; i < NUM_VOICES; i++) {
        func_8004C158((u8*)(block + 2) + i * sizeof(Unk_8004D350_Voice));
    }
    this->voices = (Unk_8004D350_Voice*)(block + 2);
}
#else
INCLUDE_ASM("src/main/tu_4D370", func_8004D24C);
#endif

#ifdef NON_MATCHING
// differs: needs the atlas rename func_8004D324 -> _._12Unk_8004D350
Unk_8004D350::~Unk_8004D350() {
    D_80076D50 = NULL;
}
#else
INCLUDE_ASM("src/main/tu_4D370", func_8004D324);
#endif

Unk_8004D350::Unk_8004D350() {
    this->volume = 100;
    this->active = 0;
    this->unk4 = 0;
    this->unkC = NULL;
    this->sounds = NULL;
    this->banks = NULL;
    D_80076D50 = this;
}
