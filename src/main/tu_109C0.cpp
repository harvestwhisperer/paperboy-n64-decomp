#include "common.h"
#include "segment_symbols.h"
#include "types/heap.h"
#include "src/main/tu_109C0.h"
#include "src/main/tu_49630.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_7FE0.h"

// The heap's size, set by the main thread.
s32 D_8006D5F0 = 0;
// The boot stack: entrypoint starts with $sp at its end (D_8006F5F8, the padding after it).
u64 D_8006D5F8[0x2000 / sizeof(u64)] = { 0 };

static u8 D_800864B0[0x100];
static s32 D_800865B0;
static u8* D_800865C0[32];
static OSThread D_80086640;
static u8 D_800867F0[0x2000];
static OSThread D_800887F0;
static u8 D_800889A0[0x4000];
static OSMesg D_8008C9A0[32];
static OSMesgQueue D_8008CA20;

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

void boot(void) {
    osUnmapTLBAll();
    osInitialize();
    D_800864B0[0] = 0;
    osCreateThread(&D_80086640, 1, func_8000FEEC, 0, &D_800867F0[0x2000], 10);
    osStartThread(&D_80086640);
}

// Idle thread: starts the VI and PI managers and the main thread, then idles.
void func_8000FEEC(void*) {
    osCreateViManager(OS_PRIORITY_VIMGR);
    osViSetMode(&osViModeTable[OS_VI_NTSC_LAN1]);
    osViBlack(TRUE);
    osViSetSpecialFeatures(OS_VI_GAMMA_ON | OS_VI_GAMMA_DITHER_ON | OS_VI_DIVOT_ON | OS_VI_DITHER_FILTER_ON);
    osCreatePiManager(OS_PRIORITY_PIMGR, &D_8008CA20, D_8008C9A0, 32);
    osCreateThread(&D_800887F0, 3, func_8000FF88, NULL, &D_800889A0[0x4000], 10);
    osStartThread(&D_800887F0);
    osSetThreadPri(NULL, OS_PRIORITY_IDLE);
    while (1) {
    }
}

// Main thread: static constructors, the heap over the rest of RAM, argv, main, static destructors.
void func_8000FF88(void*) {
    func_8001005C();
    D_8006D5F0 = 0x400000 - ((u32)seg3_VRAM_END - 0x80000000);
    D_800768F0.init((u8*)seg3_VRAM_END, D_8006D5F0, 0x40);
    func_80048DD4();
    func_8000FDC0();
    func_800079F4(D_800865B0, D_800865C0);
    func_80010000();
}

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
