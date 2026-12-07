#include "common.h"
#include "types/unk_8012CB30.h"
#include "types/gol_file_parser.h"

#ifndef NON_MATCHING
INCLUDE_RODATA("src/seg3/tu_10B1B0", D_8012CB30);
__asm__(".globl _vt.12Unk_8012CB30\n.set _vt.12Unk_8012CB30, D_8012CB30\n");
#endif
// The base destructor keeps its placeholder name (tu_108960).
__asm__(".set _._12Unk_8012C960, func_80140750\n");

// Reads the event: `0x37 name { 0x2B start 0x2C duration 0x33 x y z 0x34 ax ay az bx by bz }`.
void Unk_8012CB30::func_80142E80(GolFileParser* p) {
    u32 duration;
    u32 token;

    p->expectToken(0x37);
    duration = 0;
    p->nextToken();
    strncpy(name, (char*)p->stringValue, 8);
    p->expectToken(5);
    while ((token = p->nextToken()) != 6) {
        switch (token) {
            case 0x2B:
                start = p->readInt();
                break;
            case 0x2C:
                duration = p->readInt();
                break;
            case 0x33:
                pos.x = p->readFloat();
                pos.y = p->readFloat();
                pos.z = p->readFloat();
                break;
            case 0x34:
                vecA.x = p->readFloat();
                vecA.y = p->readFloat();
                vecA.z = p->readFloat();
                vecB.x = p->readFloat();
                vecB.y = p->readFloat();
                vecB.z = p->readFloat();
                break;
        }
    }
    end = start + duration;
}

void Unk_8012CB30::vfunc6(Unk_80142D84_Movie* movie, Unk_8013F998* listener) {
    Unk_8012C960::vfunc6(movie, listener);
    if (listener != NULL) {
        listener->vfunc8(movie, this, this);
    }
}

void Unk_8012CB30::vfunc5(Unk_80142D84_Movie* movie, Unk_8013F998* listener) {
    Unk_8012C960::vfunc5(movie, listener);
    if (listener != NULL) {
        listener->vfunc7(movie, this, this);
    }
}

void Unk_8012CB30::func_801430B4() {
    pos.x = 0;
    pos.y = 0;
    pos.z = 0;
    vecA.y = 0;
    vecA.z = 0;
    vecB.x = 0;
    vecB.y = 0;
    vecA.x = 1.0f;
    vecB.z = 1.0f;
}

void Unk_8012CB30::func_801430E4() {
    pos.x = 0;
    pos.y = 0;
    pos.z = 0;
    vecA.y = 0;
    vecA.z = 0;
    vecB.x = 0;
    vecB.y = 0;
    vecA.x = 1.0f;
    vecB.z = 1.0f;
}

#ifdef NON_MATCHING
// differs: matches; needs its atlas name (_._12Unk_8012CB30)
Unk_8012CB30::~Unk_8012CB30() {
    func_801430B4();
}
#else
INCLUDE_ASM("src/seg3/tu_10B1B0", func_80143114);
#endif

Unk_8012CB30::Unk_8012CB30() {
    func_801430E4();
}

void Unk_8012CB30::func_80143198(Vec3f* a, Vec3f* b) {
    *a = vecA;
    *b = vecB;
}

void Unk_8012CB30::func_801431D0(Vec3f* out) {
    *out = pos;
}
