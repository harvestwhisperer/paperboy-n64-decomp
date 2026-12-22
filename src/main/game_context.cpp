#include "common.h"
#include "PR/os.h"
#include "segment_symbols.h"
#include "types/app.h"
#include "types/audio.h"
#include "types/game.h"
#include "types/gol_stream.h"
#include "types/gol_name_table.h"
#include "types/cmb_model_part_track_data.h"
#include "types/gol_model_material_table.h"
#include "types/gol_texture_palette.h"
#include "types/gol_paletted_texture.h"
#include "types/gdb_vertex_array.h"
#include "types/n64_vertex_array.h"
#include "types/n64_palette.h"
#include "types/n64_texture.h"
#include "types/n64_z_buffer.h"
#include "types/n64_display_list.h"
#include "types/heap.h"
#include "src/main/game_main.h"
#include "src/main/game_context.h"
#include "src/main/boot_ctors.h"
#include "src/main/gol_animation_table.h"
#include "src/main/gol_font_base.h"
#include "src/main/gol_model_base.h"
#include "src/main/gdb_model_index_array.h"
#include "src/main/n64_frame_buffer.h"
#include "src/main/n64_font_set.h"
#include "src/main/n64_tiled_surface.h"
#include "src/main/n64_tiled_surface_set.h"
#include "src/main/n64_material_set.h"
#include "src/main/n64_render_context.h"
#include "src/main/n64_skeleton.h"
#include "src/main/n64_platform.h"
#include "src/main/n64_texture_set.h"
#include "src/main/mus_audio_driver.h"
#include "src/main/mus_music_bank.h"
#include "src/main/mus_song.h"
#include "src/main/mus_sound_bank.h"
#include "src/main/input_event_queue.h"
#include "src/main/gol_stream.h"
#include "src/main/gol_file_source.h"
#include "src/main/gol_string_table.h"
#include "src/seg2/game_session_frame.h"
#include "src/seg2/game_state_machine.h"
#include "src/seg2/object_record_list.h"
#include "src/seg2/bsp_tree.h"
#include "src/seg2/gol_bounding_volume.h"
#include "src/seg2/particle_system.h"

u32 gScreenWidth = 320;
u32 gScreenHeight = 240;
u32 gScreenDepth = 16;
const char* gArchiveName = "game.jam";
f32 gCameraFar = 127.0f;
GameContext* gGameContextPtr = NULL;

void GameContext::mainLoop() {
    s32 size = (s32)(seg3_VRAM - seg2_VRAM);
    memset(seg2_VRAM, 0, size);
    osInvalDCache(seg2_VRAM, size);
    osInvalICache(seg2_VRAM, size);
    osPiStartDma(&this->dmaIoMesg, 0, 0, (u32)seg2_ROM_START, seg2_VRAM, (s32)(seg3_ROM_START - seg2_ROM_START),
                 &this->dmaQueue);
    osRecvMesg(&this->dmaQueue, NULL, OS_MESG_BLOCK);

    N64Texture::setHeapId(gGameHeap);
    N64Palette::setHeapId(gGameHeap);
    N64Texture::setHeapId(gGameHeap);
    N64Palette::setHeapId(gGameHeap);
    N64Platform_SetHeapId(gGameHeap);
    GolNameTable::setHeapId(gGameHeap);
    N64VertexArray::setVertexHeapId(gGameHeap);
    N64Skeleton_SetHeapId(gGameHeap);
    CmbModelPartTrackData::setHeap(gGameHeap);
    AnimationTable_SetHeap(gGameHeap);
    GdbModelIndexArray_SetHeapId(gGameHeap);
    N64VertexArray::setVertexHeapId(gGameHeap);
    BspTree_SetHeapId(gGameHeap);
    BoundingVolume_SetHeapId(gGameHeap);
    N64TextureSet_SetHeapId(gGameHeap);
    N64MaterialSet_SetHeapId(gGameHeap);
    GolModelMaterialTable::setHeap(gGameHeap);
    ParticleSystem_SetHeapId(gGameHeap);
    N64TiledSurfaceSet_SetHeapId(gGameHeap);
    N64FontSet_SetHeapId(gGameHeap);
    N64TiledSurface_SetHeapId(gGameHeap);
    Font_SetHeap(gGameHeap);
    GolModelBase_SetHeap(gGameHeap);
    GdbVertexArray::setHeapId(gGameHeap);
    MusSoundBank_SetHeapId(gSoundBankHeap);
    gInputEventQueueHeapId = gGameHeap;
    gGolStringTableHeapId = gGameHeap;
    GolTexturePalette::setHeapId(gGameHeap);
    GolPalettedTexture::setHeapId(gGameHeap);
    gObjectRecordHeap = gGameHeap;
    Seg2_RunConstructors();

    GameSubContext* actor = gGameSubContext;
    actor->init();
    while (this->subContext.running != 0) {
        Game_RunState(&this->subContext);
    }
    actor->destroy();
    Seg2_RunDestructors();
}

s32 GameContext::usesBinaryFiles() {
    return this->binaryFiles;
}

GameContext* GameContext::instance() {
    return gGameContextPtr;
}

s32 GameContext::exists() {
    return gGameContextPtr != 0;
}

s32 GameContext::isAppOpen() {
    return this->app->flags & APP_OPEN;
}

N64App* GameContext::getGameApp() {
    return this->app;
}

N64Platform* GameContext::getPlatform() {
    return this->app->platform;
}

GolRenderDevice* GameContext::getRenderDevice() {
    return this->app->renderDevice;
}

N64App* GameContext::getApp() {
    return this->app;
}

void GameContext::getControllerSystem() {
    this->app->getControllerSystem();
}

GameSubContext* GameContext::getSubContext() {
    return &this->subContext;
}

GameContext::GameContext() : music(NULL) {
    gGameContextPtr = this;
    screenWidth = gScreenWidth;
    screenHeight = gScreenHeight;
    screenDepth = gScreenDepth;
    app = 0;
    this->subContext.unkB0 = 1;
    displayFlags = APP_8 | APP_ZBUFFER | APP_ANTI_ALIAS;
    this->subContext.running = 1;
    this->subContext.timed = 1;
    this->subContext.unkCC = 0;
    this->subContext.unkD0 = 0;
    this->subContext.allowClockStop = 1;
    binaryFiles = 1;
    this->subContext.fov = 80.0f;
    this->subContext.nearClip = 4.0f;
    this->subContext.farClip = gCameraFar;
}

GameContext::~GameContext() {
    gGameContextPtr = NULL;
}

s32 GameContext::createApp(s32, u8**) {
    this->app = new N64App();
    if (this->app->flags & APP_OPEN) {
        this->destroyApp();
    }
    this->app->open("Paperboy", (s32)gArchiveName);
    osCreateMesgQueue(&this->dmaQueue, &this->dmaMesg, 1);
    return 1;
}

void GameContext::destroyApp() {
    delete this->app;
    this->app = NULL;
}

void GameContext::run() {
    if (this->app->flags & APP_OPEN) {
        this->startup();
        this->mainLoop();
        this->shutdown();
    }
}

void GameContext::startup() {
    this->app->openDisplay(this->screenWidth, this->screenHeight, this->screenDepth, this->displayFlags);
#if defined(VERSION_PAL)
    osViBlack(1);
#endif
    GolStream::setCurrentDir("GAMEDATA\\AUDIO");
    this->music = new GameMusic();
    this->music->sched = &this->app->drawState->scheduler;
    this->music->open(20);
    GolStream::setCurrentDir("GAMEDATA");
}

void GameContext::shutdown() {
    if (this->music != NULL) {
        this->music->close();
        delete this->music;
        this->music = NULL;
    }
    this->app->closeDisplay();
}

void Seg2_RunConstructors(void) {
    InitFunc* p = (InitFunc*)D_800BD7D0;
    InitFunc* end = (InitFunc*)seg2_DTORS_START;
    if (p < end) {
        do {
            if (*p != NULL) {
                (*p)();
            }
            p += 4;
        } while (p < end);
    }
}

void Seg2_RunDestructors(void) {
    InitFunc* p = (InitFunc*)seg2_DTORS_START;
    InitFunc* end = (InitFunc*)addr_800BD7E0;
    if (p < end) {
        do {
            if (*p != NULL) {
                (*p)();
            }
            p += 4;
        } while (p < end);
    }
}
