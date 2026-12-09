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
#include "src/main/boot.h"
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
#include "src/seg3/cinema_element.h"

INCLUDE_RODATA("src/main/game_context", D_800005C0);

INCLUDE_RODATA("src/main/game_context", D_800005CC);

void GameContext::mainLoop() {
    s32 size = (s32)(D_80129690 - D_800B1700);
    memset(D_800B1700, 0, size);
    osInvalDCache(D_800B1700, size);
    osInvalICache(D_800B1700, size);
    osPiStartDma(&this->unk30, 0, 0, (u32)seg2_ROM_START, D_800B1700, (s32)(seg3_ROM_START - seg2_ROM_START),
                 &this->unk14);
    osRecvMesg(&this->unk14, NULL, OS_MESG_BLOCK);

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
    while (this->unk54.unkB4 != 0) {
        Game_RunState(&this->unk54);
    }
    actor->destroy();
    Seg2_RunDestructors();
}

typedef void (*InitFunc)(void);

void Seg2_RunDestructors(void) {
    InitFunc* p = (InitFunc*)GameSession_RunFrameAddr;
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

void Seg2_RunConstructors(void) {
    InitFunc* p = (InitFunc*)D_800BD7D0;
    InitFunc* end = (InitFunc*)GameSession_RunFrameAddr;
    if (p < end) {
        do {
            if (*p != NULL) {
                (*p)();
            }
            p += 4;
        } while (p < end);
    }
}

void GameContext::shutdown() {
    if (this->unk4C != NULL) {
        this->unk4C->close();
        delete this->unk4C;
        this->unk4C = NULL;
    }
    this->unk48->closeDisplay();
}

void GameContext::startup() {
    this->unk48->openDisplay(this->unk4, this->unk8, this->unkC, this->unk50);
#if defined(VERSION_PAL)
    osViBlack(1);
#endif
    GolStream::setCurrentDir("GAMEDATA\\AUDIO");
    this->unk4C = new GameMusic();
    this->unk4C->sched = &this->unk48->unk70->scheduler;
    this->unk4C->open(0x14);
    GolStream::setCurrentDir("GAMEDATA");
}

void GameContext::run() {
    if (this->unk48->unk0 & 1) {
        this->startup();
        this->mainLoop();
        this->shutdown();
    }
}

void GameContext::destroyApp() {
    delete this->unk48;
    this->unk48 = NULL;
}

s32 GameContext::createApp(s32, u8**) {
    this->unk48 = new N64App();
    if (this->unk48->unk0 & 1) {
        this->destroyApp();
    }
    this->unk48->open(D_800005CC, gArchiveName);
    osCreateMesgQueue(&this->unk14, &this->unk2C, 1);
    return 1;
}

GameContext::~GameContext() {
    gGameContextPtr = NULL;
}

inline s32 GameContext::func_80008194() {
    return this->unk10;
}

inline GameContext* GameContext::instance() {
    return gGameContextPtr;
}

inline s32 GameContext::exists() {
    return gGameContextPtr != 0;
}

inline s32 GameContext::isAppOpen() {
    return this->unk48->unk0 & 1;
}

inline N64App* GameContext::getGameApp() {
    return this->unk48;
}

inline N64Platform* GameContext::getPlatform() {
    return this->unk48->unk6C;
}

inline s32 GameContext::getRenderDevice() {
    return this->unk48->unk78;
}

inline N64App* GameContext::getApp() {
    return this->unk48;
}

inline void GameContext::getControllerSystem() {
    this->unk48->getControllerSystem();
}

inline GameSubContext* GameContext::getSubContext() {
    return &this->unk54;
}

inline GameContext::GameContext() : unk4C(NULL) {
    gGameContextPtr = this;
    unk4 = gScreenWidth;
    unk8 = gScreenHeight;
    unkC = gScreenDepth;
    unk48 = 0;
    this->unk54.unkB0 = 1;
    unk50 = 0x58;
    this->unk54.unkB4 = 1;
    this->unk54.unkC8 = 1;
    this->unk54.unkCC = 0;
    this->unk54.unkD0 = 0;
    this->unk54.unkD4 = 1;
    unk10 = 1;
    this->unk54.unkB8 = 80.0f;
    this->unk54.unkBC = 4.0f;
    this->unk54.unkC0 = gCameraFar;
}
