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
#include "types/unk_800F1B78_props.h"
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

INCLUDE_RODATA("src/seg2/game_session_frame", D_800B1700);

INCLUDE_RODATA("src/seg2/game_session_frame", D_800B1708);

INCLUDE_RODATA("src/seg2/game_session_frame", D_800B1710);

INCLUDE_RODATA("src/seg2/game_session_frame", D_800B1718);

#ifdef NON_MATCHING
// Whether the session runs normally: not in a level (state 5) or cinema (6) whose title screen is
// still up (GameSubContext::unk5F4).
static inline s32 isRunning(GameSubContext* sub) {
    s32 r = FALSE;
    if ((sub->getState() != 5 && sub->getState() != 6) || sub->unk5F4 == 0) {
        r = TRUE;
    }
    return r;
}

// Whether the UI takes a pause request: no screen up (UiManager::unk70) or the pause screen.
static inline s32 canTogglePause(UiManager* ui) {
    s32 r = FALSE;
    if (ui->unk70 == 0 || ui->unkB4 != 0) {
        r = TRUE;
    }
    return r;
}

// vfunc13: the session's loop until GameSubContext::unk100 or unk4 ends it: per frame the input
// (event 0: quit, 8: stop, 2: the pause menu "PARG" on or off, with the "PAGA"/"PAGM" options
// set from the route map's arrows and map flags), the title screen of a level (closed by A or
// Start, or after 5 s), update (vfunc14) and the track's drawing; then waits for the renderer.
void GameSession::runFrame() {  // differs: 14 instructions longer: the event tests and flag helpers lay out differently
    *(s32*)pad4 = 1;
    UiManager* ui = gUiManager;
    N64App* app = gGameContextPtr->unk48;
    GameSubContext* sub = &gGameContextPtr->unk54;
    unk34->func_800F40D4(0);
    while (sub->unk100 == 0 && *(s32*)pad4 != 0) {
        s32 event = -1;
        if (!app->updateFrame(this)) {
            break;
        }
        if (isRunning(sub)) {
            event = unk4C->processEvents();
        }
        if (event == 0) {
            sub->unkB4 = 0;
            *(s32*)pad4 = 0;
        } else if (event == 8) {
            *(s32*)pad4 = 0;
        } else if (event == 2) {
            GameSettings* settings = gGameSettings;
            unk4C->setMode(0);
            if (gGameSubContext->unkFC > 0) {
                if (unk90 == 0) {
                    if (canTogglePause(ui)) {
                        if (settings->unkA8 != 0 && gTutorial->showing != 0) {
                            ui->hideScreen();
                        }
                        unk28->setPaused(1);
                        ui->showScreen("PARG");
                        ui->unkB4 = 1;
                        unk90 = 3;
                        gMusicPlayer->setVolume(0);
                        gSoundFrontEnd->pause();
                        ObjectRecord_Props2* arrows =
                            (ObjectRecord_Props2*)gObjectNameTable->find("PAGA")->props;
                        if (gRouteMap->unk60 == 0) {
                            arrows->index = 1;
                        } else {
                            arrows->index = 0;
                        }
                        ObjectRecord_Props2* map = (ObjectRecord_Props2*)gObjectNameTable->find("PAGM")->props;
                        if (*(s32*)gRouteMap->pad64 != 0) {
                            map->index = 0;
                        } else {
                            map->index = 1;
                        }
                    }
                } else if (unk90 == 3) {
                    if (canTogglePause(ui)) {
                        if (ui->unk78 >= 4) {
                            unk28->setPaused(0);
                        }
                        ui->hideScreen();
                        ui->unkB4 = 0;
                        unk4C->setMode(1);
                        if (gPlayer != NULL) {
                            gPlayer->unpause();
                        }
                        unk60->selectDriver(0);
                        unk90 = 0;
                        gMusicPlayer->setVolume(gGameSettings->musicVolume);
                        gSoundFrontEnd->resume();
                        if (settings->unkA8 != 0 && gTutorial->showing != 0) {
                            ui->showScreen("TUDY");
                        }
                    }
                }
            }
        }
        if (!isRunning(sub)) {
            unk8C += gGameContextPtr->unk48->unk90;
            if (GameSession_IsAOrStartHeld() || unk8C >= 5000) {
                sub->unk5F4 = 0;
                func_800BFA74(0, 0);
                unk8C = 0;
            }
            if (GameSession_IsAOrStartHeld()) {
                gInputRouter->clearQueues();
            }
        }
        if (isRunning(sub)) {
            update();
        }
        if (isRunning(sub)) {
            unk18->drawWorld();
        }
    }
    unk18->device->waitIdle();
    sub->unk100 = 0;
}
#else
INCLUDE_ASM("src/seg2/game_session_frame", runFrame__11GameSession);
#endif

#ifdef NON_MATCHING
// Whether level `index` can be played: open and allowed at the difficulty, or every level is
// unlocked (GameSubContext::unk120, cheat 0x2A).
static inline s32 canPlayLevel(LevelTable* table, u8 index, GameSubContext* sub) {
    s32 r = FALSE;
    if ((table->isLevelOpen(index) && table->isAllowedAtDifficulty(index)) || sub->unk120 != 0) {
        r = TRUE;
    }
    return r;
}

// Steps a ObjectRecord_Props2's current option against `off`/`on`: 0 for `off`, 1 for `on`.
static inline const char* currentOption(ObjectRecord_Props2* props) {
    return props->options[props->index];
}

// vfunc14: one frame: the elapsed time (doubled by the rush cheat, halved by waking, at most 100
// ms; 40 ms in demos), the child game state, the UI's command (0x04..0x1F/0x39/0x4D: pick a level,
// 0x31..0x33: difficulty, 0x20/0x22: start a level, 0x21: leave the pause menu, 0x23: the title
// screen, 0x24/0x25: the map and arrow options, 0x36..0x6B: the Controller Pak menu, ...), then
// input, effects, UI, round clock (end of the round), objects, cameras, sound, collision and the
// demo.
void GameSession::update() {  // differs: 14 instructions longer; the switch is laid out differently
    char name[8];
    u32 dt = gGameContextPtr->unk48->unk90;
    GameSubContext* sub = gGameSubContext;

    if (gCheatCodes->rush) {
        dt *= 2;
    }
    if (gCheatCodes->waking) {
        dt = (s32)dt / 2;
        if (gGameState->isInGame()) {
        }
    }
    if (dt > 100) {
        dt = 100;
    }
    if (sub->unk168 != 0) {
        dt = 40;
    }
    if (sub->unk164 != 0) {
        dt = 40;
        unk6C->recordFrame();
    }
    if (gSessionRunner->child != NULL) {
        gSessionRunner->child->update(dt);
    }
    s32 pickLevel = 0;
    GameSettings* settings = gGameSettings;
    s32 resume = 0;
    u32 result = gUiManager->updateResult();
    switch (result) {
        case 0x36: case 0x37: case 0x3A: case 0x3B: case 0x3C: case 0x3D: case 0x43: case 0x44:
        case 0x45: case 0x4A: case 0x4E: case 0x51: case 0x52: case 0x53: case 0x54: case 0x55:
        case 0x56: case 0x57: case 0x58: case 0x59: case 0x5A: case 0x5B: case 0x5C: case 0x5D:
        case 0x5E: case 0x5F: case 0x60: case 0x61: case 0x62: case 0x63: case 0x64: case 0x65:
        case 0x66: case 0x67: case 0x68: case 0x69: case 0x6A: case 0x6B:
            sub->unkA0->handleResult(result);
            break;
        case 0x04: case 0x05: case 0x06: case 0x07: case 0x08: case 0x09: case 0x0A: case 0x0B:
        case 0x0C: case 0x0D: case 0x0E: case 0x0F: case 0x10: case 0x11: case 0x12: case 0x13:
        case 0x14: case 0x15: case 0x16: case 0x17: case 0x18: case 0x19: case 0x1A: case 0x1B:
        case 0x1C: case 0x1D: case 0x1E: case 0x1F: case 0x39: case 0x4D: {
            Name8_Copy(name, sub->unk17C);
            u32 index = gLevelTable->findIndex(name);
            s32 noPak = FALSE;
            if (result == 0x4D || result == 0x39) {
                noPak = TRUE;
            }
            if (noPak || gPakSaveMenu->touchPak()) {
                if (canPlayLevel(gLevelTable, index, gGameSubContext)) {
                    pickLevel = 1;
                    gSelectedLevel = index;
                    GameSubContext* s = gGameSubContext;
                    s->pad15C = s->countLevelFlags(gSelectedLevel);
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
            if (gUiManager->unkB4 == 0) {
                resume = 1;
                startLevel();
            } else {
                gUiManager->hideScreen();
                gUiManager->showScreen("PARG");
            }
            break;
        case 0x48: {
            UiManager* ui = gUiManager;
            if (gGameContextPtr->unk48->getControllerSystem()->count != 0) {
                if (!gPakSaveMenu->isPakReady()) {
                    ui->hideScreen();
                    ui->showScreen("NMC0");
                } else {
                    ui->hideScreen();
                    ui->showScreen("TOP");
                }
            }
            break;
        }
        case 0x46: {
            UiManager* ui = gUiManager;
            ui->hideScreen();
            if (!gPakSaveMenu->isPakReady()) {
                ui->showScreen("NMD0");
            } else {
                ui->showScreen("TOP");
            }
            break;
        }
        case 0x47: {
            UiManager* ui = gUiManager;
            ui->hideScreen();
            ui->showScreen("TOP");
            break;
        }
        case 0x24: {
            ObjectRecord_Props2* props = (ObjectRecord_Props2*)gObjectNameTable->find("PAGM")->props;
            RouteMap* map = gRouteMap;
            if (strcmp(currentOption(props), "Map: Off") == 0) {
                *(s32*)map->pad64 = 0;
            } else if (strcmp(currentOption(props), "Map: On") == 0) {
                *(s32*)map->pad64 = 1;
            }
            break;
        }
        case 0x25: {
            ObjectRecord_Props2* props = (ObjectRecord_Props2*)gObjectNameTable->find("PAGA")->props;
            if (strcmp(currentOption(props), "Arrows: Off") == 0) {
                gRouteMap->unk60 = 0;
            } else if (strcmp(currentOption(props), "Arrows: On") == 0) {
                gRouteMap->unk60 = 1;
            }
            break;
        }
        case 0x28: case 0x2C: case 0x2D: case 0x2E: case 0x49: {
            char* back = gUiManager->screen->unk150;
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
                if (gGameSubContext->unk18 != 0) {
                    sub->unk100 = done;
                    sub->setNextState(3);
                    s32 held = GameSession_IsAOrStartHeld();
                    go = held != 0;
                    gGeneralHeadlinesOnly = held;
                    gInputRouter->clearQueues();
                }
                if (go) {
                    Name8_Copy(name, sub->unk17C);
                    gSelectedLevel = gLevelTable->findIndex(name);
                    sub->unk17C[0] = '\0';
                    if (gSelectedLevel == 0) {
                        startLevel();
                        resume = 1;
                    } else {
                        sub->unk100 = done;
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
            resume = 1;
            gMusicPlayer->setVolume(gGameSettings->musicVolume);
            gMusicPlayer->play(SONG_FILL05, 0);
            sub->unk5F0 = 1;
            startLevel();
            break;
        case 0x30:
            sub->unk5F0 = 1;
            sub->unk128 = 0;
            gMusicPlayer->setVolume(gGameSettings->musicVolume);
            gMusicPlayer->play(SONG_FILL05, 0);
            sub->unk178 = 5;
            sub->finishLevel();
            break;
        case 0x21:
            if (gUiManager->unk78 >= 4) {
                unk28->setPaused(0);
            }
            gUiManager->hideScreen();
            gUiManager->unkB4 = 0;
            unk4C->setMode(1);
            if (gPlayer != NULL) {
                gPlayer->unpause();
            }
            unk60->selectDriver(0);
            unk90 = 0;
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
            sub->unk120 = 1;
            break;
    }
    if (sub->unk5C4 != 0) {
        resume = 1;
        sub->unk100 = 1;
        sub->setNextState(5);
        pickLevel = 1;
        sub->unk5C4 = 0;
        gSelectedLevel = 1;
        sub->unk168 = 1;
    }
    if (pickLevel == 1 && canPlayLevel(unk48, gSelectedLevel, sub)) {
        sub->unk100 = 1;
        sub->unk10C = 1;
        sub->unk108 = 0;
        sub->unkEC = gSelectedLevel;
        return;
    }
    if (resume == 1) {
        gUiManager->unk70 = 1;
        sub->unk10C = 0;
        sub->unk108 = 0;
        unk4C->setMode(1);
        unk60->selectDriver(0);
        unk90 = 0;
    }
    unk4C->update(dt);
    unk70->update((void*)dt);
    gUiManager->update(dt);
    if (sub->getState() == 1) {
        gPakSaveMenu->pollPak(dt);
    }
    unk28->updateFrameRate(dt);
    if (!unk28->isPaused()) {
        if (unk28->unk8 == 0) {
            unk28->update(dt);
            RoundClock* clock = unk28;
            s32 going = FALSE;
            if (clock->unk38 != 0 || clock->running != 0) {
                going = TRUE;
            }
            if (!going) {
                GameSubContext* s = gGameSubContext;
                s->finishLevel();
                if (s->unk168 != 0) {
                    s->setNextState(6);
                    s->unk5B0 = 1;
                    strcpy(s->unk1B0, "TITLES");
                } else if (s->levelIndex == 0) {
                    s->unk178 = 5;
                } else {
                    s32 met = FALSE;
                    if (s->levelIndex == 0x1B) {
                        met = gLevelTable->isGoalMet() != 0;
                    }
                    if (!met) {
                        s->unk178 = 2;
                    }
                }
            }
        }
        if (unk28->unk8 == 0) {
            unk34->update(dt);
        }
    }
    unk60->update(dt);
    unk34->updateBackdrop(dt);
    unk14->update(dt);
    if (!unk28->isPaused()) {
        u32 left = dt;
        if (unk28->unk8 == 0) {
            unk2C->update(dt);
            unk18->func_800CA3D8(dt);
        }
        while ((s32)left > 0) {
            if (left <= 100) {
                left = 0;
            } else {
                left -= 100;
            }
        }
    }
    if (sub->unk168 != 0 || sub->unk164 != 0) {
        if (unk6C != NULL) {
            unk6C->advance();
            if (unk6C->isFinished()) {
                sub->finishLevel();
            }
        }
    }
}
#else
INCLUDE_ASM("src/seg2/game_session_frame", update__11GameSession);
#endif

#if defined(VERSION_US)
INCLUDE_RODATA("src/seg2/game_session_frame", D_800B1930);
#endif

// Starts the current level: its name into GameSubContext::unk17C, then state 6 (with the
// level's name as the cinema to play) for a kind-7 level before GameSubContext::unk5B4 is set,
// else state 5 with a random track (0x26..0x30) of music.
#ifdef NON_MATCHING
void GameSession::startLevel() {  // differs: unverified
    char name[16];
    char levelName[8];
    char cinema[0x80];
    GameSubContext* sub = gGameSubContext;

    sub->unk100 = 1;
    gRoundClock->setPaused(1);
    LevelInfo* level = gLevelTable->levels[sub->levelIndex];
    Name8_ToBaseName(levelName, level->name);
    Name8_ToString(name, levelName);
    strcpy(sub->unk17C, name);
    if (sub->unk5B4 == 0 && level->kind == 7) {
        sub->setNextState(6);
        sub->unk5B0 = 5;
        strcpy(cinema, sub->unk17C);
        strcpy(sub->unk1B0, cinema);
    } else {
        sub->setNextState(5);
        gRandIndex = (gRandIndex + 1) & 0x3FF;
        sub->currentSong = (u16)(gRandTable[gRandIndex] % 11) + 0x26;
        gMusicPlayer->play(sub->currentSong, 0);
    }
    if (sub->levelIndex == 0) {
        gRouteMap->loadHouses();
    }
}
#else
INCLUDE_ASM("src/seg2/game_session_frame", startLevel__11GameSession);
#endif

void func_800BE8D8(void) {
    gGameSubContext->unk100 = 1;
}

void GameSession::run() {
    runFrame();
}

void GameSession::func_800BE914(s32 v) {
    unk88 = v;
}

s32 GameSession::getPauseMenuState() {
    return unk90;
}

GameSession* GameSession_Get(void) {
    return gGameSession;
}
