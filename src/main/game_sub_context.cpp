#include "common.h"
#include "types/round_clock.h"
#include "types/game.h"
#include "types/sound_front_end.h"
#include "types/gol_stream.h"
#include "src/main/music_player.h"
#include "src/seg2/message_dispatcher.h"
#include "src/seg2/level_table.h"
#include "src/seg2/game_settings.h"
#include "src/seg2/round_clock.h"
#include "src/seg2/ui_commands.h"
#include "src/seg2/headline_db.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/route_map.h"
#include "src/seg2/pak_save_menu.h"
#include "src/seg2/cheat_codes.h"
#include "src/seg2/player.h"
#include "ids/sounds.h"
#include "ids/levels.h"
#include "ids/tokens/obb.h"

GameSubContext* gGameSubContext = NULL;

static inline Player* player() {
    return gPlayer;
}

static inline MusicPlayer* musicPlayer() {
    return gMusicPlayer;
}

static inline RoundHud* roundHud() {
    return gRoundHud;
}

static inline LevelTable* levelTable() {
    return gLevelTable;
}

// The medal of a level: 0 none, 1 bronze, 2 silver, 3 gold.
static inline s32 medalOf(LevelRecord* rec) {
    return rec->bestGrade;
}

static inline s32 hitTimer(Player* p) {
    return p->stunTime;
}

GameSubContext::GameSubContext() {
    state = 7;
    nextState = 7;
    pakMenuAtBoot = 0;
    bootRepairTried = 0;
    autoRun = 0;
    autoRunLoop = 0;
    cinemaRun = 0;
    showAllObjects = 0;
    unlockTotal = 0;
    levelRecords = NULL;
    cheats = 0;
    pakSaveMenu = 0;
    headlineDb = 0;
    routeMap = 0;
    unkC4 = 0;
    unkD8 = 0;
    unkDC = 0;
    savedPowerUp = 0;
    levelIndex = 1;
    highScoreLevel = 1;
    nextLevelIndex = 1;
    currentSong = 0;
    subscribersGained = 0;
    timeLeft = 0;
    stateDone = 0;
    useFrontEnd = 1;
    allLevelsOpen = 0;
    useCharDefs = 0;
    tutorialPicked = 0;
    buttonLayout = 0;
    unk134 = 1;
    showFps = 1;
    unk13C = 0;
    unk154 = 1;
    stateAfterCinema = 1;
    lastHeadlinePage = -1;
    maxSubs = -1;
    gGameSubContext = this;
    maxHealth = 100;
    headlinePage = 0;
    unk160 = 0;
    frontEndScreen = 0;
    skipCinemas = 0;
    unk5B8 = 0;
    idleTimer = 0;
    unk5C0 = 0;
    demoRequested = 0;
    skipMovie = 0;
    clockPaused = 0;
    repeatHeadline = 0;
    controlsShown = 0;
    levelInfo = 0;
    cinemaRunIndex = 0;
    mapShowOthers = 0;
    mapShowServed = 0;
    unk5F8 = 0;
    startLives = 3;
    resetHealth();
    resetLives();
    mapAngle = 0;
    mapEye.clear();
    miniMapOffset.clear();
    strcpy(cinemaName, "TITLES");
    strcpy(levelSignName, "NULL");
    buildDate[0] = 0;
}

GameSubContext::~GameSubContext() {
    gGameSubContext = NULL;
}

void GameSubContext::resetProgress() {
    delete[] levelRecords;
    levelRecords = new LevelRecord[LEVEL_COUNT];
    u8 j = 0;
    while (1) {
        if (j >= LEVEL_COUNT)
            break;
        settings->goalMet[j] = 0;
        j++;
    }
    resetUnlockedLevels();
    updateUnlockedLevels();
    settings->roundSummary.clear();
    GameSettings* d = gGameSettings;
    d->setGirl(0);
    d->applyCharacterAnims();
    d->setDifficulty(0);
    d->setName("PLAYER");
    d->setCameraZoom(0, -1);
    d->turnSensitivity = 45;
    d->throwAngle = 50;
    gHeadlineDb->resetUsed();
}

void GameSubContext::init() {
    levelRecords = new LevelRecord[LEVEL_COUNT];
    noLevelPicked = 1;
    unk10C = 0;
    settings = new GameSettings();
    char* filename = "\\GameData\\nothing.txt";
    GolFile sp10;
    if (GolStream::findFile(filename) != IOERR_NOT_FOUND) {
        sp10.open(filename, OPEN_READ | OPEN_SEQUENTIAL | OPEN_80, 0x20);
        sp10.read(buildDate, 12);
        sp10.close();
        for (s32 i = 0; i < 12; i++) {
            if (buildDate[i] == 0)
                break;
            if (buildDate[i] == '/') {
                buildDate[i] = '-';
            }
        }
    }
    for (u8 j = 0; j < LEVEL_COUNT; j++) {
        levelUnlocked[j] = 0;
    }
    levelUnlocked[0] = 1;
    levelUnlocked[1] = 1;
    levelUnlocked[3] = 1;
}

void GameSubContext::createHelpers() {
    if (cheats == NULL) {
        cheats = new CheatCodes();
        cheats->init();
    }
    if (pakSaveMenu == NULL) {
        pakSaveMenu = new PakSaveMenu();
        pakSaveMenu->init();
    }
    DirectoryStack* tmp = new DirectoryStack();
    tmp->set("GAMEDATA");
    if (headlineDb == NULL) {
        headlineDb = new HeadlineDb();
        headlineDb->load();
    }
    tmp->clear();
    delete tmp;
    if (routeMap == NULL) {
        routeMap = new RouteMap();
        routeMap->init();
    }
}

u32 GameSubContext::getScoreTotal() {
    LevelTable* tbl = levelTable();
    u32 acc = 0;
    u32 i = 0;
    while (1) {
        if (i >= LEVEL_COUNT)
            break;
        LevelInfo* entry = tbl->levels[i];
        s32 a = levelRecords[i].getSubscriberCount();
        if (a == 0 && levelUnlocked[(u8)i] != 0) {
            a = entry->startSubscribers;
        }
        if (i == 0)
            a = 0;
        acc += a;
        s32 vv = medalOf(&levelRecords[i]);
        if (vv != 1) {
            if (vv >= 2) {
                if (vv != 2) {
                    if (vv == 3) {
                        acc += 3;
                        goto count_done;
                    }
                } else {
                    acc += 2;
                    goto count_done;
                }
            }
        } else {
            acc += 1;
        count_done:;
        }
        i++;
    }
    return acc;
}

void GameSubContext::takeDamage(s32 arg1) {
    s32 skip = 0;
    if (player()->isMonster() != 0 || gCheatCodes->invinc != 0) {
        skip = 1;
    }
    if (skip == 0 && hitTimer(player()) == 0) {
        s32 cap = maxHealth;
        if (cap < 0) {
            cap += 3;
        }
        if ((cap >> 2) >= health) {
            musicPlayer()->setTempoFlag(TEMPO_8);
        }
        if (health > 0) {
            health = health - arg1;
            if (health <= 0) {
                health = 0;
                killPlayer();
            }
            roundHud()->setBar(health, maxHealth, "IHLT");
        }
    }
}

void GameSubContext::updateUnlockedLevels() {
    s32 s5 = gGameSubContext->allLevelsOpen;
    LevelTable* tbl = gLevelTable;
    unlockTotal = 0;
    u8 i = 0;
    while (1) {
        if (i >= LEVEL_COUNT)
            break;
        LevelInfo* entry = tbl->levels[i];
        s32 count = 0;
        s32 newState = 1;
        switch (entry->kind) {
            default: {
                s32 vv = levelRecords[i].bestGrade;
                if (vv != 1) {
                    if (vv >= 2) {
                        if (vv != 2) {
                            if (vv == 3) {
                                goto set_count_3;
                            }
                        } else {
                            count = 2;
                            goto count_matched;
                        }
                    }
                } else {
                    count = 1;
                    goto count_matched;
                }
                goto count_unmatched;
            set_count_3:
                count = 3;
            count_matched:
            count_unmatched:
                if (i == 0) {
                    newState = 1;
                } else {
                    u8 prev = i - 1;
                    u8 bits = levelRecords[prev].coins;
                    s32 pop = 0;
                    s32 k = 0;
                    do {
                        if ((bits >> k) & 1)
                            pop++;
                        k++;
                    } while ((u8)k < 8);
                    if ((pop << 24) > 0x02000000) {
                        newState = 1;
                    } else {
                        newState = 0;
                    }
                }
                break;
            }
            case 0:
            case 7:
                if (i == 1 && levelRecords[1].getSubscriberCount() == 0) {
                    count = entry->startSubscribers;
                } else if (i == 3 && levelRecords[3].getSubscriberCount() == 0) {
                    count = entry->startSubscribers;
                } else {
                    count = levelRecords[i].countSubscribers();
                }
                if (count == 0) {
                    if (!(unlockTotal < entry->getUnlockScore() && !s5)) {
                        count = entry->startSubscribers;
                    } else {
                        newState = 0;
                    }
                }
                break;
        }
        if (levelUnlocked[i] != 0)
            newState = 1;
        if (s5 != 0)
            newState = 1;
        levelUnlocked[i] = newState;
        unlockTotal += count;
        i++;
    }
}

void GameSubContext::destroy() {
    delete[] levelRecords;
    cheats->release();
    delete cheats;
    pakSaveMenu->shutdown();
    delete pakSaveMenu;
    headlineDb->freeLists();
    delete headlineDb;
    delete settings;
    routeMap->release();
    delete routeMap;
}

u8 GameSubContext::countCoins(u8 idx) {
    u8 bits = levelRecords[idx].coins;
    u8 count = 0;
    for (u8 i = 0; i < 8; i++) {
        if ((bits >> i) & 1) {
            count++;
        }
    }
    return count;
}

void GameSubContext::setHeadlinePage(s32 val) {
    headlinePage = val;
}

void GameSubContext::addHealth(s32 delta) {
    s32 cap = maxHealth;
    health = health + delta;
    if (cap < 0) {
        cap += 3;
    }
    if (health > (cap >> 2)) {
        gMusicPlayer->clearTempoFlag(TEMPO_8);
    }
    if (health > maxHealth) {
        health = maxHealth;
    }
    gRoundHud->setBar(health, maxHealth, "IHLT");
}

void GameSubContext::resetHealth() {
    health = maxHealth;
}

void GameSubContext::resetLives() {
    lives = startLives;
}

void GameSubContext::addLife() {
    lives = lives + 1;
}

void GameSubContext::addLives(s32 delta) {
    lives = lives + delta;
}

void GameSubContext::killPlayer() {
    Player* obj = gPlayer;
    obj->playSound(S_DIE);
    obj->crash(obj);
    DispatchMessage p(obj, obj, OBB_EV_Slam);
    MessageDispatcher* arg1 = gMessageDispatcher;
    arg1->send(p, 1);
    if (deathEndsLevel != 0) {
        gRoundClock->endRound();
    }
}

s32 GameSubContext::isCoinFoundAt(s8 bit, s8 idx) {
    return levelRecords[idx].coins & (1 << bit);
}

s32 GameSubContext::isCoinFound(s8 bit) {
    return levelRecords[levelIndex].coins & (1 << bit);
}

void GameSubContext::setCoinFound(s8 bit) {
    if (playingDemo == 0 || recordingDemo == 0) {
        levelRecords[levelIndex].coins |= (1 << bit);
    }
}

void GameSubContext::startAutoRun() {
    autoRun = 1;
    setShowAllObjects();
}

void GameSubContext::startAutoRunLoop() {
    autoRunLoop = 1;
    autoRun = 1;
    setShowAllObjects();
}

void GameSubContext::endAutoRunPass() {
    autoRun = autoRunLoop;
}

void GameSubContext::setShowAllObjects() {
    showAllObjects = 1;
}

void GameSubContext::setNextState(s32 val) {
    nextState = val;
}

s32 GameSubContext::getState() {
    return state;
}

s32 GameSubContext::getNextState() {
    return nextState;
}

void GameSubContext::advanceState() {
    s32 tmp = nextState;
    nextState = 0;
    state = tmp;
}

void GameSubContext::finishLevel() {
    if (levelIndex == LEVEL_COUNT - 1 && gLevelTable->isGoalMet() != 0 && skipCinemas == 0) {
        nextState = 6;
        stateAfterCinema = 1;
        const char* name = "GAMEEND";
        strcpy(cinemaName, name);
        frontEndScreen = 4;
    } else {
        nextState = 1;
    }
    stateDone = 1;
}

void GameSubContext::resetUnlockedLevels() {
    s8 i;
    for (i = 0; i < LEVEL_COUNT; i++) {
        levelUnlocked[i] = 0;
    }
    levelUnlocked[0] = 1;
    levelUnlocked[1] = 1;
    levelUnlocked[3] = 1;
}
