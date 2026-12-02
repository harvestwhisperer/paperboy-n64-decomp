#include "common.h"
#include "types/unk_8004b74c.h"
#include "types/audio.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_4D0D0.h"

Unk_8004C74C* D_80076D40 = NULL;

// Sizes set `slot` for `count` effect names.
void Unk_8004C74C::func_8004C4D0(u8 slot, u32 count) {
    this->banks[slot]->func_8004C2A0(count);
}

// Names effect `i` of set `slot`.
void Unk_8004C74C::func_8004C4FC(const char* name, u8 slot, u16 i, s32 flag) {
    this->banks[slot]->func_8004C244(name, i, flag);
}

// Frees every set's names.
void Unk_8004C74C::func_8004C530() {
    u8 i;
    for (i = 0; i < this->count; i++) {
        this->banks[i]->func_8004C20C();
    }
}

// The id of the effect called `name` in any set ((set << 16) | index), or -1.
s32 Unk_8004C74C::func_8004C590(const char* name) {
    u8 i;
    for (i = 0; i < this->count; i++) {
        s16 index = this->banks[i]->func_8004C190(name);
        if (index >= 0) {
            return (i << 16) + index;
        }
    }
    return -1;
}

// Loads the sound set `name` into the next slot.
void Unk_8004C74C::func_8004C618(const char* name) {
    Unk_8004C4B0* set = new Unk_8004C4B0;
    u8 slot = this->count++;
    this->banks[slot] = set;
    set->func_8004C360(name, slot);
}

// Unloads and deletes every set, last first.
void Unk_8004C74C::func_8004C67C() {
    this->active = 0;
    for (this->count--; this->count != 0xFF; this->count--) {
        this->banks[this->count]->func_8004C2E0();
        delete this->banks[this->count];
    }
}

void Unk_8004C74C::func_8004C714() {
    this->active = 1;
}

Unk_8004C74C::~Unk_8004C74C() {
    D_80076D40 = NULL;
}

Unk_8004C74C::Unk_8004C74C() {
    this->active = 0;
    this->count = 0;
    D_80076D40 = this;
}
