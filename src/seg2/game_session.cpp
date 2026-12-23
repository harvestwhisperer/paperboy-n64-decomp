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
#include "ids/objects.h"
#include "types/input/input_device.h"

char D_80125890[] = ":*";
GameSession* gGameSession = NULL;
s32 D_80125898 = 1;
s32 D_8012589C = 0;
s32 D_801258A0 = 0;

// An unused "NULL" of a header's inline function.
static inline const char* nullName() {
    return "NULL";
}

GameSession::GameSession() {
    playerInput = NULL;
    freeCameraInput = NULL;
    chaseCameraInput = NULL;
    menuInput = NULL;
    cameraRig = NULL;
    freeCamera = NULL;
    chaseCamera = NULL;
    demoRecording = NULL;
    gGameSession = this;
}

GameSession::~GameSession() {
    gGameSession = NULL;
}

void GameSession::func_800BFA8C() {
}

void GameSession::func_800BFA84() {
}

void GameSession::func_800BFA7C() {
}

void GameSession::func_800BFA74(s32, s32) {
}

// Whether `pad` holds A or Start.
static inline u8 holdsAOrStart(ControllerDevice* pad) {
    if (pad->getButtonState(INPUT_PAD_A)) {
        return 1;
    }
    if (pad->getButtonState(INPUT_PAD_START)) {
        return 1;
    }
    return 0;
}

// Whether controller 0 holds A or Start.
s32 GameSession_IsAOrStartHeld(void) {
    ControllerDevice* pad = gGameContextPtr->app->getControllerSystem()->entries[0];
    if (pad == NULL) {
        return 0;
    }
    pad->update(0);
    return holdsAOrStart(pad);
}

static inline s32 difficultyOf(GameSettings* settings) {
    return settings->difficulty;
}

// The level's track, as its files have it.
static inline void getTrackName(LevelInfo* level, char* out) {
    Name8_ToBaseName(out, level->track);
}

// Creates the session's subsystems: the directory stack ("GAMEDATA"), sound, track
// objects, debug text, cameras, factories, the object definitions (`<level>.OCB` or
// "CHARDEFS.OCB", and the UI's by state), the ground table, collision, scripts, the round clock,
// the level table of the difficulty, a demo (`demos\<name>`), the level's track object, the free
// and chase cameras, the message dispatcher and the input handlers (player, two cameras, menu).
void GameSession::create(const char* name, s32 arg) {
    char ocbName[32];
    char uiName[32];
    GameContext* game = gGameContextPtr;
    GolRenderDevice* device = game->app->renderDevice;
    this->game = game;
    app = game->app;
    GameState* state = gGameState;
    GameSubContext* sub = &game->subContext;
    this->sub = sub;
    this->renderDevice = device;

    directories = new DirectoryStack;
    directories->set("GAMEDATA");
    sound = new SoundFrontEnd;
    sound->start();
    trackObjs = new TrackObjManager;
    trackObjs->loadHouseSets();
    debugText = new DebugText;
    debugText->loadFont();
    sub->farClip = 1023.0f;
    cameraRig = new CameraRig;
    cameraRig->setup();
    objectFactory = new WorldObjectFactory;
    objectFactory->attachDevice();
    motionFactory = new MotionStateFactory;
    motionFactory->init();
    effectMaster = new EffectMaster;
    effectMaster->init();

    if (gGameSubContext->getState() == 3) {
        strcpy(ocbName, "LEVELS\\");
        strcat(ocbName, gHeadlineDb->pageName);
    } else {
        char* level = sub->levelName;
        if (strlen(level) != 0) {
            strcpy(ocbName, "LEVELS\\");
            strcat(ocbName, level);
        } else {
            strcpy(ocbName, "EMPTY");
        }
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
    objectDescs = new ObjectDescDb;
    if (gGameSubContext->useCharDefs != 0) {
        objectDescs->load("CHARDEFS.OCB", 0x4100);
    } else {
        objectDescs->load(ocbName, 0x4100);
    }
    objectDescs->loadFromDir("UI", uiName, 0x200);
    records = new ObjectRecordList;
    records->func_800F1F4C();
    objects = new GameObjectManager;
    objects->setup();
    ground = new GroundTable;
    ground->load("LEVELS\\GROUND.PGB");
    collision = new CollisionManager;
    collision->init();
    scripts = new ScriptCache;
    scripts->init();
    roundClock = new RoundClock;
    if (sub->useFrontEnd != 0 && sub->noLevelPicked != 0) {
        sub->levelIndex = 0;
    }
    this->levels = new LevelTable;
    switch (difficultyOf(gGameSettings)) {
        case 0:
            this->levels->load("LEVELS\\EASY.UDB");
            break;
        case 1:
            this->levels->load("LEVELS\\MEDIUM.UDB");
            break;
        case 2:
            this->levels->load("LEVELS\\HARD.UDB");
            break;
    }
    sound->attachListener();
    gSfxPlayer->setVolume(gGameSettings->sfxVolume);
    if (state->loadsLevelData()) {
        trackObjs->enterTrackDir();
    }
    if (sub->playingDemo != 0) {
        demoRecording = new DemoRecording;
        demoRecording->clearFinished();
        char demo[32] = "demos\\";
        strcat(demo, sub->demoName);
        Dmb_Read(demo);
        sub->levelIndex = demoRecording->level;
        srand(demoRecording->seed);
    }
    LevelInfo* info = this->levels->levels[sub->levelIndex];
    roundClock->reset();
    roundClock->timed = info->untimed == 0;
    ObjectDesc* desc = objectDescs->add();
    char base[8];
    if (state->loadsLevelData()) {
        char trackDir[80];
        char dir[32];
        getTrackName(info, base);
        Name8_Copy(desc->name, base);
        Name8_Copy(desc->script, "TRACK");
        Name8_ToBaseName(desc->names[0].name[0], desc);
        ObjectRecord* rec = records->add(desc);
        desc->objectClass = OBJCLASS_COLLIDE;
        desc->passThrough = 1;
        desc->isTrack = 1;
        desc->alwaysActive = 1;
        strcpy(trackDir, "GAMEDATA\\TRACKS\\");
        Name8_ToString(dir, base);
        directories->push("TRACKS");
        directories->push(dir);
        ScriptedObject* track = objects->makeObject(rec, 0);
        directories->pop();
        directories->pop();
        collision->ground.setWorld((CollideObject*)track);
    }
    GolStream::setCurrentDir("GAMEDATA");
    if (gGameSubContext->getState() != 3) {
        effectMaster->loadResources();
    }
    freeCamera = new FreeCamera;
    freeCamera->reset();
    cameraRig->setDriver(1, freeCamera);
    Vec3f pos = this->levels->cameraPos;
    Vec3f dir = this->levels->cameraDir;
    freeCamera->setGoalPos(&pos);
    freeCamera->setGoalDir(&dir);
    freeCamera->smoothedPos = pos;
    freeCamera->viewForward = dir;
    if (gPlayer != NULL) {
        chaseCamera = (ChaseCamera*)objects->makeObject(
            records->add(objectDescs->findByClass(OBJCLASS_CHASE_CAMERA)), 1);
        chaseCamera->setPassThrough();
        chaseCamera->follow((ScriptedObject*)gPlayer);
        f32 farClip = this->levels->getFarClip((u8)sub->levelIndex);
        sub->farClip = farClip;
        GolCameraBase* camera = chaseCamera->camera;
        camera->farClip = farClip;
        camera->flags |= CAMERA_PROJ_DIRTY;
        cameraRig->setDriver(0, chaseCamera);
        cameraRig->selectDriver(0);
    }
    dispatcher = new MessageDispatcher;
    dispatcher->allocate(1, 1);
    inputRouter = new InputRouter;
    inputRouter->init();
    objects->makeAllGroups();

    PlayerInput* player = new PlayerInput;
    playerInput = player;
    player->reset();
    ((PlayerInput*)playerInput)->selectLayout();
    InputHandler_Maps maps[3] = { { gButtonLayout, gStickLayout }, { NULL, NULL }, { NULL, NULL } };
    playerInput->setMaps(maps);
    if (gPlayer != NULL) {
        ((PlayerInput*)playerInput)->player = gPlayer;
    }
    inputRouter->setHandler(1, playerInput);
    playerInput->setAuxAxisButtons(gPlayerInputAuxAxes);
    playerInput->setPadAxisButtons(gPlayerInputPadAxes);
    if (chaseCamera != NULL) {
        CameraInput* chase = new CameraInput;
        chaseCameraInput = chase;
        chase->reset();
        chaseCameraInput->setMaps(gCameraInputMaps);
        ((CameraInput*)chaseCameraInput)->driver = chaseCamera;
        inputRouter->setHandler(2, chaseCameraInput);
        chaseCameraInput->setAuxAxisButtons(gCameraInputAuxAxes);
        chaseCameraInput->setPadAxisButtons(gCameraInputPadAxes);
    }
    CameraInput* free = new CameraInput;
    freeCameraInput = free;
    free->reset();
    freeCameraInput->setMaps(gCameraInputMaps);
    ((CameraInput*)freeCameraInput)->driver = freeCamera;
    freeCameraInput->setAuxAxisButtons(gCameraInputAuxAxes);
    freeCameraInput->setPadAxisButtons(gCameraInputPadAxes);
    inputRouter->setHandler(3, freeCameraInput);
    MenuInput* menu = new MenuInput;
    menuInput = menu;
    menu->reset();
    menuInput->setMaps(gMenuInputMaps);
    inputRouter->setHandler(0, menuInput);
    menuInput->setAuxAxisButtons(gMenuInputAuxAxes);
    menuInput->setPadAxisButtons(gMenuInputPadAxes);
    if (gPlayer != NULL) {
        inputRouter->setMode(1);
    }
    roundClock->addSubscriberTime();
    objects->startObjects();
    collision->table.enabled = 1;
    sub->nextLevelIndex = sub->levelIndex;
    pauseMenuState = 0;
    waitTime = 0;
}

// Destroys what create made. Leaving a level (state 5) in the auto run (GameSubContext::autoRun) flips the
// character and steps the difficulty (0 -> 1 -> 2 -> 0); after a demo the progress is reset; after
// the paper (state 3) in the headline run (headlineRun) the next headline page is loaded.
void GameSession::destroy() {
    GameSubContext* sub = &gGameContextPtr->subContext;
    if (sub->getState() == 5) {
        GameSettings* settings = gGameSettings;
        if (sub->autoRun != 0) {
            if (settings->girl == 1) {
                settings->setGirl(0);
            } else {
                settings->setGirl(1);
            }
            switch (difficultyOf(settings)) {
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
    collision->table.enabled = 0;
    s32 demo = FALSE;
    directories->apply();
    if (demoRecording != NULL) {
        sub->resetProgress();
        demo = TRUE;
        demoRecording->release();
        delete demoRecording;
        demoRecording = NULL;
    }
    s32 newPage = FALSE;
    if (sub->getState() == 3) {
        newPage = gGameSubContext->headlineRun != 0;
    }
    if (newPage) {
        if (!gGeneralHeadlinesOnly) {
            gHeadlineDb->loadPage();
        } else {
            gGeneralHeadlinesOnly = 0;
            CheatCodes::cheatHeadline(0);
        }
    }
    roundClock->release();
    delete roundClock;
    scripts->freeAll();
    delete scripts;
    inputRouter->unbindAll();
    delete inputRouter;
    if (menuInput != NULL) {
        menuInput->release();
        delete menuInput;
    }
    if (freeCameraInput != NULL) {
        freeCameraInput->release();
        delete freeCameraInput;
    }
    if (chaseCameraInput != NULL) {
        chaseCameraInput->release();
        delete chaseCameraInput;
    }
    if (playerInput != NULL) {
        playerInput->release();
        delete playerInput;
    }
    dispatcher->release();
    delete dispatcher;
    freeCamera->release();
    delete freeCamera;
    this->levels->unload();
    delete this->levels;
    sub->levelIndex = sub->nextLevelIndex;
    collision->shutdown();
    delete collision;
    ground->freeEntries();
    delete ground;
    objects->destroyAll();
    delete objects;
    records->removeAll();
    delete records;
    effectMaster->shutdown();
    delete effectMaster;
    effectMaster = NULL;
    objectDescs->removeAll();
    delete objectDescs;
    motionFactory->shutdown();
    delete motionFactory;
    objectFactory->detachDevice();
    delete objectFactory;
    cameraRig->releaseCameras();
    delete cameraRig;
    debugText->unloadFont();
    delete debugText;
    trackObjs->releaseHouseSets();
    delete trackObjs;
    sound->shutdown();
    delete sound;
    directories->clear();
    delete directories;
    if (demo) {
        sub->playingDemo = 0;
        sub->recordingDemo = 0;
    }
}
