#include "common.h"
#include "types/unk_80142D84.h"
#include "types/unk_80003AD8.h"
#include "types/unk_8012D0D0.h"
#include "types/unk_80148174.h"
#include "types/app.h"
#include "types/gol_bin_parser.h"
#include "types/unk_800400C0.h"
#include "src/main/tu_4BF90.h"
#include "src/main/tu_8260.h"
#include "src/seg3/tu_10A650.h"

// The movie destructor keeps its placeholder name (tu_108B60).
__asm__(".set _._18Unk_80142D84_Movie, func_801422B4\n");

// Loads a movie set from `path` (`.cdb`; text when not `binary`): the worlds' names (token
// 0x28) and the movies (token 0x27); then makes and loads the worlds and finds the movies'
// models in them.
#ifdef NON_MATCHING
// differs: matches; the text parser's local vtable copy and implicit destructor need their atlas names (_vt.12Unk_8012CA50, _._12Unk_8012CA50)
void Unk_80142D84::func_80142320(Unk_80003278* platform, GolRenderDevice* device, const char* path, s32 binary) {
    GolFileParser* p;
    u32 token;
    u32 i;

    if (this->platform != NULL) {
        vfunc3();
    }
    this->platform = platform;
    this->device = device;
    if (binary) {
        p = new GolBinParser;
        if (p == NULL) {
            __assert("", 0, 0, 0);
        }
        p->setExtension(".cdb");
    } else {
        p = new Unk_8012CA50;
        if (p == NULL) {
            __assert("", 0, 0, 0);
        }
    }
    p->selectDriver(path);
    while ((token = p->nextToken()) != 0) {
        switch (token) {
            case 0x28:
                func_80142C0C(p);
                break;
            case 0x27:
                func_8014266C(p);
                break;
            default:
                p->parseError(0);
                break;
        }
    }
    p->close();
    delete p;
    func_80142B38(binary);
    for (i = 0; i < movieCount; i++) {
        movies[i].func_80141800();
    }
}
#else
INCLUDE_RODATA("src/seg3/tu_10A650", D_8012CA40);
INCLUDE_ASM("src/seg3/tu_10A650", func_80142320);
INCLUDE_RODATA("src/seg3/tu_10A650", D_8012CA50);
INCLUDE_RODATA("src/seg3/tu_10A650", D_8012CB00);
__asm__(".globl _vt.12Unk_80142D84\n.set _vt.12Unk_80142D84, D_8012CB00\n");
#endif

// Frees the worlds (through the platform) and the movies.
void Unk_80142D84::vfunc3() {
    u32 i;

    if (worlds != NULL) {
        if (platform != NULL) {
            for (i = 0; i < worldCount; i++) {
                if (worlds[i] != NULL) {
                    worlds[i]->vfunc7();
                    platform->vfunc15(worlds[i]);
                }
            }
        }
        if (worlds != NULL) {
            delete[] worlds;
        }
    }
    if (worldNames != NULL) {
        delete[] worldNames;
    }
    if (movies != NULL) {
        delete[] movies;
    }
    GolNameTable::vfunc3();
    listener = NULL;
    platform = NULL;
    device = NULL;
    worldCount = 0;
    worlds = NULL;
    worldNames = NULL;
    movieCount = 0;
    movies = NULL;
}

// Reads the movies: `[ 0x27 name movie ... ]`, each named in the set's name table.
#ifdef NON_MATCHING
// differs: the loop is rotated here and its counter is set up earlier; its "" literal is func_80142320's (asm)
void Unk_80142D84::func_8014266C(GolFileParser* p) {
    char name[8];
    u32 i;

    movieCount = p->beginArray();
    GolNameTable::vfunc2(movieCount);
    func_8004B3BC(D_80148340);
    movies = new Unk_80142D84_Movie[movieCount];
    func_8004B390();
    i = 0;
    if (movies == NULL) {
        __assert("", 0, 0, 0);
    }
    for (; i < movieCount; i++) {
        p->expectToken(0x27);
        p->nextToken();
        strncpy(name, (char*)p->stringValue, 8);
        addName(name, &movies[i]);
        movies[i].func_80140BE0(this, p);
    }
    p->expectToken(6);
}
#else
INCLUDE_ASM("src/seg3/tu_10A650", func_8014266C);
#endif

void func_801427DC(s32 heap) {
    D_80148340 = heap;
}

void Unk_80142D84::func_801427E8(f32 x) {
    u32 i;

    for (i = 0; i < worldCount; i++) {
        worlds[i]->func_801468E8(x);
    }
}

// Track `track` of `.maf` resource `maf` of world `world`.
Unk_80148174* Unk_80142D84::func_80142854(u32 world, u32 maf, u32 track) {
    return &worlds[world]->vfunc20(maf)->tracks[track];
}

Unk_8012D0D0* Unk_80142D84::func_801428B0(u32 world, u32 maf) {
    return worlds[world]->vfunc20(maf);
}

Unk_800031C0* Unk_80142D84::func_801428EC(u32 world, u32 billboard) {
    return worlds[world]->vfunc19(billboard);
}

// A world's name table at `offset` (Unk_8012CF40 0xA4..0xEB, six GolNameTables, not modelled yet).
static inline GolNameTable* worldTable(Unk_80003AD8* w, u32 offset) {
    return (GolNameTable*)((u8*)w + offset);
}

static inline void* findIn(GolNameTable* t, const char* name) {
    if (t->entries == NULL) {
        return NULL;
    }
    return t->findByName(name);
}

// The bsp model named `name` in any world.
void* Unk_80142D84::func_80142928(const char* name) {
    u32 i;

    for (i = 0; i < worldCount; i++) {
        void* r = findIn(worldTable(worlds[i], 0xC8), name);
        if (r != NULL) {
            return r;
        }
    }
    return NULL;
}

// The jointed model named `name` in any world.
void* Unk_80142D84::func_801429AC(const char* name) {
    u32 i;

    for (i = 0; i < worldCount; i++) {
        void* r = findIn(worldTable(worlds[i], 0xBC), name);
        if (r != NULL) {
            return r;
        }
    }
    return NULL;
}

// The model named `name` in any world.
void* Unk_80142D84::func_80142A30(const char* name) {
    u32 i;

    for (i = 0; i < worldCount; i++) {
        void* r = findIn(worldTable(worlds[i], 0xB0), name);
        if (r != NULL) {
            return r;
        }
    }
    return NULL;
}

// The camera named `name` in any world.
GolCameraBase* Unk_80142D84::func_80142AB4(const char* name) {
    u32 i;

    for (i = 0; i < worldCount; i++) {
        GolCameraBase* r = (GolCameraBase*)findIn(worldTable(worlds[i], 0xE0), name);
        if (r != NULL) {
            return r;
        }
    }
    return NULL;
}

// Makes the worlds (through the platform) and loads them by name.
void Unk_80142D84::func_80142B38(s32 binary) {
    u32 i;

    if (worldNames != NULL) {
        for (i = 0; i < worldCount; i++) {
            worlds[i] = platform->vfunc2();
            worlds[i]->vfunc6(device, worldNames[i], binary, 1.0f);
        }
    }
}

// Reads the worlds' names: `[ name ... ]`.
#ifdef NON_MATCHING
// differs: matches; its "" literal is func_80142320's (asm)
void Unk_80142D84::func_80142C0C(GolFileParser* p) {
    u32 i;

    worldCount = p->beginArray();
    func_8004B3BC(D_80148340);
    worlds = new Unk_80003AD8*[worldCount];
    worldNames = new char[worldCount][9];
    func_8004B390();
    if (worlds == NULL || worldNames == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < worldCount; i++) {
        char* n;
        p->nextToken();
        strncpy(worldNames[i], (char*)p->stringValue, 8);
        n = (char*)(i * sizeof(*worldNames) + (u32)worldNames);
        n[8] = '\0';
    }
    p->expectToken(6);
}
#else
INCLUDE_ASM("src/seg3/tu_10A650", func_80142C0C);
#endif

void Unk_80142D84::func_80142D18() {
    listener = NULL;
    platform = NULL;
    device = NULL;
    worldCount = 0;
    worlds = NULL;
    worldNames = NULL;
    movieCount = 0;
    movies = NULL;
}

#ifdef NON_MATCHING
// differs: matches; needs its atlas name (_._12Unk_80142D84)
Unk_80142D84::~Unk_80142D84() {
    vfunc3();
}
#else
INCLUDE_ASM("src/seg3/tu_10A650", func_80142D3C);
#endif

Unk_80142D84::Unk_80142D84() {
    func_80142D18();
}

#ifndef NON_MATCHING
INCLUDE_ASM("src/seg3/tu_10A650", func_80142DC0);
#endif

Unk_80003AD8* Unk_80142D84::func_80142DDC(u32 i) {
    return worlds[i];
}

u32 Unk_80142D84::func_80142DF4() {
    return worldCount;
}

void Unk_80142D84::func_80142E00(Unk_8013F998* l) {
    listener = l;
}

Unk_8013F998* Unk_80142D84::func_80142E08() {
    return listener;
}

// The movie named `name`.
Unk_80142D84_Movie* Unk_80142D84::func_80142E14(const char* name) {
    if (entries == NULL) {
        return NULL;
    }
    return (Unk_80142D84_Movie*)findByName(name);
}

Unk_80142D84_Movie* Unk_80142D84::func_80142E3C(u32 i) {
    return &movies[i];
}

u32 Unk_80142D84::func_80142E5C() {
    return movieCount;
}

s32 Unk_80142D84::func_80142E68() {
    return platform != NULL;
}
