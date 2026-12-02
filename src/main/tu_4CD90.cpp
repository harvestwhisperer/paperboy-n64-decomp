#include "common.h"
#include "types/audio.h"
#include "types/gol_stream.h"
#include "src/main/tu_43DD0.h"
#include "src/main/tu_4ECE0.h"
#include "src/main/tu_9E10.h"
#include "src/main/tu_DD50.h"

inline void GolStream::setCurrentDir(const char* src) {
    if (src) {
        strncpy(D_80076404, src, 256);
        D_80076404[255] = '\0';
    } else {
        D_80076404[0] = '\0';
    }
}

// The index of the effect with this name (case-insensitive, 8 characters), or -1.
s32 Unk_8004C4B0::func_8004C190(const char* name) {
    u32 i;
    for (i = 0; i < this->count; i++) {
        if (func_8000D374(name, this->names[i]) == 0) {
            return (s16)i;
        }
    }
    return -1;
}

void Unk_8004C4B0::func_8004C20C() {
    if (this->names != NULL) {
        delete[] this->names;
    }
    this->names = NULL;
}

void Unk_8004C4B0::func_8004C244(const char* name, u16 i, s32 flag) {
    func_8000D2FC(this->names[i], name);
    this->flags[i] = flag != 0;
}

void Unk_8004C4B0::func_8004C2A0(u32 count) {
    this->count = count;
    this->names = new char[count][8];
    this->flags = new s32[this->count];
}

// Unloads: frees the flags and the bank.
void Unk_8004C4B0::func_8004C2E0() {
    Unk_80000830* player;
    this->loaded = 0;
    if (this->flags != NULL) {
        delete[] this->flags;
    }
    this->flags = NULL;
    player = D_8006AB20;
    this->bank->vfunc2();
    player->vfunc8(this->bank);
    this->bank = NULL;
}

// Loads the bank `<name>` from GAMEDATA\AUDIO\AUDION64, then its effect names from
// GAMEDATA\AUDIO (func_8004E0E0).
void Unk_8004C4B0::func_8004C360(const char* name, u8 slot) {
    char bankName[16];
    this->loaded = 1;
    this->bank = D_8006AB20->vfunc7();
    GolStream::setCurrentDir("GAMEDATA\\AUDIO\\AUDION64");
    func_8000D2C0(bankName, name);
    this->bank->vfunc1(bankName);
    GolStream::setCurrentDir("GAMEDATA\\AUDIO");
    func_8004E0E0(name, slot);
    GolStream::setCurrentDir("GAMEDATA");
}

RODATA_JUNK("0x00, 0x00, 0x00");

#ifdef NON_MATCHING
Unk_8004C4B0::~Unk_8004C4B0() {  // differs: matches; waits for the atlas to name it _._12Unk_8004C4B0
}
#else
INCLUDE_ASM("src/main/tu_4CD90", func_8004C48C);
#endif

Unk_8004C4B0::Unk_8004C4B0() {
    this->loaded = 0;
    this->count = 0;
    this->bank = NULL;
    this->names = NULL;
    this->flags = NULL;
}
