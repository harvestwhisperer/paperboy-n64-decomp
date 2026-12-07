#include "common.h"
#include "types/sound_front_end.h"
#include "types/audio.h"
#include "src/main/heap_pool_global.h"
#include "src/main/sfx_set_table.h"

SfxSetTable* gSfxSetTable = NULL;

// Sizes set `slot` for `count` effect names.
void SfxSetTable::allocateNames(u8 slot, u32 count) {
    this->banks[slot]->allocateNames(count);
}

// Names effect `i` of set `slot`.
void SfxSetTable::setEffectName(const char* name, u8 slot, u16 i, s32 flag) {
    this->banks[slot]->setEffectName(name, i, flag);
}

// Frees every set's names.
void SfxSetTable::freeAllNames() {
    u8 i;
    for (i = 0; i < this->count; i++) {
        this->banks[i]->freeNames();
    }
}

// The id of the effect called `name` in any set ((set << 16) | index), or -1.
s32 SfxSetTable::findEffect(const char* name) {
    u8 i;
    for (i = 0; i < this->count; i++) {
        s16 index = this->banks[i]->findEffect(name);
        if (index >= 0) {
            return (i << 16) + index;
        }
    }
    return -1;
}

// Loads the sound set `name` into the next slot.
void SfxSetTable::loadSet(const char* name) {
    SfxSet* set = new SfxSet;
    u8 slot = this->count++;
    this->banks[slot] = set;
    set->load(name, slot);
}

// Unloads and deletes every set, last first.
void SfxSetTable::unloadAll() {
    this->active = 0;
    for (this->count--; this->count != 0xFF; this->count--) {
        this->banks[this->count]->unload();
        delete this->banks[this->count];
    }
}

void SfxSetTable::activate() {
    this->active = 1;
}

SfxSetTable::~SfxSetTable() {
    gSfxSetTable = NULL;
}

SfxSetTable::SfxSetTable() {
    this->active = 0;
    this->count = 0;
    gSfxSetTable = this;
}
