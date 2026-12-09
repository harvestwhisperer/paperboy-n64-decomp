#include "common.h"
#include "types/game.h"
#include "types/gol_stream.h"
#include "types/heap.h"
#include "types/n64_z_buffer.h"
#include "types/n64_display_list.h"
#include "src/main/game_main.h"
#include "src/main/boot.h"
#include "src/main/n64_frame_buffer.h"
#include "src/main/n64_render_context.h"
#include "src/main/mus_audio_driver.h"
#include "src/main/mus_music_bank.h"
#include "src/main/mus_song.h"
#include "src/main/gol_file_source.h"
#include "src/main/heap_pool_global.h"
#include "src/main/game_context.h"

INCLUDE_RODATA("src/main/game_main", D_800004A0);

INCLUDE_RODATA("src/main/game_main", D_800004B0);

#ifdef NON_MATCHING
void Game_InitHeaps(void) {  // differs: unverified draft (paperboy-n64)
    s32 total_size = ((gScreenWidth * gScreenHeight * gScreenDepth) >> 2) + 0x100;
    gFrameBufferHeap = gHeapPool.alloc(total_size, 6);

    total_size += 0x3C800;
    gDisplayListHeap = gHeapPool.alloc(0x3C800, 6);

    total_size += 0x28000;
    gFileHeap = gHeapPool.alloc(0x28000, 4);

    total_size += 0x38000;
    gMusicHeap = gHeapPool.alloc(0x38000, 6);

    total_size += 0x8800;
    gSongHeap = gHeapPool.alloc(0x8800, 3);

    total_size += 0x1C000;
    gSoundBankHeap = gHeapPool.alloc(0x1C000, 3);

    s32 temp_s0 = ((gScreenWidth * gScreenHeight << 4) >> 3) + 0x100;
    total_size += temp_s0;

    gGameHeap = gHeapPool.alloc((gHeapSize - total_size) - 0x80, 3);
    gSurfaceHeap = gHeapPool.alloc(temp_s0, 6);

    N64FrameBuffer_SetHeapId(gFrameBufferHeap);
    N64DisplayList::setHeapId(gDisplayListHeap);
    N64RenderContext_SetHeapId(gDisplayListHeap);
    GolStream::setSectorSize(gFileHeap);
    GolDirEntry_SetHeapId(gFileHeap);
    MusAudioDriver_SetHeapId(gMusicHeap);
    N64ZBuffer::setHeapId(gSurfaceHeap);
    MusMusicBank_SetHeapId(gSongHeap);
    MusSong_SetHeapId(gSongHeap);
    Heap_PushId(gGameHeap);
}
#else
INCLUDE_ASM("src/main/game_main", Game_InitHeaps);
#endif

#ifdef NON_MATCHING
// The game context; the compiler writes its static constructor and destructor.
// differs: -O2 emits _GLOBAL_.D before _GLOBAL_.I (after Game_Main); under -O3, with Game_Main,
// __assert and Error_Halt defined in that order after this, the TU comes out as the ROM has it
// (docs/compiler.md, research/decomp/main_game_main.md)
GameContext gGameContext;
#else
INCLUDE_ASM("src/main/game_main", _GLOBAL_.I.gGameContext);

INCLUDE_ASM("src/main/game_main", _GLOBAL_.D.gGameContext);
#endif

void Error_Halt(s32 errCode, const char* file, s32 line, const char* prettyMsg) {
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
    sprintf(gErrorText, D_800004B0, msg, file, line, p);
    __asm__("break 1, 7");
    while (1) {
    }
}

void __assert(const char* msg, const char* file, s32 line, const char* prettyMsg) {
    const char* p = prettyMsg;
    if (p == NULL) {
        p = D_800004A0;
    }
    sprintf(gErrorText, D_800004B0, msg, file, line, p);
    __asm__("break 1, 7");
    while (1) {
    }
}

s32 Game_Main(s32 argc, u8** argv) {
    Game_InitHeaps();
    if (gGameContext.createApp(argc, argv) != 0) {
        gGameContext.run();
        gGameContext.destroyApp();
    }
    return 0;
}
