#include "common.h"
#include "types/game.h"
#include "types/unk_800B57B8.h"
#include "types/unk_800B6950.h"
#include "src/seg2/tu_A2C70.h"

INCLUDE_RODATA("src/seg2/tu_9E2B0", D_800B5730);

s32 Unk_800B57B8::vfunc3() {
    while (queue.count != 0) {
        unk68 = D_80128010;
        Unk_80004458_Entry* e = queue.func_80040E20();
        switch (func_800D483C(e)) {
            case -1:
                break;
            case 10:
                func_800DD8D8(unk68, 3);
                break;
            case 12:
                func_800DD8D8(unk68, 1);
                break;
            case 14:
                func_800DD8D8(unk68, 7);
                break;
            case 16:
                func_800DD8D8(unk68, 5);
                break;
            case 18:
                queue.func_80040B70();
                func_800DD8D8(unk68, 0);
                break;
            case 20:
                func_800DD8D8(unk68, 9);
                break;
            case 21:
                func_800DD8D8(unk68, 10);
                break;
            case 11:
                func_800DD8D8(unk68, 4);
                break;
            case 13:
                func_800DD8D8(unk68, 2);
                break;
            case 15:
                func_800DD8D8(unk68, 8);
                break;
            case 17:
                func_800DD8D8(unk68, 6);
                break;
            case 24:
                func_800DD8D8(unk68, 11);
                break;
            case 28:
                func_800DD8D8(unk68, 13);
                break;
            case 26:
                func_800DD8D8(unk68, 15);
                break;
            case 22:
                func_800DD8D8(unk68, 17);
                break;
            case 30:
                func_800DD8D8(unk68, 19);
                break;
            case 2:
                queue.func_80040B70();
                if (D_8006AB10->func_80008C74() == 5) {
                    return 2;
                }
                func_800DD8D8(unk68, 0);
                break;
            case 0:
                queue.func_80040B70();
                return 0;
        }
    }
    return -1;
}

void Unk_800B57B8::vfunc4(s32 a) {
}

void Unk_800B57B8::vfunc5() {
}

void Unk_800B57B8::vfunc2() {
}

void Unk_800B57B8::vfunc1() {
    s32 i;
    for (i = 0; i < 6; i++) {
        ((s32*)unk1C)[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        unk54[i] = 0;
    }
    unk68 = NULL;
    vfunc2();
}

void Unk_800B57B8::func_800D6148(s32 value) {
    unk6C = value;
}

// The atlas's name for the vtable until it has the compiler's.
asm(".globl D_800B57B8\n.set D_800B57B8, _vt.12Unk_800B57B8\n");
