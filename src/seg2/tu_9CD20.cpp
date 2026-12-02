#include "common.h"
#include "types/unk_800B56C8.h"
#include "types/unk_800B4B20.h"
#include "types/game.h"
#include "src/seg2/tu_98F50.h"
#include "src/seg2/tu_CA860.h"

s32 Unk_800B56C8::vfunc3() {
    while (queue.count != 0) {
        Unk_80004458_Entry* e = queue.func_80040E20();
        switch (func_800D483C(e)) {
            case -1:
                break;
            case 10:
                unk68->unk1B0 = 0.01f;
                break;
            case 12:
                unk68->unk1B0 = -0.01f;
                break;
            case 11:
            case 13:
                unk68->unk1B0 = 0.0f;
                break;
            case 14:
                unk68->unk1B8 = -0.01f;
                break;
            case 16:
                unk68->unk1B8 = 0.01f;
                break;
            case 15:
            case 17:
                unk68->unk1B8 = 0.0f;
                break;
            case 18:
                unk68->func_800D06C4();
                break;
            case 20:
                unk68->func_800D0698();
                break;
            case 22:
                unk68->vfunc63();
                break;
            case 23:
                unk68->vfunc64();
                break;
            case 24:
                unk68->vfunc65();
                break;
            case 25:
                unk68->vfunc66();
                break;
            case 26:
                unk68->vfunc67();
                break;
            case 27:
                unk68->vfunc68();
                break;
            case 28:
                unk68->vfunc69();
                break;
            case 29:
                unk68->vfunc70();
                break;
            case 30:
                unk68->vfunc71();
                break;
            case 31:
                unk68->vfunc72();
                break;
            case 32:
                unk68->vfunc73();
                break;
            case 33:
                unk68->vfunc74();
                break;
            case 34:
                unk68->vfunc75();
                break;
            case 35:
                unk68->vfunc76();
                break;
            case 36:
                unk68->vfunc77();
                break;
            case 37:
                unk68->vfunc78();
                break;
            case 38:
                D_8012765C->func_800D3638();
                break;
            case 40:
                D_80128FD8->vfunc37();
                break;
            case 2:
                queue.func_80040B70();
                return 2;
            case 0:
                queue.func_80040B70();
                return 0;
        }
    }
    return -1;
}

void Unk_800B56C8::vfunc4(s32 a) {
    unk68->vfunc61(a, unk54[0], unk54[1], 0);
}

void Unk_800B56C8::vfunc2() {
}

void Unk_800B56C8::vfunc5() {
}

void Unk_800B56C8::vfunc1() {
    s32 i;
    for (i = 0; i < 6; i++) {
        ((s32*)unk1C)[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        unk54[i] = 0;
    }
    vfunc2();
}

// The atlas's name for the vtable until it has the compiler's.
asm(".globl D_800B56C8\n.set D_800B56C8, _vt.12Unk_800B56C8\n");
