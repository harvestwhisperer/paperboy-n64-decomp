#include "common.h"
#include "src/main/tu_109C0.h"

void func_8000FDC0(void) {
    s32 i = 0;
    s32 len;
    u8* tok;

    D_800865B0 = 0;
    if (D_800864B0[0] == 0) {
        return;
    }
    for (; D_800865B0 < 0x20; i += len + 1) {
        len = 0;
        while (D_800864B0[i + len] && D_800864B0[i + len] != ' ') {
            len++;
        }
        D_800865C0[D_800865B0] = tok = &D_800864B0[i];
        if (D_800864B0[i + len] == 0) {
            D_800865B0++;
            return;
        }
        tok[len] = 0;
        D_800865B0++;
    }
}

void __pure_virtual(void) {
}

void func_8000FE84(void) {
    osUnmapTLBAll();
    osInitialize();
    D_800864B0[0] = 0;
    osCreateThread(&D_80086640, 1, func_8000FEEC, 0, &D_800867F0[0x2000], 10);
    osStartThread(&D_80086640);
}

INCLUDE_ASM("src/main/tu_109C0", func_8000FEEC);

void func_80010000(void) {
    InitFunc* p = D_80005F90;
    InitFunc* end = addr_80005FD0;

    for (; p < end; p += 4) {
        if (*p != NULL) {
            (*p)();
        }
    }
}

void func_8001005C(void) {
    InitFunc* p = D_80005F40;
    InitFunc* end = D_80005F90;

    for (; p < end; p += 4) {
        if (*p != NULL) {
            (*p)();
        }
    }
}
