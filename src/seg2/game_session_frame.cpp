#include "common.h"
#include "types/n64_controller_system.h"
#include "types/round_clock.h"
#include "types/game.h"
#include "types/sound_front_end.h"
#include "types/game_session.h"
#include "types/level_table.h"
#include "src/main/music_player.h"
#include "src/main/pak_note_name.h"
#include "src/main/name_utils.h"
// This TU defines GameSession::runFrame (game_session_frame.h hides the address alias here).
#define GAME_SESSION_FRAME_TU
#include "src/seg2/game_session_frame.h"
#include "src/seg2/game_session.h"
#include "src/seg2/level_table.h"
#include "src/seg2/round_clock.h"
#include "src/seg2/route_map.h"
#include "types/app.h"
#include "types/ui_manager.h"
#include "types/ui_element.h"
#include "types/ui_title_screen.h"
#include "types/ui_round_results.h"
#include "types/input_router.h"
#include "types/camera_rig.h"
#include "types/player.h"
#include "types/tutorial.h"
#include "types/game_settings.h"
#include "types/cheat_codes.h"
#include "types/object_name_table.h"
#include "types/object_record_props.h"
#include "types/game_object.h"
#include "types/game_object_manager.h"
#include "types/track_obj_manager.h"
#include "types/render/gol_render_device.h"
#include "types/game_state.h"
#include "types/session_runner.h"
#include "types/demo_recording.h"
#include "types/effect_master.h"
#include "types/collision_manager.h"
#include "src/main/sound_front_end.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/input_router.h"
#include "src/seg2/player.h"
#include "src/seg2/tutorial.h"
#include "src/seg2/game_settings.h"
#include "src/seg2/cheat_codes.h"
#include "src/seg2/object_name_table.h"
#include "src/seg2/game_state.h"
#include "src/seg2/session_runner.h"
#include "src/seg2/headline_db.h"
#include "src/seg2/ui_commands.h"
#include "ids/songs.h"

u32 gSelectedLevel = 0;

// An unused "NULL" of a header's inline function.
static inline const char* nullName() {
    return "NULL";
}

static inline GameContext* context() {
    return gGameContextPtr;
}

static inline GameSubContext* subContext() {
    return gGameSubContext;
}

static inline UiManager* uiManager() {
    return gUiManager;
}

static inline MusicPlayer* music() {
    return gMusicPlayer;
}

static inline ObjectNameTable* objectNames() {
    return gObjectNameTable;
}

static inline RouteMap* routeMap() {
    return gRouteMap;
}

static inline LevelInfo* levelAt(LevelTable* table, s32 i) {
    return table->levels[i];
}

// The level's name, as its files have it.
static inline void getLevelName(LevelInfo* level, char* out) {
    Name8_ToBaseName(out, level->name);
}

// The time (ms) the last frame took.
static inline u32 frameTime() {
    return gGameContextPtr->app->frameTicks;
}

// Whether the session runs normally: not in a level (state 5) or cinema (6) whose title screen is
// still up (GameSubContext::waitForStart).
static inline s32 isRunning(GameSubContext* sub) {
    return (sub->getState() != 5 && sub->getState() != 6) || sub->waitForStart == 0;
}

// Whether a level's or cinema's title screen is up.
static inline s32 showsTitle(GameSubContext* sub) {
    return (sub->getState() == 5 || sub->getState() == 6) && sub->waitForStart != 0;
}

// Whether the UI takes a pause request: no screen up (UiManager::screenShown) or the pause screen.
static inline s32 canTogglePause(UiManager* ui) {
    return ui->screenShown == 0 || ui->paused != 0;
}

static inline void setPauseShown(UiManager* ui, s32 on) {
    ui->paused = on;
}

static inline ObjectRecord_Props2* optionProps(GameObject* item) {
    return (ObjectRecord_Props2*)item->props;
}

// Sets a flag through its address: the ROM's store order in runFrame needs it.
static inline void setFlag(s32* flag, s32 value) {
    *flag = value;
}

// The session's loop until GameSubContext::stateDone or `running` ends it: per frame the input
// (event 0: quit, 8: stop, 2: the pause menu "PARG" on or off, with the "PAGA"/"PAGM" options
// set from the route map's arrows and map flags), the title screen of a level (closed by A or
// Start, or after 5 s), update and the track's drawing; then waits for the renderer.
void GameSession::runFrame() {
    GameContext* game = gGameContextPtr;
    setFlag(&this->running, 1);
    UiManager* ui = gUiManager;
    GameSubContext* sub = &game->subContext;
    N64App* app = game->app;
    objects->func_800F40D4(0);
    while (sub->stateDone == 0 && this->running != 0) {
        if (!app->updateFrame(this)) {
            break;
        }
        s32 event = -1;
        if (isRunning(sub)) {
            event = inputRouter->processEvents();
        }
        switch (event) {
            case -1:
                break;
            case 0:
                sub->running = 0;
                // falls through
            case 8:
                this->running = 0;
                break;
            case 2: {
                GameSettings* settings = gGameSettings;
                inputRouter->setMode(0);
                if (gGameSubContext->lives > 0) {
                    switch (pauseMenuState) {
                        case 0:
                            if (canTogglePause(ui)) {
                                if (settings->hintsOn != 0 && gTutorial->showing != 0) {
                                    ui->hideScreen();
                                }
                                roundClock->setPaused(1);
                                ui->showScreen("PARG");
                                setPauseShown(ui, 1);
                                pauseMenuState = 3;
                                music()->setVolume(0);
                                gSoundFrontEnd->pause();
                                ObjectRecord_Props2* item = optionProps(objectNames()->find("PAGA"));
                                if (gRouteMap->arrowsShown) {
                                    item->index = 0;
                                } else {
                                    item->index = 1;
                                }
                                item = optionProps(objectNames()->find("PAGM"));
                                if (gRouteMap->miniMapShown) {
                                    item->index = 0;
                                } else {
                                    item->index = 1;
                                }
                            }
                            break;
                        case 3:
                            if (canTogglePause(ui)) {
                                if (ui->introStep >= 4) {
                                    roundClock->setPaused(0);
                                }
                                ui->hideScreen();
                                ui->paused = 0;
                                inputRouter->setMode(1);
                                if (gPlayer != NULL) {
                                    gPlayer->unpause();
                                }
                                cameraRig->selectDriver(0);
                                pauseMenuState = 0;
                                music()->setVolume(gGameSettings->musicVolume);
                                gSoundFrontEnd->resume();
                                if (settings->hintsOn != 0 && gTutorial->showing != 0) {
                                    ui->showScreen("TUDY");
                                }
                            }
                    }
                }
                break;
            }
        }
        if (showsTitle(sub)) {
            waitTime += frameTime();
            if (GameSession_IsAOrStartHeld() || waitTime >= 5000) {
                sub->waitForStart = 0;
                func_800BFA74(0, 0);
                waitTime = 0;
            }
            if (GameSession_IsAOrStartHeld()) {
                gInputRouter->clearQueues();
            }
        }
        if (isRunning(sub)) {
            update();
        }
        if (isRunning(sub)) {
            trackObjs->drawWorld();
        }
    }
    trackObjs->device->waitIdle();
    sub->stateDone = 0;
}

// The text of an option item's current choice.
static inline const char* currentOption(ObjectRecord_Props2* props) {
    return props->options[props->index];
}

// Whether the round clock is held (RoundClock::held).
static inline s32 isHeld(RoundClock* clock) {
    return clock->held;
}

// The cinema to play next.
static inline void setMovie(GameSubContext* sub, const char* name) {
    strcpy(sub->cinemaName, name);
}

// One frame: the elapsed time (doubled by the rush cheat, halved by waking, at most 100
// ms; 40 ms in demos), the child game state, the UI's command (0x04..0x1F/0x39/0x4D: pick a level,
// 0x31..0x33: difficulty, 0x20/0x22: start a level, 0x21: leave the pause menu, 0x23: the title
// screen, 0x24/0x25: the map and arrow options, 0x36..0x6B: the Controller Pak menu, ...), then
// input, effects, UI, round clock (end of the round), objects, cameras, sound, collision and the
// demo.
void GameSession::update() {
    char name[8];
    u32 dt = gGameContextPtr->app->frameTicks;
    GameSubContext* sub = gGameSubContext;

    if (gCheatCodes->rush) {
        dt *= 2;
    }
    if (gCheatCodes->waking) {
        if (gGameState->isInGame()) {
            dt = (s32)dt / 2;
        }
    }
    if (dt > 100) {
        dt = 100;
    }
    if (sub->playingDemo != 0) {
        dt = 40;
    }
    if (sub->recordingDemo != 0) {
        dt = 40;
        demoRecording->recordFrame();
    }
    if (gSessionRunner->child != NULL) {
        gSessionRunner->child->update(dt);
    }
    s32 pickLevel = 0;
    GameSettings* settings = gGameSettings;
    s32 resume = 0;
    u32 result = gUiManager->updateResult();
    switch (result) {
        case 0x00: case 0x01: case 0x02: case 0x03:
            break;
        case 0x36: case 0x37: case 0x3A: case 0x3B: case 0x3C: case 0x3D: case 0x43: case 0x44:
        case 0x45: case 0x4A: case 0x4E: case 0x51: case 0x52: case 0x53: case 0x54: case 0x55:
        case 0x56: case 0x57: case 0x58: case 0x59: case 0x5A: case 0x5B: case 0x5C: case 0x5D:
        case 0x5E: case 0x5F: case 0x60: case 0x61: case 0x62: case 0x63: case 0x64: case 0x65:
        case 0x66: case 0x67: case 0x68: case 0x69: case 0x6A: case 0x6B: case 0x6C: case 0x6D:
#if defined(VERSION_PAL)
        case 0x6E: case 0x6F:
#endif
            sub->pakSaveMenu->handleResult(result);
            break;
        case 0x04: case 0x05: case 0x06: case 0x07: case 0x08: case 0x09: case 0x0A: case 0x0B:
        case 0x0C: case 0x0D: case 0x0E: case 0x0F: case 0x10: case 0x11: case 0x12: case 0x13:
        case 0x14: case 0x15: case 0x16: case 0x17: case 0x18: case 0x19: case 0x1A: case 0x1B:
        case 0x1C: case 0x1D: case 0x1E: case 0x1F: case 0x39: case 0x4D: {
            Name8_Copy(name, sub->levelName);
            u32 index = gLevelTable->findIndex(name);
            s32 noPak = FALSE;
            if (result == 0x4D || result == 0x39) {
                noPak = TRUE;
            }
            if (noPak || gPakSaveMenu->touchPak()) {
                s32 open = (gLevelTable->isLevelOpen(index) && gLevelTable->isAllowedAtDifficulty(index)) ||
                    gGameSubContext->allLevelsOpen != 0;
                if (open) {
                    pickLevel = 1;
                    gSelectedLevel = index;
                    GameSubContext* s = gGameSubContext;
                    s->coinsBefore = s->countCoins(gSelectedLevel);
                    s->setNextState(3);
                }
            }
            break;
        }
        case 0x31:
            settings->setDifficulty(0);
            sub->updateUnlockedLevels();
            break;
        case 0x32:
            settings->setDifficulty(1);
            sub->updateUnlockedLevels();
            break;
        case 0x33:
            settings->setDifficulty(2);
            sub->updateUnlockedLevels();
            break;
        case 0x2F:
            gUiManager->returnToLevelSelect();
            break;
        case 0x35:
            gUiManager->showLevelSelect();
            break;
        case 0x20:
            if (gUiManager->paused != 0) {
                gUiManager->hideScreen();
                gUiManager->showScreen("PARG");
            } else {
                resume = 1;
                startLevel();
            }
            break;
        case 0x48: {
            UiManager* ui = uiManager();
            if (gGameContextPtr->app->getControllerSystem()->count != 0) {
                if (gPakSaveMenu->isPakReady()) {
                    ui->hideScreen();
                    ui->showScreen("TOP");
                } else {
                    ui->hideScreen();
                    ui->showScreen("NMC0");
                }
            }
            break;
        }
        case 0x46: {
            UiManager* ui = uiManager();
            ui->hideScreen();
            if (gPakSaveMenu->isPakReady()) {
                ui->showScreen("TOP");
            } else {
                ui->showScreen("NMD0");
            }
            break;
        }
        case 0x47: {
            UiManager* ui = uiManager();
            ui->hideScreen();
            ui->showScreen("TOP");
            break;
        }
        case 0x24: {
            ObjectRecord_Props2* props = (ObjectRecord_Props2*)gObjectNameTable->find("PAGM")->props;
            RouteMap* map = routeMap();
            if (strcmp(currentOption(props), "Map: Off") == 0) {
                map->miniMapShown = 0;
            } else if (strcmp(currentOption(props), "Map: On") == 0) {
                map->miniMapShown = 1;
            }
            break;
        }
        case 0x25: {
            ObjectRecord_Props2* props = (ObjectRecord_Props2*)gObjectNameTable->find("PAGA")->props;
            if (strcmp(currentOption(props), "Arrows: Off") == 0) {
                gRouteMap->arrowsShown = 0;
            } else if (strcmp(currentOption(props), "Arrows: On") == 0) {
                gRouteMap->arrowsShown = 1;
            }
            break;
        }
        case 0x28: case 0x2C: case 0x2D: case 0x2E: case 0x49: {
            char* back = gUiManager->screen->callerName;
            gUiManager->hideScreen();
            gUiManager->showScreen(back);
            break;
        }
        case 0x26:
            ((UiRoundResults*)gObjectNameTable->find("SBTY"))->advanceStep();
            break;
        case 0x23: {
            UiTitleScreen* title = (UiTitleScreen*)gObjectNameTable->find("SPNP");
            u32 done = title->done;
            if (done == 1) {
                s32 go = TRUE;
                if (gGameSubContext->headlineRun != 0) {
                    sub->stateDone = done;
                    sub->setNextState(3);
                    s32 held = GameSession_IsAOrStartHeld();
                    go = held != 0;
                    gGeneralHeadlinesOnly = held;
                    gInputRouter->clearQueues();
                }
                if (go) {
                    Name8_Copy(name, sub->levelName);
                    gSelectedLevel = gLevelTable->findIndex(name);
                    sub->levelName[0] = '\0';
                    if (gSelectedLevel == 0) {
                        startLevel();
                        resume = 1;
                    } else {
                        sub->stateDone = done;
                        sub->setNextState(4);
                        sub->currentSong = 0x24;
                        gMusicPlayer->play(SONG_MAP, 0);
                    }
                }
            } else {
                title->skipFlight();
                gUiManager->handleAction(0);
            }
            break;
        }
        case 0x3E:
            resume = 1;
            break;
        case 0x22:
            gMusicPlayer->setVolume(gGameSettings->musicVolume);
            gMusicPlayer->play(SONG_FILL05, 0);
            sub->levelAbandoned = 1;
            startLevel();
            resume = 1;
            break;
        case 0x30:
            sub->levelAbandoned = 1;
            sub->tutorialPicked = 0;
            gMusicPlayer->setVolume(gGameSettings->musicVolume);
            gMusicPlayer->play(SONG_FILL05, 0);
            sub->frontEndScreen = 5;
            sub->finishLevel();
            break;
        case 0x21:
            if (gUiManager->introStep >= 4) {
                roundClock->setPaused(0);
            }
            gUiManager->hideScreen();
            gUiManager->paused = 0;
            inputRouter->setMode(1);
            if (gPlayer != NULL) {
                gPlayer->unpause();
            }
            cameraRig->selectDriver(0);
            pauseMenuState = 0;
            gMusicPlayer->setVolume(gGameSettings->musicVolume);
            gSoundFrontEnd->resume();
            break;
        case 0x2B:
            gCheatCodes->showCodes();
            break;
        case 0x29:
            sub->currentSong = (sub->currentSong + 1) % 9;
            gMusicPlayer->play(sub->currentSong, 1);
            break;
        case 0x41:
            gPakSaveMenu->checkPakForSave();
            break;
        case 0x2A:
            sub->allLevelsOpen = 1;
            break;
    }
    if (sub->demoRequested != 0) {
        resume = 1;
        sub->stateDone = 1;
        sub->setNextState(5);
        pickLevel = 1;
        sub->demoRequested = 0;
        gSelectedLevel = 1;
        sub->playingDemo = 1;
    }
    if (pickLevel == 1) {
        s32 open = (this->levels->isLevelOpen(gSelectedLevel) && this->levels->isAllowedAtDifficulty(gSelectedLevel)) ||
            sub->allLevelsOpen != 0;
        if (open) {
            sub->stateDone = 1;
            sub->unk10C = 1;
            sub->noLevelPicked = 0;
            sub->nextLevelIndex = gSelectedLevel;
            return;
        }
    }
    if (resume == 1) {
        gUiManager->screenShown = 1;
        sub->unk10C = 0;
        sub->noLevelPicked = 0;
        inputRouter->setMode(1);
        cameraRig->selectDriver(0);
        pauseMenuState = 0;
    }
    inputRouter->update(dt);
    effectMaster->update((void*)dt);
    gUiManager->update(dt);
    if (sub->getState() == 1) {
        gPakSaveMenu->pollPak(dt);
    }
    roundClock->updateFrameRate(dt);
    if (!roundClock->isPaused()) {
        if (!isHeld(roundClock)) {
            roundClock->update(dt);
            RoundClock* clock = roundClock;
            s32 going = FALSE;
            if (clock->ending != 0 || clock->running != 0) {
                going = TRUE;
            }
            if (!going) {
                GameSubContext* s = subContext();
                s->finishLevel();
                if (s->playingDemo != 0) {
                    s->setNextState(6);
                    s->stateAfterCinema = 1;
                    setMovie(s, "TITLES");
                } else if (s->levelIndex == 0) {
                    s->frontEndScreen = 5;
                } else {
                    s32 met = FALSE;
                    if (s->levelIndex == 0x1B) {
                        met = gLevelTable->isGoalMet() != 0;
                    }
                    if (!met) {
                        s->frontEndScreen = 2;
                    }
                }
            }
        }
        if (!isHeld(roundClock)) {
            objects->update(dt);
        }
    }
    cameraRig->update(dt);
    objects->updateBackdrop(dt);
    sound->update(dt);
    if (!roundClock->isPaused()) {
        if (roundClock->held == 0) {
            collision->update(dt);
            trackObjs->update(dt);
        }
        s32 left = dt;
        while (left > 0) {
            if ((u32)left > 100) {
                left -= 100;
            } else {
                left = 0;
            }
        }
    }
    if (sub->playingDemo != 0 || sub->recordingDemo != 0) {
        if (demoRecording != NULL) {
            demoRecording->advance();
            if (demoRecording->isFinished()) {
#if defined(VERSION_PAL)
                sub->frontEndScreen = 8;
#endif
                sub->finishLevel();
            }
        }
    }
}


// Starts the current level: its name into GameSubContext::levelName, then state 6 (with the
// level's name as the cinema to play) for a kind-7 level before GameSubContext::skipCinemas is set,
// else state 5 with a random track (0x26..0x30) of music.
// Plays one of the level songs at random.
static inline void playLevelSong(GameSubContext* sub) {
    sub->setNextState(5);
    gRandIndex = (gRandIndex + 1) & 0x3FF;
    sub->currentSong = (u16)(gRandTable[gRandIndex] % 11) + 0x26;
    gMusicPlayer->play(sub->currentSong, 0);
}

void GameSession::startLevel() {
    char name[16];
    char levelName[8];
    char cinema[0x80];
    GameSubContext* sub = gGameSubContext;

    sub->stateDone = 1;
    gRoundClock->setPaused(1);
    LevelInfo* level = levelAt(gLevelTable, sub->levelIndex);
    getLevelName(level, levelName);
    Name8_ToString(name, levelName);
    strcpy(sub->levelName, name);
    if (sub->skipCinemas != 0) {
        playLevelSong(sub);
    } else if (level->kind == 7) {
        sub->setNextState(6);
        sub->stateAfterCinema = 5;
        strcpy(cinema, sub->levelName);
        strcpy(sub->cinemaName, cinema);
    } else {
        playLevelSong(sub);
    }
    if (sub->levelIndex == 0) {
        gRouteMap->loadHouses();
    }
}

GameSession* GameSession_Get(void) {
    return gGameSession;
}

s32 GameSession::getPauseMenuState() {
    return pauseMenuState;
}

void GameSession::func_800BE914(s32 v) {
    unk88 = v;
}

void GameSession::run() {
    runFrame();
}

void Game_EndState(void) {
    gGameSubContext->stateDone = 1;
}
