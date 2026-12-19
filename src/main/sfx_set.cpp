#include "common.h"
#include "types/audio.h"
#include "types/gol_stream.h"
#include "src/main/gol_stream.h"
#include "src/main/smb_reader.h"
#include "src/main/game_music.h"
#include "src/main/name_utils.h"

SfxSet::SfxSet() {
    this->loaded = 0;
    this->count = 0;
    this->bank = NULL;
    this->names = NULL;
    this->loops = NULL;
}

SfxSet::~SfxSet() {
}

// Loads the bank `<name>` from GAMEDATA\AUDIO\AUDION64, then its effect names from
// GAMEDATA\AUDIO (SfxSet_ReadSmb).
void SfxSet::load(const char* name, u8 slot) {
    char bankName[16];
    this->loaded = 1;
    this->bank = gGameMusic->createSoundBank();
    GolStream::setCurrentDir("GAMEDATA\\AUDIO\\AUDION64");
    Name8_ToString(bankName, name);
    this->bank->load(bankName);
    GolStream::setCurrentDir("GAMEDATA\\AUDIO");
    SfxSet_ReadSmb(name, slot);
    GolStream::setCurrentDir("GAMEDATA");
}

// Unloads: frees the flags and the bank.
void SfxSet::unload() {
    GameMusic* player;
    this->loaded = 0;
    if (this->loops != NULL) {
        delete[] this->loops;
    }
    this->loops = NULL;
    player = gGameMusic;
    this->bank->unload();
    player->destroySoundBank(this->bank);
    this->bank = NULL;
}

void SfxSet::allocateNames(u32 count) {
    this->count = count;
    this->names = new char[count][8];
    this->loops = new s32[this->count];
}

void SfxSet::setEffectName(const char* name, u16 i, s32 flag) {
    Name8_ToBaseName(this->names[i], name);
    this->loops[i] = flag != 0;
}

void SfxSet::freeNames() {
    if (this->names != NULL) {
        delete[] this->names;
    }
    this->names = NULL;
}

// The index of the effect with this name (case-insensitive, 8 characters), or -1.
s32 SfxSet::findEffect(const char* name) {
    u32 i;
    for (i = 0; i < this->count; i++) {
        if (Name8_ICompare(name, this->names[i]) == 0) {
            return (s16)i;
        }
    }
    return -1;
}

RODATA_JUNK("0x00, 0x00, 0x00");
