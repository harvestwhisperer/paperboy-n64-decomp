#include "common.h"
#include "PR/os.h"
#include "segment_symbols.h"
#include "types/app.h"
#include "types/game.h"
#include "types/heap.h"
#include "types/game_state.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"
#include "src/seg2/game_state.h"
#include "src/seg3/cinema_scene.h"
#include "src/seg3/screen_fade_pool.h"
#include "src/seg3/movie.h"
#include "src/seg3/movie_set.h"
#include "src/seg3/world.h"
#include "src/seg3/material_anim.h"
#include "types/input/input_device.h"

// The one GameState, whether seg3 is loaded, whether its memory is bound as a heap, and that heap.
GameState* gGameState = NULL;
s32 gSeg3Loaded = 0;
s32 gSeg3HeapBound = 0;
s32 gSeg3HeapId = 0;

// Loads seg3 (cleared, then read from the ROM) and starts its subsystems.
void GameState::loadSeg3() {
    u32 size = seg3_VRAM_END - seg3_VRAM;
    memset(seg3_VRAM, 0, size);
    osInvalDCache(seg3_VRAM, size);
    osInvalICache(seg3_VRAM, size);
    OSMesgQueue* mq = &gGameContextPtr->dmaQueue;
    osPiStartDma(&gGameContextPtr->dmaIoMesg, OS_MESG_PRI_NORMAL, OS_READ, (u32)seg3_ROM_START, seg3_VRAM,
                 jam_ROM_START - seg3_ROM_START, mq);
    osRecvMesg(mq, NULL, OS_MESG_BLOCK);
    World_SetHeapId(gGameHeap);
    MaterialAnim_SetHeapId(gGameHeap);
    MovieSet_SetHeapId(gGameHeap);
    Movie_SetHeapId(gGameHeap);
    CinemaScene_SetHeapId(gGameHeap);
    ScreenFadePool_SetHeapId(gGameHeap);
    gSeg3Loaded = 1;
}

// Polls the controllers three times, 0.1 s apart; then whether controller 0 holds button
// INPUT_PAD_START.
s32 GameState_IsStartHeldAtBoot(void) {
    s32 i = 0;
    N64ControllerSystem* controllers = gGameContextPtr->app->getControllerSystem();
    while (i < 3) {
        u32 start = OS_CYCLES_TO_USEC(osGetTime());
        while ((u32)OS_CYCLES_TO_USEC(osGetTime()) - start <= 99999) {
        }
        controllers->poll(100000);
        i++;
    }
    ControllerDevice* pad = controllers->entries[0];
    s32 held;
    if (pad != NULL) {
        controllers->poll(0);
        held = pad->getButtonState(INPUT_PAD_START) != 0;
    } else {
        held = 0;
    }
    return held;
}

s32 GameState::usesSeg3() {
    return 1;
}

s32 GameState_IsSeg3LoadedCopy(void) {
    return gSeg3Loaded;
}

s32 GameState_IsSeg3Loaded(void) {
    return gSeg3Loaded;
}

GameState* GameState_Get(void) {
    return gGameState;
}

s32 GameState::loadsLevelData() {
    return 0;
}

s32 GameState::isInGame() {
    return 0;
}

GameState::GameState() {
    entered = 0;
    exited = 0;
    gGameState = this;
}

GameState::~GameState() {
    gGameState = NULL;
}

void GameState::enter() {
    entered = 1;
}

void GameState::exit() {
    exited = 1;
}

// Gives seg3's memory to the overlay or to the heap, as the state needs.
void GameState::prepareSeg3() {
    if (gSeg3HeapBound != 0 && usesSeg3()) {
        freeSeg3Heap();
    }
    if (gSeg3Loaded != 0 && !usesSeg3()) {
        unloadSeg3();
    }
    if (gSeg3Loaded == 0 && usesSeg3()) {
        loadSeg3();
    }
    if (gSeg3HeapBound == 0 && !usesSeg3()) {
        bindSeg3Heap();
    }
}

void GameState::unloadSeg3() {
    gSeg3Loaded = 0;
}

void GameState::freeSeg3Heap() {
    gHeapPool.free(gSeg3HeapId);
    gSeg3HeapId = 0;
    gSeg3HeapBound = 0;
}

// Makes seg3's memory a heap (gSeg3HeapId) while seg3 is not loaded.
void GameState::bindSeg3Heap() {
    gSeg3HeapId = gHeapPool.bind((jam_ROM_START - seg3_ROM_START) & ~3, (u8*)seg3_VRAM, 3);
    gSeg3HeapBound = 1;
}

void GameState::draw() {
}

void GameState::update(s32 dt) {
}
