#include "common.h"
#include "types/sfx.h"
#include "src/main/tu_4DF80.h"
#include "src/main/tu_4D370.h"
#include "src/main/tu_4E3C0.h"
#include "src/main/tu_DD50.h"

void Unk_8004D5DC::func_8004D380(s32 arg1, u16 id, f32 arg3) {
    Unk_8004DB70* sound = this->bank->func_8004D614(id);

    if (sound != NULL) {
        Unk_8004D350* player;
        s32 data = sound->effect;
        player = D_80076D50;
        player->func_8004CCF4(arg1, this->group, data, sound, arg3);
    }
}

s32 Unk_8004D5DC::func_8004D3EC(s32 arg1, u16 id) {
    Unk_8004DB70* sound = this->bank->func_8004D614(id);

    if (sound != NULL) {
        Unk_8004D350* player;
        s32 data = sound->effect;
        player = D_80076D50;
        return player->func_8004CDC0(arg1, this->group, data, sound);
    }
    return 0;
}

void Unk_8004D5DC::func_8004D44C() {
    D_80076D50->func_8004D054(this->group);
}

void Unk_8004D5DC::func_8004D478() {
    D_80076D50->func_8004D0B8(this->group);
}

s32 Unk_8004D5DC::func_8004D4A4(u16 id) {
    return this->bank->func_8004D614(id) != NULL;
}

void Unk_8004D5DC::func_8004D4C8(s32 arg1, u16 id) {
    Unk_8004DB70* sound = this->bank->func_8004D614(id);

    if (sound != NULL) {
        Unk_8004D350* player;
        s32 data = sound->effect;
        player = D_80076D50;
        player->func_8004C8B8(arg1, this->group, data, sound);
    }
}

void Unk_8004D5DC::func_8004D524() {
    this->active = 0;
    if (this->bank != NULL) {
        this->func_8004D478();
    }
    this->bank = NULL;
    this->group = 0;
}

// Opens the bank `bankName` (loading it if needed) for channel group `group`.
void Unk_8004D5DC::func_8004D560(const char* bankName, s32 group) {
    Unk_8004DB44* banks = D_80076D70;

    this->active = 1;
    if (*bankName != '\0') {
        this->bank = banks->func_8004D7C0(bankName);
        if (this->bank != NULL) {
            this->group = group;
        }
    }
}

#ifdef NON_MATCHING
// differs: needs the atlas rename func_8004D5B8 -> _._12Unk_8004D5DC
Unk_8004D5DC::~Unk_8004D5DC() {
}
#else
INCLUDE_ASM("src/main/tu_4DF80", func_8004D5B8);
#endif

Unk_8004D5DC::Unk_8004D5DC() {
    this->active = 0;
    this->group = 0;
    this->bank = NULL;
}

void Unk_8004D7A0::func_8004D5F0(s32 index, u16 id, Unk_8004DB70* sound) {
    this->ids[index] = id;
    this->sounds[index] = sound;
}

// The sound for `id`; a sound with variants yields one of them in turn.
Unk_8004DB70* Unk_8004D7A0::func_8004D614(u16 id) {
    u32 i;

    for (i = 0; i < this->count; i++) {
        if (this->ids[i] == id) {
            Unk_8004DB70* sound = this->sounds[i];

            if (sound != NULL && sound->variantCount != 0) {
                s32 n = D_80076D60++ % (u32)(sound->variantCount + 1) - 1;

                while (n != -1) {
                    sound = sound->variant;
                    n--;
                }
            }
            return sound;
        }
    }
    return NULL;
}

void Unk_8004D7A0::func_8004D6B8(s32 count) {
    if (count != 0) {
        this->count = count;
        this->sounds = new Unk_8004DB70*[count];
        this->ids = new u16[count];
    }
}

void Unk_8004D7A0::func_8004D704() {
    this->loaded = 0;
    if (this->count != 0) {
        if (this->sounds != NULL) {
            delete[] this->sounds;
        }
        if (this->ids != NULL) {
            delete[] this->ids;
        }
    }
}

void Unk_8004D7A0::func_8004D758(const char* name) {
    this->loaded = 1;
    func_8000D2FC(this->name, name);
}

#ifdef NON_MATCHING
// differs: needs the atlas rename func_8004D77C -> _._12Unk_8004D7A0
Unk_8004D7A0::~Unk_8004D7A0() {
}
#else
INCLUDE_ASM("src/main/tu_4DF80", func_8004D77C);
#endif

Unk_8004D7A0::Unk_8004D7A0() {
    this->loaded = 0;
    this->count = 0;
    this->unk6 = 0;
    this->sounds = NULL;
    this->ids = NULL;
}
