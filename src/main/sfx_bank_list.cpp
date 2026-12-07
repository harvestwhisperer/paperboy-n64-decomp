#include "common.h"
#include "types/sfx.h"
#include "src/main/sfx_bank_list.h"
#include "src/main/srb_reader.h"
#include "src/main/name_utils.h"

SfxBankList* gSfxBankList = NULL;

// Grows the bank array by 20.
static inline void SfxBankList_grow(SfxBankList* list) {
    SfxBank** banks = new SfxBank*[list->capacity + 20];

    if (list->capacity != 0) {
        memcpy(banks, list->banks, list->capacity * sizeof(SfxBank*));
        if (list->banks != NULL) {
            delete[] list->banks;
        }
    }
    list->banks = banks;
    list->capacity += 20;
}

// Loads the bank `name` ("GAMEDATA\AUDIO\<name>.SRB") as the next entry.
static inline SfxBank* SfxBankList_load(SfxBankList* list, const char* name) {
    SfxBank* bank;

    if (list->count >= list->capacity) {
        SfxBankList_grow(list);
    }
    bank = new SfxBank;
    list->banks[list->count] = bank;
    bank->setName(name);
    SfxBank_ReadSrb(name, bank);
    list->count++;
    return list->banks[list->count - 1];
}

// The bank `name`, loaded when not yet present.
SfxBank* SfxBankList::get(const char* name) {
    u32 i;

    for (i = 0; i < this->count; i++) {
        s32 cmp = Name8_ICompare(name, this->banks[i]->name);
        if (cmp == 0) {
            return this->banks[i];
        }
    }
    return SfxBankList_load(this, name);
}

void SfxBankList::load(const char* name) {
    SfxBankList_load(this, name);
}

void SfxBankList::grow() {
    SfxBankList_grow(this);
}


void SfxBankList::releaseAll() {
    this->active = 0;
    while (this->count != 0) {
        this->count--;
        this->banks[this->count]->release();
        delete this->banks[this->count];
    }
    if (this->capacity != 0) {
        if (this->banks != NULL) {
            delete[] this->banks;
        }
        this->capacity = 0;
    }
}

void SfxBankList::activate() {
    this->active = 1;
}


SfxBankList::~SfxBankList() {
    gSfxBankList = NULL;
}

SfxBankList::SfxBankList() {
    this->active = 0;
    this->banks = NULL;
    this->count = 0;
    this->capacity = 0;
    gSfxBankList = this;
}
