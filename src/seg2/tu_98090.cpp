#include "common.h"
#include "src/seg2/tu_98090.h"
#include "src/seg2/tu_8BA90.h"
#include "src/seg2/tu_885D0.h"
#include "src/seg2/tu_93B60.h"
#include "src/seg2/tu_94AA0.h"
#include "src/seg2/tu_A2C70.h"
#include "src/seg2/tu_CA860.h"
#include "src/main/tu_DD50.h"
#include "types/unk_800B1B40.h"

Unk_800B4A38* D_80127530 = NULL;

// Loads `<TYPE>.LDB` for the level's hazard type (func_800CD56C), if it has one.
void Unk_800B4A38::func_800CFCB0() {
    char path[64];
    u32 type = func_800CD56C(D_80127330, D_8006AB10->unkE4);
    s32 found = TRUE;
    switch (type) {
        case 1:
            strcpy(path, "ALIEN");
            break;
        case 2:
            strcpy(path, "BRAIN");
            break;
        case 3:
            strcpy(path, "DYNAMITE");
            break;
        case 4:
            strcpy(path, "FLAG");
            break;
        case 5:
            strcpy(path, "FIRE");
            break;
        case 6:
            strcpy(path, "ZOMBIE");
            break;
        case 7:
            strcpy(path, "FROG");
            break;
        case 9:
            strcpy(path, "MBOX");
            break;
        case 10:
            strcpy(path, "ANIMAL");
            break;
        case 0:
        default:
            found = FALSE;
            break;
    }
    if (found) {
        strcat(path, ".LDB");
        func_800C4D2C(path, this, 1, 0);
    }
}

void* Unk_800B4A38::vfunc1(Unk_800CEAC0* arg, s32 a2) {
    return func_800DCA68(unk48, arg, a2);
}

void Unk_800B4A38::func_800CFE9C() {
    Unk_800B47B0::func_800CABF0();
    unk48 = NULL;
}

static inline Unk_800CB930* Unk_800B4A38_cwd() {
    return D_801272F0;
}

// Loads the section from path in directory dir, then the hazard's own script.
void Unk_800B4A38::func_800CFEC4(const char* dir, const char* path) {
    Unk_800CB930* cwd = Unk_800B4A38_cwd();
    Unk_800B1B40* game;
    cwd->func_800CB804(dir);
    strcpy(name, dir);
    unk0 = D_80128710;
    unk48 = D_80128010;
    game = D_801258D0;
    func_800C4D2C(path, this, game->vfunc8(), 0);
    if (game->vfunc8()) {
        func_800CFCB0();
    }
    cwd->func_800CB780();
}

Unk_800B4A38::~Unk_800B4A38() {
    D_80127530 = NULL;
}

Unk_800B4A38::Unk_800B4A38() {
    unk48 = NULL;
    D_80127530 = this;
}

void Unk_800B4A38::func_800D0000(char* out) {
    func_8000D2FC(out, unk6C);
}

void Unk_800B4A38::func_800D0024(const char* name) {
    func_8000D2FC(unk6C, name);
}

void* Unk_800B4A38::vfunc2() {
    return unk48;
}

Unk_800B4A38* Unk_800B4A38::func_800D004C() {
    return D_80127530;
}

// The atlas names of the destructor and the vtable until the atlas has the compiler's.
asm(".globl func_800CFF94\n.set func_800CFF94, _._12Unk_800B4A38\n"
    ".set D_800B4A38, _vt.12Unk_800B4A38");
