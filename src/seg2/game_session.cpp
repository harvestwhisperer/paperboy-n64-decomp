#include "common.h"
#include "types/app.h"
#include "types/game.h"
#include "types/game_session.h"
#include "src/main/pak_note_name.h"
#include "src/seg2/game_session.h"
#include "types/game_state.h"
#include "types/sound_front_end.h"
#include "types/track_obj_manager.h"
#include "types/track_obj.h"
#include "types/debug_text.h"
#include "types/camera_rig.h"
#include "types/world_object_factory.h"
#include "types/motion_state_factory.h"
#include "types/effect_master.h"
#include "types/object_desc_db.h"
#include "types/object_record_list.h"
#include "types/game_object_manager.h"
#include "types/ground_table.h"
#include "types/collision_manager.h"
#include "types/script_cache.h"
#include "types/round_clock.h"
#include "types/level_table.h"
#include "types/demo_recording.h"
#include "types/free_camera.h"
#include "types/chase_camera.h"
#include "types/gol_camera_base.h"
#include "types/message_dispatcher.h"
#include "types/input_router.h"
#include "types/input_handler.h"
#include "types/player_input.h"
#include "types/camera_input.h"
#include "types/menu_input.h"
#include "types/headline_db.h"
#include "types/game_settings.h"
#include "types/cheat_codes.h"
#include "types/sfx.h"
#include "types/gol_stream.h"
#include "src/main/name_utils.h"
#include "src/main/sfx_player.h"
#include "src/main/gol_stream.h"
#include "src/seg2/game_settings.h"
#include "src/seg2/ui_commands.h"
#include "src/seg2/headline_db.h"
#include "src/seg2/player.h"
#include "src/seg2/player_input.h"
#include "src/seg2/input_router.h"
#include "src/seg2/camera_input.h"
#include "src/seg2/dmb_reader.h"
#include "src/seg2/game_state.h"

INCLUDE_RODATA("src/seg2/game_session", _vt.11GameSession);

INCLUDE_RODATA("src/seg2/game_session", D_800B19D8);

INCLUDE_RODATA("src/seg2/game_session", D_800B19E4);

// Whether controller 0 holds button 0x3000000F or 0x3000000C.
#ifdef NON_MATCHING
s32 GameSession_IsAOrStartHeld(void) {  // differs: the last test becomes sltu (the ROM branches, v0 = 1 in the delay slot)
    ControllerDevice* pad = gGameContextPtr->unk48->getControllerSystem()->entries[0];
    if (pad == NULL) {
        return 0;
    }
    pad->update(0);
    if (pad->getButtonState(0x3000000F)) {
        return 1;
    }
    if (pad->getButtonState(0x3000000C)) {
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("src/seg2/game_session", GameSession_IsAOrStartHeld);
#endif

#ifdef NON_MATCHING
// vfunc16: creates the session's subsystems: the directory stack ("GAMEDATA"), sound, track
// objects, debug text, cameras, factories, the object definitions (`<level>.OCB` or
// "CHARDEFS.OCB", and the UI's by state), the ground table, collision, scripts, the round clock,
// the level table of the difficulty, a demo (`demos\<name>`), the level's track object, the free
// and chase cameras, the message dispatcher and the input handlers (player, two cameras, menu).
void GameSession::create(const char* name, s32 arg) {  // differs: register allocation and scheduling throughout, one instruction short
    char ocbName[0x20];
    char uiName[0x20];
    GameContext* game = gGameContextPtr;
    this->game = game;
    app = game->unk48;
    GameState* state = gGameState;
    GameSubContext* sub = &game->unk54;
    this->sub = sub;
    unk7C = game->unk48->unk78;

    unk10 = new DirectoryStack;
    unk10->set("GAMEDATA");
    unk14 = new SoundFrontEnd;
    unk14->start();
    unk18 = new TrackObjManager;
    unk18->loadHouseSets();
    unk1C = new DebugText;
    unk1C->loadFont();
    sub->unkC0 = 1023.0f;
    unk60 = new CameraRig;
    unk60->setup();
    unk38 = new WorldObjectFactory;
    unk38->attachDevice();
    unk44 = new MotionStateFactory;
    unk44->init();
    unk70 = new EffectMaster;
    unk70->init();

    char* level = sub->unk17C;
    if (gGameSubContext->getState() == 3) {
        strcpy(ocbName, "LEVELS\\");
        strcat(ocbName, gHeadlineDb->unkC4);
    } else if (strlen(level) != 0) {
        strcpy(ocbName, "LEVELS\\");
        strcat(ocbName, level);
    } else {
        strcpy(ocbName, "EMPTY");
    }
    switch (gGameSubContext->getState()) {
        case 5:
            strcpy(uiName, "IGUIDEFS");
            break;
        case 4:
            strcpy(uiName, "LEVELMAP");
            break;
        case 3:
            strcpy(uiName, "PAPER");
            break;
        case 6:
            strcpy(uiName, "CINEMA");
            break;
        case 7:
            strcpy(uiName, "MEMCARD");
            break;
        default:
            strcpy(uiName, "UIDEFS");
            break;
    }
    strcat(ocbName, ".OCB");
    strcat(uiName, ".OCB");
    unk3C = new ObjectDescDb;
    unk3C->load(gGameSubContext->unk124 != 0 ? "CHARDEFS.OCB" : ocbName, 0x4100);
    unk3C->loadFromDir("UI", uiName, 0x200);
    unk40 = new ObjectRecordList;
    unk40->func_800F1F4C();
    unk34 = new GameObjectManager;
    unk34->setup();
    unk30 = new GroundTable;
    unk30->load("LEVELS\\GROUND.PGB");
    unk2C = new CollisionManager;
    unk2C->init();
    unk24 = new ScriptCache;
    unk24->init();
    unk28 = new RoundClock;
    if (sub->unk11C != 0 && sub->unk108 != 0) {
        sub->levelIndex = 0;
    }
    unk48 = new LevelTable;
    switch (gGameSettings->difficulty) {
        case 0:
            unk48->load("LEVELS\\EASY.UDB");
            break;
        case 1:
            unk48->load("LEVELS\\MEDIUM.UDB");
            break;
        case 2:
            unk48->load("LEVELS\\HARD.UDB");
            break;
    }
    unk14->attachListener();
    gSfxPlayer->setVolume(gGameSettings->sfxVolume);
    if (state->loadsLevelData()) {
        unk18->enterTrackDir();
    }
    if (sub->unk168 != 0) {
        unk6C = new DemoRecording;
        unk6C->clearFinished();
        char demo[0x20] = "demos\\";
        strcat(demo, sub->unk16C);
        Dmb_Read(demo);
        sub->levelIndex = unk6C->level;
        srand(unk6C->seed);
    }
    LevelInfo* info = unk48->levels[sub->levelIndex];
    unk28->reset();
    unk28->unk30 = info->untimed == 0;
    ObjectDesc* desc = unk3C->add();
    if (state->loadsLevelData()) {
        char base[8];
        char trackDir[0x50];
        char dir[0x20];
        Name8_ToBaseName(base, info->track);
        Name8_Copy(desc->name, base);
        Name8_Copy(desc->script, "TRACK");
        Name8_ToBaseName(desc->names[0].name[0], desc);
        ObjectRecord* rec = unk40->add(desc);
        desc->objectClass = 0x14;
        desc->passThrough = 1;
        desc->unk90 = 1;
        desc->unk88 = 1;
        strcpy(trackDir, "GAMEDATA\\TRACKS\\");
        Name8_ToString(dir, base);
        unk10->push("TRACKS");
        unk10->push(dir);
        ScriptedObject* track = unk34->makeObject(rec, 0);
        unk10->pop();
        unk10->pop();
        unk2C->unk0.setWorld((CollideObject*)track);
    }
    GolStream::setCurrentDir("GAMEDATA");
    if (gGameSubContext->getState() != 3) {
        unk70->loadResources();
    }
    unk64 = new FreeCamera;
    unk64->reset();
    unk60->setDriver(1, unk64);
    Vec3f pos = *(Vec3f*)&unk48->unk1C;
    Vec3f dir = *(Vec3f*)&unk48->unk34;
    unk64->setGoalPos(&pos);
    unk64->setGoalDir(&dir);
    unk64->unk150 = pos;
    unk64->unk15C = dir;
    if (gPlayer != NULL) {
        unk68 = unk34->makeObject(unk40->add(unk3C->findByClass(0x18)), 1);
        ((GameObject*)unk68)->setPassThrough();
        ((ChaseCamera*)unk68)->follow((ScriptedObject*)gPlayer);
        f32 farClip = unk48->getFarClip((u8)sub->levelIndex);
        sub->unkC0 = farClip;
        GolCameraBase* camera = ((ChaseCamera*)unk68)->camera;
        camera->farClip = farClip;
        camera->flags |= 2;
        unk60->setDriver(0, (CameraDriver*)unk68);
        unk60->selectDriver(0);
    }
    unk20 = new MessageDispatcher;
    unk20->allocate(1, 1);
    unk4C = new InputRouter;
    unk4C->init();
    unk34->makeAllGroups();

    PlayerInput* player = new PlayerInput;
    unk50 = player;
    player->reset();
    ((PlayerInput*)unk50)->selectLayout();
    unk50->setMaps((InputHandler_Maps*)&gButtonLayout);
    if (gPlayer != NULL) {
        ((PlayerInput*)unk50)->player = gPlayer;
    }
    unk4C->setHandler(1, unk50);
    unk50->setAuxAxisButtons(gPlayerInputAuxAxes);
    unk50->setPadAxisButtons(gPlayerInputPadAxes);
    if (unk68 != NULL) {
        CameraInput* chase = new CameraInput;
        unk58 = chase;
        chase->reset();
        unk58->setMaps(gCameraInputMaps);
        ((CameraInput*)unk58)->unk68 = (CameraDriver*)unk68;
        unk4C->setHandler(2, unk58);
        unk58->setAuxAxisButtons(gCameraInputAuxAxes);
        unk58->setPadAxisButtons(gCameraInputPadAxes);
    }
    CameraInput* free = new CameraInput;
    unk54 = free;
    free->reset();
    unk54->setMaps(gCameraInputMaps);
    ((CameraInput*)unk54)->unk68 = unk64;
    unk54->setAuxAxisButtons(gCameraInputAuxAxes);
    unk54->setPadAxisButtons(gCameraInputPadAxes);
    unk4C->setHandler(3, unk54);
    MenuInput* menu = new MenuInput;
    unk5C = menu;
    menu->reset();
    unk5C->setMaps(gMenuInputMaps);
    unk4C->setHandler(0, unk5C);
    unk5C->setAuxAxisButtons(gMenuInputAuxAxes);
    unk5C->setPadAxisButtons(gMenuInputPadAxes);
    if (gPlayer != NULL) {
        unk4C->setMode(1);
    }
    unk28->addSubscriberTime();
    unk34->startObjects();
    unk2C->table.unk0 = 1;
    sub->unkEC = sub->levelIndex;
    unk90 = 0;
    unk8C = 0;
}
#else
INCLUDE_ASM("src/seg2/game_session", create__11GameSessionPCcl);
#endif

INCLUDE_RODATA("src/seg2/game_session", D_800B1A1C);

INCLUDE_RODATA("src/seg2/game_session", D_800B1A24);

INCLUDE_RODATA("src/seg2/game_session", D_800B1A2C);

INCLUDE_RODATA("src/seg2/game_session", D_800B1A34);

INCLUDE_RODATA("src/seg2/game_session", D_800B1A44);

INCLUDE_RODATA("src/seg2/game_session", D_800B1A48);

INCLUDE_RODATA("src/seg2/game_session", D_800B1A5C);

INCLUDE_RODATA("src/seg2/game_session", D_800B1A6C);

INCLUDE_RODATA("src/seg2/game_session", D_800B1A80);

INCLUDE_RODATA("src/seg2/game_session", D_800B1A90);

INCLUDE_RODATA("src/seg2/game_session", D_800B1A98);

INCLUDE_RODATA("src/seg2/game_session", D_800B1AA0);

INCLUDE_RODATA("src/seg2/game_session", D_800B1AB4);

INCLUDE_RODATA("src/seg2/game_session", D_800B1ABC);

INCLUDE_RODATA("src/seg2/game_session", jtbl_800B1AC0);

#ifdef NON_MATCHING
// Deletes an input handler after its vfunc5.
static inline void deleteHandler(InputHandler* h) {
    if (h != NULL) {
        h->vfunc5();
        delete h;
    }
}

// vfunc17: destroys what create made. Leaving the in-game menu (state 5) with `unk10` set flips the
// character and steps the difficulty (0 -> 1 -> 2 -> 0); after a demo the progress is reset; after
// the paper (state 3) with `unk18` set the next headline page is loaded.
void GameSession::destroy() {  // differs: 7 instructions short: the headline-page flag and the delete null tests are laid out differently
    GameSubContext* sub = &gGameContextPtr->unk54;
    if (sub->getState() == 5) {
        GameSettings* settings = gGameSettings;
        if (sub->unk10 != 0) {
            if (settings->unk18 == 1) {
                settings->setGirl(0);
            } else {
                settings->setGirl(1);
            }
            switch (settings->difficulty) {
                case 0:
                    settings->setDifficulty(1);
                    break;
                case 1:
                    settings->setDifficulty(2);
                    break;
                case 2:
                    settings->setDifficulty(0);
                    break;
            }
        }
    }
    unk2C->table.unk0 = 0;
    s32 demo = FALSE;
    unk10->apply();
    s32 newPage = FALSE;
    if (unk6C != NULL) {
        sub->resetProgress();
        demo = TRUE;
        unk6C->release();
        delete unk6C;
        unk6C = NULL;
        newPage = FALSE;
    }
    if (sub->getState() == 3) {
        newPage = gGameSubContext->unk18 != 0;
    }
    if (newPage) {
        if (gGeneralHeadlinesOnly) {
            gGeneralHeadlinesOnly = 0;
            CheatCodes::cheatHeadline(0);
        } else {
            gHeadlineDb->loadPage();
        }
    }
    unk28->release();
    delete unk28;
    unk24->freeAll();
    delete unk24;
    unk4C->unbindAll();
    delete unk4C;
    deleteHandler(unk5C);
    deleteHandler(unk54);
    deleteHandler(unk58);
    deleteHandler(unk50);
    unk20->release();
    delete unk20;
    unk64->release();
    delete unk64;
    unk48->unload();
    delete unk48;
    gGameContextPtr->unk54.levelIndex = gGameContextPtr->unk54.unkEC;
    unk2C->shutdown();
    delete unk2C;
    unk30->freeEntries();
    delete unk30;
    unk34->destroyAll();
    delete unk34;
    unk40->removeAll();
    delete unk40;
    unk70->shutdown();
    delete unk70;
    unk70 = NULL;
    unk3C->removeAll();
    delete unk3C;
    unk44->shutdown();
    delete unk44;
    unk38->detachDevice();
    delete unk38;
    unk60->releaseCameras();
    delete unk60;
    unk1C->unloadFont();
    delete unk1C;
    unk18->releaseHouseSets();
    delete unk18;
    unk14->shutdown();
    delete unk14;
    unk10->clear();
    delete unk10;
    if (demo) {
        gGameContextPtr->unk54.unk168 = 0;
        gGameContextPtr->unk54.unk164 = 0;
    }
}
#else
INCLUDE_ASM("src/seg2/game_session", destroy__11GameSession);
#endif

void GameSession::func_800BFA74(s32, s32) {
}

void GameSession::func_800BFA7C() {
}

void GameSession::func_800BFA84() {
}

void GameSession::func_800BFA8C() {
}

GameSession::~GameSession() {
    gGameSession = NULL;
}

GameSession::GameSession() {
    unk50 = NULL;
    unk54 = NULL;
    unk58 = NULL;
    unk5C = NULL;
    unk60 = NULL;
    unk64 = NULL;
    unk68 = NULL;
    unk6C = NULL;
    gGameSession = this;
}
