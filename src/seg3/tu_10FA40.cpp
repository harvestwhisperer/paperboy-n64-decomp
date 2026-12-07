#include "common.h"
#include "types/unk_8012D0D0.h"
#include "types/unk_80148174.h"
#include "types/unk_801216E4.h"
#include "types/gol_bin_parser.h"
#include "types/unk_800400C0.h"
#include "src/main/tu_4BF90.h"
#include "src/main/tu_8260.h"
#include "src/seg3/tu_10FA40.h"

// Loads `name` (`.mab`; text when not `binary`): the keys, then the tracks.
#ifdef NON_MATCHING
// differs: matches; the text parser's local vtable copy and implicit destructor need their atlas names (_vt.12Unk_8012D020 for D_8012D020, _._12Unk_8012D020 for func_80147DC4)
void Unk_8012D0D0::vfunc2(GolRenderDevice* device, const char* name, s32 binary) {
    GolFileParser* p;

    if (tracks != NULL) {
        vfunc3();
    }
    if (binary) {
        p = new GolBinParser;
        if (p == NULL) {
            __assert("", 0, 0, 0);
        }
        p->setExtension(".mab");
    } else {
        p = new Unk_8012D020;
        if (p == NULL) {
            __assert("", 0, 0, 0);
        }
    }
    p->selectDriver(name);
    func_80147864(device, p);
    func_801479E4(p);
    p->close();
    delete p;
}
#else
INCLUDE_RODATA("src/seg3/tu_10FA40", D_8012D010);
INCLUDE_ASM("src/seg3/tu_10FA40", func_80147710);
INCLUDE_RODATA("src/seg3/tu_10FA40", D_8012D020);
#endif

// Reads the keys: `[ material frame ... ]` (materials by name in the device's sets).
#ifdef NON_MATCHING
// differs: s4/s5 swapped, the assert's zero arguments; its "" literal is func_80147710's (asm)
void Unk_8012D0D0::func_80147864(GolRenderDevice* device, GolFileParser* p) {
    char name[8];
    u32 i;

    p->nextToken();
    keyCount = p->beginArray();
    func_8004B3BC(D_80148360);
    keys = new Unk_801216E4[keyCount];
    func_8004B390();
    i = 0;
    if (keys == NULL) {
        __assert("", 0, 0, 0);
    }
    for (; i < keyCount; i++) {
        p->nextToken();
        strncpy(name, (char*)p->stringValue, 8);
        keys[i].func_801215FC(device, name, p->readInt());
    }
    if (p->nextToken() != 6) {
        p->parseError(6);
    }
}
#else
INCLUDE_ASM("src/seg3/tu_10FA40", func_80147864);
#endif

// Reads the tracks: `[ 0x28 { 0x27 first count 0x29 length 0x2A fps } ... ]`.
#ifdef NON_MATCHING
// differs: draft: the token checks and the loop are laid out differently; its "" literal is func_80147710's (asm)
void Unk_8012D0D0::func_801479E4(GolFileParser* p) {
    u32 i;

    p->nextToken();
    trackCount = p->beginArray();
    func_8004B3BC(D_80148360);
    tracks = new Unk_80148174[trackCount];
    func_8004B390();
    if (tracks == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < trackCount; i++) {
        s32 first = 0;
        s32 count = 1;
        s32 length = 1;
        s32 fps = 30;
        u32 token;

        if (p->nextToken() != 0x28) {
            p->parseError(5);
        }
        if (p->nextToken() != 5) {
            p->parseError(5);
        }
        while ((token = p->nextToken()) != 6) {
            switch (token) {
                case 0x27:
                    first = p->readInt();
                    count = p->readInt();
                    break;
                case 0x29:
                    length = p->readInt();
                    break;
                case 0x2A:
                    fps = p->readInt();
                    break;
                default:
                    p->parseError(0);
                    break;
            }
        }
        tracks[i].func_801480EC(first, count, length, fps);
    }
    if (p->nextToken() != 6) {
        p->parseError(6);
    }
}
#else
INCLUDE_ASM("src/seg3/tu_10FA40", func_801479E4);
#endif

void func_80147C64(s32 heap) {
    D_80148360 = heap;
}

// Advances the playing tracks by `dt`.
void Unk_8012D0D0::func_80147C70(s32 dt) {
    u32 i;

    for (i = 0; i < trackCount; i++) {
        Unk_80148174* t = (Unk_80148174*)(i * sizeof(Unk_80148174) + (u32)tracks);
        if (t->flags & 2) {
            t->func_80147EE0(dt, keys, keyCount);
        }
    }
}

void Unk_8012D0D0::vfunc3() {
    if (keys != NULL) {
        delete[] keys;
        keys = NULL;
    }
    if (tracks != NULL) {
        delete[] tracks;
        tracks = NULL;
    }
    keyCount = 0;
    trackCount = 0;
}

#ifdef NON_MATCHING
// differs: matches; needs its atlas name (_._12Unk_8012D0D0)
Unk_8012D0D0::~Unk_8012D0D0() {
    vfunc3();
}
#else
INCLUDE_RODATA("src/seg3/tu_10FA40", D_8012D0D0);
__asm__(".globl _vt.12Unk_8012D0D0\n.set _vt.12Unk_8012D0D0, D_8012D0D0\n");
INCLUDE_ASM("src/seg3/tu_10FA40", func_80147D50);
#endif

Unk_8012D0D0::Unk_8012D0D0() {
    keys = NULL;
    keyCount = 0;
    tracks = NULL;
    trackCount = 0;
}

#ifndef NON_MATCHING
INCLUDE_ASM("src/seg3/tu_10FA40", func_80147DC4);
#endif

u32 Unk_8012D0D0::func_80147DE0() {
    return keyCount;
}

Unk_801216E4* Unk_8012D0D0::func_80147DEC() {
    return keys;
}

Unk_80148174* Unk_8012D0D0::func_80147DF8(u32 i) {
    return &tracks[i];
}

u32 Unk_8012D0D0::func_80147E10() {
    return trackCount;
}

s32 Unk_8012D0D0::func_80147E1C() {
    return tracks != NULL;
}
