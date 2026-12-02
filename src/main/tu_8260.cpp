#include "common.h"
#include "types/game.h"
#include "types/gol_stream.h"
#include "types/heap.h"
#include "types/unk_80003A08.h"
#include "types/unk_8002BD80.h"
#include "src/main/tu_8260.h"
#include "src/main/tu_109C0.h"
#include "src/main/tu_2C9A0.h"
#include "src/main/tu_318E0.h"
#include "src/main/tu_3DE40.h"
#include "src/main/tu_3E8E0.h"
#include "src/main/tu_3EE50.h"
#include "src/main/tu_455F0.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_8660.h"

INCLUDE_RODATA("src/main/tu_8260", D_800004A0);

INCLUDE_RODATA("src/main/tu_8260", D_800004B0);

#ifdef NON_MATCHING
void func_80007660(void) {  // differs: unverified draft (paperboy-n64)
    s32 total_size = ((D_8006AAF0 * D_8006AAF4 * D_8006AAF8) >> 2) + 0x100;
    D_8006AAD0 = D_800768F0.alloc(total_size, 6);

    total_size += 0x3C800;
    D_8006AAD4 = D_800768F0.alloc(0x3C800, 6);

    total_size += 0x28000;
    D_8006AAD8 = D_800768F0.alloc(0x28000, 4);

    total_size += 0x38000;
    D_8006AADC = D_800768F0.alloc(0x38000, 6);

    total_size += 0x8800;
    D_8006AAE0 = D_800768F0.alloc(0x8800, 3);

    total_size += 0x1C000;
    D_8006AAE4 = D_800768F0.alloc(0x1C000, 3);

    s32 temp_s0 = ((D_8006AAF0 * D_8006AAF4 << 4) >> 3) + 0x100;
    total_size += temp_s0;

    D_8006AAE8 = D_800768F0.alloc((D_8006D5F0 - total_size) - 0x80, 3);
    D_8006AAEC = D_800768F0.alloc(temp_s0, 6);

    func_8002BECC(D_8006AAD0);
    Unk_8002BD80::func_8002BD30(D_8006AAD4);
    func_80036BF4(D_8006AAD4);
    GolStream::setSectorSize(D_8006AAD8);
    func_8004527C(D_8006AAD8);
    func_8003D76C(D_8006AADC);
    Unk_80003A08::func_8003B3A0(D_8006AAEC);
    func_8003DE3C(D_8006AAE0);
    func_8003E42C(D_8006AAE0);
    func_8004B3BC(D_8006AAE8);
}
#else
INCLUDE_ASM("src/main/tu_8260", func_80007660);
#endif

// The static constructor and destructor of D_8006A480 (GameContext). Defined in C, the global
// gets them in the other order (research/decomp/main_tu_8260.md).
INCLUDE_ASM("src/main/tu_8260", func_80007898);

INCLUDE_ASM("src/main/tu_8260", func_800078B8);

void func_800078DC(s32 errCode, const char* file, s32 line, const char* prettyMsg) {
    const char* msg;
    const char* p = prettyMsg;

    switch (errCode) {
        case 0:
            msg = "Invalid error condition";
            break;
        case -1:
            msg = "General error occurred";
            break;
        case -2:
            msg = "Invalid parameter detected";
            break;
        case -3:
            msg = "Invalid value detected";
            break;
        case -4:
            msg = "Out of memory error occured";
            break;
        case -5:
            msg = "Critical resource busy";
            break;
        case -7:
            msg = "Assertion Failed";
            break;
        default:
            msg = "Unknown error condition occured";
            break;
    }
    if (p == NULL) {
        p = D_800004A0;
    }
    sprintf(D_80079360, D_800004B0, msg, file, line, p);
    __asm__("break 1, 7");
    while (1) {
    }
}

void __assert(const char* msg, const char* file, s32 line, const char* prettyMsg) {
    const char* p = prettyMsg;
    if (p == NULL) {
        p = D_800004A0;
    }
    sprintf(D_80079360, D_800004B0, msg, file, line, p);
    __asm__("break 1, 7");
    while (1) {
    }
}

s32 func_800079F4(s32 argc, u8** argv) {
    func_80007660();
    if (D_8006A480.func_80007F54(argc, argv) != 0) {
        D_8006A480.func_80007EC4();
        D_8006A480.func_80007F10();
    }
    return 0;
}
