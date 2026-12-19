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

// Built -O3 (Makefile O3_SRCS): the functions small enough to inline are deferred to the end of the
// TU and emitted in reverse order of definition, after gGameContext's static constructor and
// destructor. So their source order is the reverse of the ROM's.

GameContext gGameContext;

// The game's heaps, allocated from gHeapPool.
s32 gFrameBufferHeap;
s32 gDisplayListHeap;
s32 gFileHeap;
s32 gMusicHeap;
s32 gSongHeap;
s32 gSoundBankHeap;
s32 gGameHeap;
s32 gSurfaceHeap;

// The message of a fatal error or a failed assertion.
static char sErrorText[0x100];

// Divides gHeapPool into the game's heaps and gives each subsystem its heap. The game heap gets
// what the fixed sizes leave.
void Game_InitHeaps(void) {
    s32 size;
    s32 total;

    total = size = ((gScreenWidth * gScreenHeight * gScreenDepth) >> 2) + 0x100;
    gFrameBufferHeap = gHeapPool.alloc(size, 6);

    size = 0x3C800;
    total += size;
    gDisplayListHeap = gHeapPool.alloc(size, 6);

    size = 0x28000;
    total += size;
    gFileHeap = gHeapPool.alloc(size, 4);

    size = 0x38000;
    total += size;
    gMusicHeap = gHeapPool.alloc(size, 6);

    size = 0x8800;
    total += size;
    gSongHeap = gHeapPool.alloc(size, 3);

    size = 0x1C000;
    total += size;
    gSoundBankHeap = gHeapPool.alloc(size, 3);

    s32 surfaceSize = ((gScreenWidth * gScreenHeight << 4) >> 3) + 0x100;
    total += surfaceSize;
    gGameHeap = gHeapPool.alloc((gHeapSize - total) - 0x80, 3);
    gSurfaceHeap = gHeapPool.alloc(surfaceSize, 6);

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

s32 Game_Main(s32 argc, u8** argv) {
    Game_InitHeaps();
    if (gGameContext.createApp(argc, argv) != 0) {
        gGameContext.run();
        gGameContext.destroyApp();
    }
    return 0;
}

void __assert(const char* msg, const char* file, s32 line, const char* prettyMsg) {
    const char* p = prettyMsg;
    if (p == NULL) {
        p = "<NO PRETTYMSG>";
    }
    sprintf(sErrorText, "%s,\nfile %s, line %d, (%s)", msg, file, line, p);
    __asm__("break 1, 7");
    while (1) {
    }
}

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
        p = "<NO PRETTYMSG>";
    }
    sprintf(sErrorText, "%s,\nfile %s, line %d, (%s)", msg, file, line, p);
    __asm__("break 1, 7");
    while (1) {
    }
}
