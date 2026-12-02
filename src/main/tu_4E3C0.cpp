#include "common.h"
#include "types/sfx.h"
#include "src/main/tu_4E3C0.h"
#include "src/main/tu_4EE50.h"
#include "src/main/tu_DD50.h"

// Grows the bank array by 20.
static inline void Unk_8004DB44_grow(Unk_8004DB44* list) {
    Unk_8004D7A0** banks = new Unk_8004D7A0*[list->capacity + 20];

    if (list->capacity != 0) {
        memcpy(banks, list->banks, list->capacity * sizeof(Unk_8004D7A0*));
        if (list->banks != NULL) {
            delete[] list->banks;
        }
    }
    list->banks = banks;
    list->capacity += 20;
}

// Loads the bank `name` ("GAMEDATA\AUDIO\<name>.SRB") as the next entry.
static inline Unk_8004D7A0* Unk_8004DB44_load(Unk_8004DB44* list, const char* name) {
    Unk_8004D7A0* bank;

    if (list->count >= list->capacity) {
        Unk_8004DB44_grow(list);
    }
    bank = new Unk_8004D7A0;
    list->banks[list->count] = bank;
    bank->func_8004D758(name);
    func_8004E250(name, bank);
    list->count++;
    return list->banks[list->count - 1];
}

// The bank `name`, loaded when not yet present.
Unk_8004D7A0* Unk_8004DB44::func_8004D7C0(const char* name) {
    u32 i;

    for (i = 0; i < this->count; i++) {
        s32 cmp = func_8000D374(name, this->banks[i]->name);
        if (cmp == 0) {
            return this->banks[i];
        }
    }
    return Unk_8004DB44_load(this, name);
}

void Unk_8004DB44::func_8004D908(const char* name) {
    Unk_8004DB44_load(this, name);
}

void Unk_8004DB44::func_8004D9EC() {
    Unk_8004DB44_grow(this);
}

#ifdef NON_MATCHING
// differs: calls the bank destructor _._12Unk_8004D7A0 (func_8004D77C until renamed)
void Unk_8004DB44::func_8004DA68() {
    this->active = 0;
    while (this->count != 0) {
        this->count--;
        this->banks[this->count]->func_8004D704();
        delete this->banks[this->count];
    }
    if (this->capacity != 0) {
        if (this->banks != NULL) {
            delete[] this->banks;
        }
        this->capacity = 0;
    }
}
#else
INCLUDE_ASM("src/main/tu_4E3C0", func_8004DA68);
#endif

void Unk_8004DB44::func_8004DB0C() {
    this->active = 1;
}

#ifdef NON_MATCHING
// differs: needs the atlas rename func_8004DB18 -> _._12Unk_8004DB44
Unk_8004DB44::~Unk_8004DB44() {
    D_80076D70 = NULL;
}
#else
INCLUDE_ASM("src/main/tu_4E3C0", func_8004DB18);
#endif

Unk_8004DB44::Unk_8004DB44() {
    this->active = 0;
    this->banks = NULL;
    this->count = 0;
    this->capacity = 0;
    D_80076D70 = this;
}
