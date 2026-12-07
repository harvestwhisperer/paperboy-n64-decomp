#include "common.h"
#include "segment_symbols.h"
#include "types/heap.h"
#include "src/main/boot.h"
#include "src/main/rom_file.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

// The heap's size, set by the main thread.
s32 gHeapSize = 0;
// The boot stack: entrypoint starts with $sp at its end (D_8006F5F8, the padding after it).
u64 gBootStack[0x2000 / sizeof(u64)] = { 0 };

static u8 sArgBuffer[0x100];
static s32 sArgc;
static u8* sArgv[32];
static OSThread sIdleThread;
static u8 sIdleStack[0x2000];
static OSThread sMainThread;
static u8 sMainStack[0x4000];
static OSMesg sPiMesgBuf[32];
static OSMesgQueue sPiMesgQueue;

void Boot_ParseArgs(void) {
    s32 i = 0;
    s32 len;
    u8* tok;

    sArgc = 0;
    if (sArgBuffer[0] == 0) {
        return;
    }
    for (; sArgc < 0x20; i += len + 1) {
        len = 0;
        while (sArgBuffer[i + len] && sArgBuffer[i + len] != ' ') {
            len++;
        }
        sArgv[sArgc] = tok = &sArgBuffer[i];
        if (sArgBuffer[i + len] == 0) {
            sArgc++;
            return;
        }
        tok[len] = 0;
        sArgc++;
    }
}

void __pure_virtual(void) {
}

void boot(void) {
    osUnmapTLBAll();
    osInitialize();
    sArgBuffer[0] = 0;
    osCreateThread(&sIdleThread, 1, idle, 0, &sIdleStack[0x2000], 10);
    osStartThread(&sIdleThread);
}

// Idle thread: starts the VI and PI managers and the main thread, then idles.
void idle(void*) {
    osCreateViManager(OS_PRIORITY_VIMGR);
    osViSetMode(&osViModeTable[OS_VI_NTSC_LAN1]);
    osViBlack(TRUE);
    osViSetSpecialFeatures(OS_VI_GAMMA_ON | OS_VI_GAMMA_DITHER_ON | OS_VI_DIVOT_ON | OS_VI_DITHER_FILTER_ON);
    osCreatePiManager(OS_PRIORITY_PIMGR, &sPiMesgQueue, sPiMesgBuf, 32);
    osCreateThread(&sMainThread, 3, mainproc, NULL, &sMainStack[0x4000], 10);
    osStartThread(&sMainThread);
    osSetThreadPri(NULL, OS_PRIORITY_IDLE);
    while (1) {
    }
}

// Main thread: static constructors, the heap over the rest of RAM, argv, main, static destructors.
void mainproc(void*) {
    Boot_RunConstructors();
    gHeapSize = 0x400000 - ((u32)seg3_VRAM_END - 0x80000000);
    gHeapPool.init((u8*)seg3_VRAM_END, gHeapSize, 0x40);
    RomFile_InitDma();
    Boot_ParseArgs();
    Game_Main(sArgc, sArgv);
    Boot_RunDestructors();
}

void Boot_RunDestructors(void) {
    InitFunc* p = D_80005F90;
    InitFunc* end = addr_80005FD0;

    for (; p < end; p += 4) {
        if (*p != NULL) {
            (*p)();
        }
    }
}

void Boot_RunConstructors(void) {
    InitFunc* p = D_80005F40;
    InitFunc* end = D_80005F90;

    for (; p < end; p += 4) {
        if (*p != NULL) {
            (*p)();
        }
    }
}
