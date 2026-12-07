#include "common.h"
#include "types/unk_8012C898.h"
#include "types/unk_80142D84.h"
#include "types/gol_file_parser.h"
#include "types/gol_camera_base.h"
#include "types/unk_80001820.h"
#include "src/main/tu_8260.h"

// Reads the event: `0x29 name { 0x2A camera 0x2B start 0x2C duration 0x2D animation }`.
void Unk_8012C898::func_8013FEE0(Unk_80142D84* set, GolFileParser* p) {
    u32 duration = 0;
    u32 token;

    this->set = set;
    p->expectToken(0x29);
    p->nextToken();
    strncpy(name, (char*)p->stringValue, 8);
    p->expectToken(5);
    while ((token = p->nextToken()) != 6) {
        switch (token) {
            case 0x2A:
                p->nextToken();
                strncpy(cameraName, (char*)p->stringValue, 8);
                break;
            case 0x2B:
                start = p->readInt();
                break;
            case 0x2C:
                duration = p->readInt();
                break;
            case 0x2D:
                anim = p->readInt();
                break;
        }
    }
    end = start + duration;
}

void Unk_8012C898::vfunc2(s32) {
    camera->func_80014BF0();
}

void Unk_8012C898::vfunc6(Unk_80142D84_Movie* movie, Unk_8013F998* listener) {
    if (camera != NULL) {
        movie->func_8014198C(camera);
        Unk_8012C960::vfunc6(movie, listener);
        if (listener != NULL) {
            listener->vfunc4(movie, this, this);
        }
    }
}

void Unk_8012C898::vfunc5(Unk_80142D84_Movie* movie, Unk_8013F998* listener) {
    char msg[0x40];

    if (set != NULL) {
        if (camera == NULL) {
            if ((camera = set->func_80142AB4(cameraName)) == NULL) {
                strncpy(msg, cameraName, 8);
                msg[8] = '\0';
                strcat(msg, ": Unable to find named camera");
                __assert("", 0, 0, 0);
            }
        }
        movie->func_80141A18(camera);
        if (anim >= 0 && camera->sceneTarget != NULL) {
            ((Unk_80001820*)camera->sceneTarget)->func_8001FEB8(anim);
        }
        Unk_8012C960::vfunc5(movie, listener);
        if (listener != NULL) {
            listener->vfunc3(movie, this, this);
        }
    }
}

#ifndef NON_MATCHING
__asm__(".pushsection .rodata\n    .align 3\n.popsection\n");
INCLUDE_RODATA("src/seg3/tu_108210", D_8012C898);
__asm__(".globl _vt.12Unk_8012C898\n.set _vt.12Unk_8012C898, D_8012C898\n");
#endif

Unk_8012C898::Unk_8012C898() {
    camera = NULL;
    cameraName[0] = '\0';
    set = NULL;
    anim = -1;
}

GolCameraBase* Unk_8012C898::func_80140224() {
    return camera;
}

#ifdef NON_MATCHING
// differs: the ROM's is the implicit destructor (no vptr store); needs its atlas name (_._12Unk_8012C898)
Unk_8012C898::~Unk_8012C898() {
}
#else
INCLUDE_ASM("src/seg3/tu_108210", func_80140230);
#endif
