#include "common.h"
#include "types/unk_8012C920.h"
#include "types/unk_80142D84.h"
#include "types/gol_file_parser.h"
#include "types/surface/color.h"

// Reads the event: `0x3A name { 0x2B start 0x2C duration 0x38 r g b 0x39 x y z 0x3C on off }`
// (the flicker times in frames of 1/30 s).
void Unk_8012C920::func_80140250(GolFileParser* p) {
    Vec3f dir;
    ColorRGBA c;
    u32 duration = 0;
    f32 frameMs;
    u32 token;

    movie = NULL;
    onTime = 0;
    offTime = 0;
    countdown = 0;
    flags = 0;
    p->expectToken(0x3A);
    frameMs = 33.333328f;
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
            case 0x38:
                c.r = p->readInt();
                c.g = p->readInt();
                c.b = p->readInt();
                c.a = 0xFF;
                light.color.func_801215B0(*(Unk_801215CC*)&c);
                break;
            case 0x39:
                dir.x = p->readFloat();
                dir.y = p->readFloat();
                dir.z = p->readFloat();
                light.func_801476B0(&dir);
                break;
            case 0x3C:
                onTime = (s32)(p->readInt() * frameMs);
                offTime = (s32)(p->readInt() * frameMs);
                flags |= 1;
                break;
        }
    }
    end = start + duration;
}

#ifndef NON_MATCHING
INCLUDE_RODATA("src/seg3/tu_108580", D_8012C920);
__asm__(".globl _vt.12Unk_8012C920\n.set _vt.12Unk_8012C920, D_8012C920\n");
#endif

void Unk_8012C920::vfunc2(s32 dt) {
    if (flags & 1) {
        if (countdown < (u32)dt) {
            if (flags & 2) {
                flags &= ~2;
                countdown = offTime;
                movie->func_80141860(&light);
            } else {
                flags |= 2;
                countdown = onTime;
                movie->func_801418EC(&light);
            }
        } else {
            countdown -= dt;
        }
    }
    Unk_8012C960::vfunc2(dt);
}

void Unk_8012C920::vfunc6(Unk_80142D84_Movie* movie, Unk_8013F998* listener) {
    movie->func_80141860(&light);
    Unk_8012C960::vfunc6(movie, listener);
    if (listener != NULL) {
        listener->vfunc12(movie, this, this);
    }
    this->movie = NULL;
}

void Unk_8012C920::vfunc5(Unk_80142D84_Movie* movie, Unk_8013F998* listener) {
    countdown = onTime;
    flags |= 2;
    movie->func_801418EC(&light);
    Unk_8012C960::vfunc5(movie, listener);
    if (listener != NULL) {
        listener->vfunc11(movie, this, this);
    }
    this->movie = movie;
}

#ifdef NON_MATCHING
// differs: the ROM's is the implicit destructor (no vptr store); needs its atlas name (_._12Unk_8012C920)
Unk_8012C920::~Unk_8012C920() {
}
#else
INCLUDE_ASM("src/seg3/tu_108580", func_8014060C);
#endif
