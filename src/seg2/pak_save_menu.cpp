#include "common.h"
#include "types/game.h"
#include "types/app.h"
#include "types/pak_manager.h"
#include "types/game_pak_manager.h"
#include "types/game_save_file.h"
#include "types/ui_manager.h"
#include "types/object_name_table.h"
#include "types/input_router.h"
#include "src/main/pak_note_name.h"
#include "src/main/game_context.h"
#include "src/seg2/object_name_table.h"
#include "src/seg2/game_settings.h"
#include "src/seg2/input_router.h"
#include "src/seg2/ui_commands.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/pak_save_menu.h"
#include "src/seg2/cheat_codes.h"
#include "src/seg2/level_table.h"
#include "src/seg2/player.h"
#include "types/route.h"
#include "ids/levels.h"
#include "types/gol_stream.h"
#define SAVE_FILE "PBOY.1"
#define SAVE_SIZE 0xC00

// Milliseconds since the last poll.
s32 sPakPollTime = 0;

// An unused "NULL" of a header's inline function.
static inline const char* nullName() {
    return "NULL";
}

static inline UiManager* uiManager() {
    return gUiManager;
}

// The device on port i.
static inline ControllerDevice* deviceAt(N64ControllerSystem* sys, s32 i) {
    return sys->entries[i];
}

PakSaveMenu::PakSaveMenu() {
    gPakSaveMenu = this;
}

PakSaveMenu::~PakSaveMenu() {
    gPakSaveMenu = NULL;
}

void PakSaveMenu::setReturnScreen(const char* name) {
    strcpy(screen, name);
}

void PakSaveMenu::init() {
    paks = new GamePakManager;
    screen[0] = '\0';
#if defined(VERSION_PAL)
    paks->attach(gGameContextPtr->app->getControllerSystem(), 0x3544, 0x4E595050); // "NYPP"
#else
    paks->attach(gGameContextPtr->app->getControllerSystem(), 0x3544, 0x4E595045); // "NYPE"
#endif
    quitAfterSave = 0;
    mode = 0;
    lastStatus = 0;
    busy = 0;
    newPakDetected = 0;
    pakDamaged = 0;
}

void PakSaveMenu::shutdown() {
    paks->detachAll();
    delete paks;
}

void PakSaveMenu::ackPakChange() {
    if (newPakDetected != 0) {
        getPak()->clearFlag();
        newPakDetected = 0;
    }
}

void PakSaveMenu::notePakChange(s32 a) {
    if (a != 0 && !gInputRouter->hasRumblePak()) {
        newPakDetected = 1;
        return;
    }
    newPakDetected = 0;
}

// Deletes the save file and saves again, after "Overwrite existing file?" (modes 4 and 5).
void PakSaveMenu::overwriteSave() {
    GameSaveFile file;
    UiManager* ui = uiManager();
    PakFileSystem* pak = getPak();
    if (mode == 4) {
        if (pak->deleteFile(SAVE_FILE)) {
            ui->hideScreen();
            ui->showScreenById(0x37);
            return;
        } else {
            startSave();
        }
    } else if (mode == 5) {
        if (pak->deleteFile(SAVE_FILE)) {
            ui->hideScreen();
            ui->showScreenById(0x2B);
            return;
        } else {
            saveGame();
        }
    }
}

// Handles a screen's result code; nonzero leaves the menu.
s32 PakSaveMenu::handleResult(s32 result) {
    UiManager* ui = gUiManager;
    GameSubContext* sub = gGameSubContext;
    PakFileSystem* pak = getPak();
    switch (result) {
#if defined(VERSION_PAL)
        case 0x6E:
        case 0x6F:
            if (!gPakSaveMenu->isPakReady()) {
                ui->insertPakShown = 1;
            }
            break;
#endif
        case 0x56: {
            s32 ready = FALSE;
            if (!isPakDamaged()) {
                if (!isPakFull()) {
                    ready = isPakReady() != 0;
                }
            }
            if (!ready) {
                ui->hideScreen();
                ui->showScreenById(9);
                break;
            }
            ui->hideScreen();
            ui->showScreenById(0xB);
            break;
        }
        case 0x6D:
            busy = 0;
            break;
        case 0x6B:
            busy = 0;
            sub->resetProgress();
            ui->hideScreen();
            ui->showScreenById(0xB);
            break;
        case 0x5C:
        case 0x66:
        case 0x67:
        case 0x68:
        case 0x69:
        case 0x6A:
            busy = 0;
            ui->hideScreen();
            ui->showScreenById(0xD);
            break;
        case 0x63:
            mode = 4;
            repairPak();
            break;
        case 0x64:
            startSave();
            break;
        case 0x5E:
            if (gGameSubContext->pakMenuAtBoot != 0) {
                mode = 1;
                ui->hideScreen();
                ui->showScreenById(6);
                break;
            }
            checkPakForLoad();
            break;
        case 0x62:
            saveGame();
            break;
        case 0x61:
            mode = 5;
            repairPak();
            break;
        case 0x5D:
            mode = 3;
            repairPak();
            break;
        case 0x59:
            if (gGameSubContext->pakMenuAtBoot != 0) {
                mode = 1;
                ui->hideScreen();
                ui->showScreenById(6);
                break;
            }
            checkPakForLoad();
            break;
        case 0x58:
            mode = 2;
            repairPak();
            break;
        case 0x4E:
            if (mode == 1) {
                ui->hideScreen();
                checkPakForMenu();
                break;
            } else if (mode == 4) {
                startSave();
                newPakDetected = pak->getFlag();
                pak->clearFlag();
            } else if (mode == 5) {
                saveGame();
                break;
            } else {
                busy = 0;
                gUiManager->result = 0x4D;
            }
            break;
        case 0x53:
        case 0x57:
            busy = 0;
            ui->hideScreen();
            ui->showScreenById(0xB);
            break;
        case 0x55:
            mode = 1;
            ui->hideScreen();
            ui->showScreenById(6);
            break;
        case 0x54:
            if (gGameSubContext->pakMenuAtBoot != 0) {
                mode = 1;
                ui->hideScreen();
                ui->showScreenById(6);
            } else {
                ui->hideScreen();
                checkPakForMenu();
            }
            break;
        case 0x52:
            mode = 1;
            repairPak();
            break;
        case 0x4A:
            ui->hideScreen();
            ui->showScreenById(0x25);
            break;
        case 0x43:
            mode = 5;
            overwriteSave();
            break;
        case 0x65:
            mode = 4;
            overwriteSave();
            break;
        case 0x36:
            newPakDetected = pak->getFlag();
            pak->clearFlag();
            mode = 2;
            setReturnScreen("MCLG");
            checkPakForLoad();
            break;
        case 0x37:
            newPakDetected = pak->getFlag();
            pak->clearFlag();
            mode = 3;
            setReturnScreen("M2LG");
            checkPakForLoad();
            break;
        case 0x5A:
            mode = 2;
            gUiManager->hideScreen();
            gUiManager->showScreenById(0x16);
            break;
        case 0x5B:
            busy = 0;
            mode = 2;
            gUiManager->hideScreen();
            gUiManager->showScreen(screen);
            break;
        case 0x5F:
            mode = 3;
            gUiManager->hideScreen();
            gUiManager->showScreenById(0x16);
            break;
        case 0x60:
            busy = 0;
            mode = 3;
            gUiManager->hideScreen();
            gUiManager->showScreen(screen);
            break;
        case 0x3A:
            busy = 0;
            gUiManager->result = 0x35;
            break;
        case 0x3B:
            touchPak();
            break;
        case 0x3E:
            return 1;
        case 0x45:
            ui->hideScreen();
            busy = 0;
            if (quitAfterSave != 0) {
                sub->resetProgress();
                ui->showScreenById(0xB);
                quitAfterSave = 0;
                break;
            }
            ui->showScreenById(0xD);
            break;
        case 0x44:
            quitAfterSave = 1;
            mode = 5;
            ui->hideScreen();
            ui->showScreen("SGF0");
            break;
        case 0x3D:
            ui->hideScreen();
            ui->showScreenById(0xD);
            break;
        case 0x3C:
            setReturnScreen("M2LG");
            ui->hideScreen();
            mode = 4;
            ui->showScreen("SGF0");
            break;
        case 0x4B:
        case 0x4C:
            gUiManager->hideScreen();
            gUiManager->showScreen(screen);
            break;
    }
    return 0;
}

// Whether the first controller's pak is present and its file system is usable.
s32 PakSaveMenu::isPakReady() {
    PakFileSystem* pak = getPak();
    N64ControllerSystem* sys = gGameContextPtr->app->getControllerSystem();
    rereadPak();
    ControllerDevice* dev = deviceAt(sys, 0);
    if (dev == NULL) {
        return FALSE;
    }
    if (!dev->motorInit()) {
        return FALSE;
    }
    return pak->isInactive();
}

// Whether a pak that can be read has no save file ("NO VALID PAPERBOY FILE EXISTS").
s32 PakSaveMenu::isSaveMissing() {
    s32 files = 0;
    if (isPakReady()) {
        PakFileSystem* pak = getPak();
        s32 err = pak->getFileCounts(&files, NULL);
        if (files == 0) {
            if (err == 0) {
                return TRUE;
            }
        } else if (err == 0) {
            err = pak->findFile(SAVE_FILE);
            if (err != 0) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

// Whether the pak is too full for the save file (fewer than 12 free pages, or 16 files).
s32 PakSaveMenu::isPakFull() {
    FileInfo info;
    s32 files = 0;
    PakFileSystem* pak = getPak();
    if (!pak->findFile(SAVE_FILE)) {
        return FALSE;
    }
    s32 err = pak->getFileCounts(&files, NULL);
    u32 pages = 123;
    if (err == 0) {
        for (u32 i = 0; i < 16; i++) {
            if (pak->getFileInfo(i, &info) == 0) {
                pages -= (u32)info.fileSize >> 8;
            }
        }
        if ((u32)files >= 16) {
            return TRUE;
        }
    }
    return pages < 12;
}

// Whether the pak is damaged (status 10, PFS_ERR_ID_FATAL); kept in pakDamaged.
s32 PakSaveMenu::isPakDamaged() {
    s32 buf[2];
    PakFileSystem* pak = getPak();
    u8 port = getPort();
    pak->getFreeBlocks(buf);
    s32 state = pak->getState();
    s32 status = paks->getSystem()->tryInitAccessory(pak->getPfs(), port);
    if ((state == IOERR_NEW_PAK && pakDamaged == 0) || (pakDamaged != 0 && status != 10 && status != 1)) {
        pakDamaged = 0;
        notePakChange(TRUE);
    }
    if (status == 10) {
        pakDamaged = 1;
        return 1;
    } else if (status != 1) {
        pakDamaged = 0;
    }
    return 0;
}

// Repairs the pak, then shows the mode's "Repair successful" or "Repair attempt failed" screen.
void PakSaveMenu::repairPak() {
    UiManager* ui = uiManager();
    s32 ok = getPak()->repair();
    if (ok == 0) {
        busy = 0;
        pakDamaged = 0;
    }
    if (mode == 1) {
        if (gGameSubContext->pakMenuAtBoot != 0) {
            gGameSubContext->bootRepairTried = mode;
        }
        if (ok == 0) {
            ui->hideScreen();
            ui->showScreenById(8);
        } else {
            ui->hideScreen();
            ui->showScreenById(5);
        }
    } else if (mode == 2) {
        if (ok == 0) {
            ui->hideScreen();
            ui->showScreenById(0x17);
        } else {
            ui->hideScreen();
            ui->showScreenById(0x14);
        }
    } else if (mode == 3) {
        if (ok == 0) {
            ui->hideScreen();
            ui->showScreenById(0x21);
        } else {
            ui->hideScreen();
            ui->showScreenById(0x1E);
        }
    } else if (mode == 5) {
        if (ok == 0) {
            ui->hideScreen();
            ui->showScreenById(0x26);
        } else {
            ui->hideScreen();
            ui->showScreenById(0x27);
        }
    } else if (mode == 4) {
        if (ok == 0) {
            ui->hideScreen();
            ui->showScreenById(0x34);
        } else {
            ui->hideScreen();
            ui->showScreenById(0x35);
        }
    }
}

// Loads the game from the pak and goes to the level select ("LV1").
void PakSaveMenu::loadGame() {
    GameSaveFile file;
    UiManager* ui = uiManager();
    s32 err = file.openOnPak(getPak(), SAVE_FILE, 2, 0, SAVE_SIZE);
    s32 loadMode = 2;
    if (!readSave(&err)) {
        err = 1;
    }
    if (err == 0) {
        GameSubContext* sub = gGameSubContext;
        sub->resetProgress();
        applySaveImage();
        busy = 0;
        ui->hideScreen();
        gGameSettings->hintsOn = 0;
        gGameSettings->loadedFromPak = 1;
        gGameSettings->applyCharacterAnims();
        ui->showScreen("LV1");
        ui->moveFocus((UiElement*)gObjectNameTable->find(sub->levelSignName));
        err = file.close();
    } else if (mode == loadMode) {
        ui->hideScreen();
        ui->showScreenById(0x15);
    } else if (mode == 3) {
        ui->hideScreen();
        ui->showScreenById(0x1F);
    } else {
        ui->hideScreen();
        ui->showScreen("LGF1");
    }
}

// Saves the game to the pak (mode 5).
void PakSaveMenu::saveGame() {
    GameSaveFile file;
    UiManager* ui = gUiManager;
    PakFileSystem* pak = getPak();
    if (isPakDamaged()) {
        ui->hideScreen();
        ui->showScreenById(0x2D);
    } else if (isPakFull()) {
        ui->hideScreen();
        ui->showScreenById(0x2C);
    } else if (!isPakReady()) {
        busy = 0;
        newPakDetected = 0;
        ui->hideScreen();
        ui->showScreenById(0x29);
    } else if (!pak->findFile(SAVE_FILE)) {
        ui->hideScreen();
        ui->showScreenById(0x2A);
    } else {
        if (file.openOnPak(pak, SAVE_FILE, 1, 0, SAVE_SIZE) == 0) {
            buildSaveImage();
            if (file.writeAt(0, save, SAVE_SIZE) == 0) {
                busy = 0;
                ui->hideScreen();
                ui->showScreenById(0x28);
            } else {
                ui->hideScreen();
                ui->showScreenById(0x2B);
            }
        } else {
            ui->hideScreen();
            ui->showScreenById(0x2B);
        }
        file.close();
    }
}

// Saves the game to the pak (mode 4).
void PakSaveMenu::startSave() {
    GameSaveFile file;
    mode = 4;
    UiManager* ui = gUiManager;
    PakFileSystem* pak = getPak();
    s32 writeMode = 1;
    busy = writeMode;
    if (isPakDamaged()) {
        ui->hideScreen();
        ui->showScreenById(0x30);
        rereadPakStatus();
    } else if (isPakFull()) {
        ui->hideScreen();
        ui->showScreenById(0x33);
    } else if (!isPakReady()) {
        busy = 0;
        newPakDetected = 0;
        ui->hideScreen();
        ui->showScreenById(0x32);
    } else if (!pak->findFile(SAVE_FILE)) {
        ui->hideScreen();
        ui->showScreenById(0x2E);
    } else {
        if (file.openOnPak(pak, SAVE_FILE, writeMode, 0, SAVE_SIZE) == 0) {
            buildSaveImage();
            if (file.writeAt(0, save, SAVE_SIZE) == 0) {
                busy = 0;
                ui->hideScreen();
                ui->showScreenById(0x38);
            } else {
                ui->hideScreen();
                ui->showScreenById(0x37);
            }
        } else {
            ui->hideScreen();
            ui->showScreenById(0x37);
        }
        file.close();
    }
    rereadPakStatus();
}

static inline LevelInfo* levelAt(LevelTable* table, s32 i) {
    return table->levels[i];
}

static inline PakSaveMenu_SaveScore* scoreAt(PakSaveMenu_Save* save, u32 i, s32 k) {
    return &save->scores[i][k];
}

// Builds the save image in `save`: the options, the entered cheats, each level's progress and its
// high scores, whose names are pooled in `names` (ten at most), then the magic 12345.
void PakSaveMenu::buildSaveImage() {
    GameSubContext* sub;
    GameSettings* settings = gGameSettings;
    PakSaveMenu_Save image;
    u32 i;
    s32 n;

    strcpy(image.name, "Paperboy");
    sub = gGameSubContext;
    strcpy(image.name, settings->name);
    image.musicVolume = settings->musicVolume;
    image.cameraZoom = settings->getCameraZoom(-1);
    image.sfxVolume = settings->sfxVolume;
    s32 difficulty = settings->difficulty;
    image.difficulty = difficulty;
    s32 unk8 = settings->unk8;
    image.unk18 = unk8;
    s32 girl = settings->girl;
    image.girl = girl;
    strcpy(image.screen, sub->levelSignName);

    CheatCodes* cheats = gCheatCodes;
    u32 count = cheats->count;
    image.cheatCount = count;
    for (i = 0; i < count; i++) {
        CheatEntry* e = cheats->getEntry(i);
        CheatCodes_Cheat* cheat = cheats->getCheat(e->index);
        image.cheats[i].enabled = e->enabled;
        image.cheats[i].unk8 = e->unk4;
        image.cheats[i].index = e->index;
        strcpy(image.cheats[i].name, cheat->name);
    }

    s32 routes = 0;
    s32 bonuses = 0;
    for (i = 0; i < LEVEL_COUNT; i++) {
        LevelInfo* level = levelAt(gLevelTable, i);
        if (level->kind == 0) {
            LevelRecord* rec = &gGameSubContext->levelRecords[i];
            LevelSlotFlags_Slot* slots = rec->slots.slots;
            PakSaveMenu_SaveRoute* route = &image.routes[routes];
            route->saved = rec->slots.saved;
            for (u32 j = 0; j < 32; j++) {
                PakSaveMenu_SaveSlot* to = &route->slots[j];
                to->subscribed = slots[j].subscribed;
                to->used = slots[j].used;
            }
            routes++;
        } else {
            LevelRecord* rec = &sub->levelRecords[i];
            PakSaveMenu_SaveBonus* bonus = &image.bonuses[bonuses];
            bonus->saved = rec->slots.saved;
            bonus->grade1 = level->grade1;
            bonus->grade2 = level->grade2;
            bonus->grade3 = level->grade3;
            bonuses++;
        }
    }

    char names[SAVE_NAME_COUNT][SAVE_NAME_LENGTH];
    char name[16];
    for (i = 0; i < SAVE_NAME_COUNT; i++) {
        names[i][0] = '\0';
    }
    i = 0;
    LevelRecord* records = sub->levelRecords;
    for (; i < LEVEL_COUNT; i++) {
        LevelRecord* rec = &records[i];
        for (s32 k = 0; k < 5; k++) {
            strcpy(name, rec->entries[(u8)k].name);
            s32 found = FALSE;
            n = 0;
            while (!found) {
                if (n >= SAVE_NAME_COUNT) {
                    break;
                }
                if (strcmp(names[n], name) == 0) {
                    found = TRUE;
                }
                n++;
            }
            for (n = 0; !found && n < SAVE_NAME_COUNT; n++) {
                if (names[n][0] == '\0') {
                    strcpy(names[n], name);
                    found = TRUE;
                }
            }
        }
    }
    for (i = 0; i < SAVE_NAME_COUNT; i++) {
        char* to = image.names[i];
        strcpy(to, names[i]);
    }
    for (i = 0; i < LEVEL_COUNT; i++) {
        for (s32 k = 0; k < 5; k++) {
            PakSaveMenu_SaveScore* score = scoreAt(&image, i, k);
            score->score = records->entries[(u8)k].score;
            strcpy(name, records->entries[(u8)k].name);
            s32 found = FALSE;
            n = 0;
            s8 index = -1;
            while (!found) {
                if (n >= SAVE_NAME_COUNT) {
                    break;
                }
                if (strcmp(names[n], name) == 0) {
                    found = TRUE;
                    index = n;
                }
                n++;
            }
            score->name = index;
        }
        records++;
    }

    RoundSummary* summary = &settings->roundSummary;
    image.summaryKind = summary->kind;
    image.summaryLevel = summary->level;
    image.summaryBestGrade = summary->bestGrade;
    image.summaryNewBest = summary->newBest;
    image.summaryFirstCoin = summary->firstCoin;
    image.summarySecondCoin = summary->secondCoin;
    image.summaryDeliveryPct = summary->deliveryPct;
    s32 unk130 = sub->buttonLayout;
    image.buttonLayout = unk130;
    image.throwAngle = settings->getThrowAngle();
    image.turnSensitivity = settings->turnSensitivity;
    u32 m;
    for (m = 0; m < LEVEL_COUNT; m++) {
        u32 value = settings->goalMet[(u8)m];
        image.goalMet[m] = value;
    }
    for (m = 0; m < LEVEL_COUNT; m++) {
        u32 value = sub->levelUnlocked[(u8)m];
        image.levelUnlocked[m] = value;
    }
    m = 0;
    do {
        image.records[m].coins = sub->levelRecords[m].coins;
        image.records[m].bestGrade = sub->levelRecords[m].bestGrade;
        m++;
    } while (m < LEVEL_COUNT);
    image.unlockTotal = sub->unlockTotal;
    image.magic = 12345;
    memset(save, 0, SAVE_SIZE);
    memcpy(save, &image, sizeof(image));
}

static inline void setEntryName(LevelRecord* rec, s32 i, const char* name) {
    strcpy(rec->entries[(u8)i].name, name);
}

// Applies the save image in `save`: the reverse of buildSaveImage (the cheats are entered again
// and their functions called, the route map is marked for redrawing).
void PakSaveMenu::applySaveImage() {
    PakSaveMenu_Save image;
    GameSubContext* sub = gGameSubContext;
    s32 i;

    memcpy(&image, save, sizeof(image));
    i = 0;
    GameSettings* settings = gGameSettings;
    settings->setMusicVolume(image.musicVolume);
    settings->setCameraZoom(image.cameraZoom, -1);
    settings->setSfxVolume(image.sfxVolume);
    settings->setDifficulty(image.difficulty);
    settings->unk8 = image.unk18;
    settings->setGirl(image.girl);
    settings->setName(image.name);
    strcpy(sub->levelSignName, image.screen);

    CheatCodes* cheats = gCheatCodes;
    cheats->resetCheats();
    for (; i < image.cheatCount; i++) {
        cheats->enterCheat(image.cheats[i].name, NULL);
        CheatEntry* e = cheats->getEntry(i);
        e->enabled = image.cheats[i].enabled;
        void (*apply)(s32 on) = cheats->cheatAt(e->index)->apply;
        if (apply != NULL) {
            apply(e->enabled);
        }
    }
    cheats->count = image.cheatCount;
    cheats->showCodes();

    LevelTable* levels = gLevelTable;
    GameSubContext* ctx = gGameSubContext;
    Route* houses = gRoute;
    s32 routes = 0;
    s32 bonuses = 0;
    for (i = 0; i < LEVEL_COUNT; i++) {
        LevelInfo* level = levelAt(levels, i);
        if (level->kind == 0) {
            LevelRecord* rec = &ctx->levelRecords[i];
            PakSaveMenu_SaveRoute* route = &image.routes[routes];
            LevelSlotFlags_Slot* slots = rec->slots.slots;
            if (route->saved != 0) {
                rec->slots.saved = 1;
            }
            for (u32 j = 0; j < 32; j++) {
                PakSaveMenu_SaveSlot* from = &route->slots[j];
                slots[j].subscribed = from->subscribed;
                slots[j].used = from->used;
            }
            routes++;
        } else {
            PakSaveMenu_SaveBonus* bonus = &image.bonuses[bonuses];
            LevelRecord* rec = &sub->levelRecords[i];
            if (bonus->saved != 0) {
                rec->slots.saved = 1;
            }
            level->grade1 = bonus->grade1;
            level->grade2 = bonus->grade2;
            level->grade3 = bonus->grade3;
            bonuses++;
        }
        houses->dirty = 1;
    }

    char names[SAVE_NAME_COUNT][SAVE_NAME_LENGTH];
    for (i = 0; i < SAVE_NAME_COUNT; i++) {
        char* name = image.names[i];
        strcpy(names[i], name);
    }
    LevelRecord* records = sub->levelRecords;
    for (i = 0; i < LEVEL_COUNT; i++) {
        PakSaveMenu_SaveScore* row = image.scores[i];
        LevelRecord* rec = &records[i];
        for (s32 k = 0; k < 5; k++) {
            PakSaveMenu_SaveScore* score = &row[k];
            rec->entries[(u8)k].score = score->score;
            setEntryName(rec, k, names[(u8)score->name]);
        }
    }

    RoundSummary* summary = &settings->roundSummary;
    summary->kind = image.summaryKind;
    summary->level = image.summaryLevel;
    summary->bestGrade = image.summaryBestGrade;
    summary->newBest = image.summaryNewBest;
    summary->firstCoin = image.summaryFirstCoin;
    summary->secondCoin = image.summarySecondCoin;
    summary->deliveryPct = image.summaryDeliveryPct;
    settings->throwAngle = image.throwAngle;
    settings->turnSensitivity = image.turnSensitivity;
    u8 n;
    for (n = 0; n < LEVEL_COUNT; n++) {
        u32 value = image.goalMet[n];
        settings->goalMet[n] = value;
    }
    for (n = 0; n < LEVEL_COUNT; n++) {
        u32 value = image.levelUnlocked[n];
        sub->levelUnlocked[n] = value;
    }
    n = 0;
    do {
        sub->levelRecords[n].coins = image.records[n].coins;
        sub->levelRecords[n].bestGrade = image.records[n].bestGrade;
        n++;
    } while (n < LEVEL_COUNT);
    sub->unlockTotal = image.unlockTotal;
    sub->buttonLayout = image.buttonLayout;
}

// Gets the pak and returns. The code behind the return never runs: the ROM keeps only its FileInfo on the stack and the
// screen name "SGB4"; the rest here is a guess of the right size.
s32 PakSaveMenu::touchPak() {
    FileInfo info;
    getPak();
    return 1;

    for (u32 i = 0; i < 16; i++) {
        if (getPak()->getFileInfo(i, &info) == 0) {
            if (getPak()->deleteFileInfo(&info) != 0) {
                gUiManager->hideScreen();
                gUiManager->showScreen(screen);
                return 0;
            }
        }
    }
    busy = 0;
    gUiManager->hideScreen();
    gUiManager->showScreen("SGB4");
    return 1;
}

// Checks the pak before the save/load menu (mode 1).
void PakSaveMenu::checkPakForMenu() {
    mode = 1;
    gGameContextPtr->app->getControllerSystem();
    UiManager* ui = gUiManager;
    busy = 1;
    if (isPakDamaged()) {
        ui->showScreenById(1);
    } else if (isPakFull()) {
        ui->showScreenById(4);
    } else if (isPakReady()) {
        busy = 0;
        ui->showScreenById(0xB);
    } else {
        newPakDetected = 0;
        ui->showScreenById(3);
    }
    rereadPakStatus();
}

// Checks the pak before loading (modes 2 and 3).
void PakSaveMenu::checkPakForLoad() {
    busy = 1;
    UiManager* ui = gUiManager;
    if (mode == 2) {
        if (isPakDamaged()) {
            ui->hideScreen();
            ui->showScreenById(0x10);
        } else if (isSaveMissing()) {
            ui->hideScreen();
            ui->showScreenById(0x12);
        } else if (isPakReady()) {
            ui->hideScreen();
            ui->showScreenById(0x19);
        } else {
            busy = 0;
            newPakDetected = 0;
            ui->hideScreen();
            ui->showScreenById(0x13);
        }
    } else if (mode == 3) {
        if (isPakDamaged()) {
            ui->hideScreen();
            ui->showScreenById(0x1A);
        } else if (isSaveMissing()) {
            ui->hideScreen();
            ui->showScreenById(0x1C);
        } else if (isPakReady()) {
            ui->hideScreen();
            ui->showScreenById(0x23);
        } else {
            busy = 0;
            newPakDetected = 0;
            ui->hideScreen();
            ui->showScreenById(0x1D);
        }
    }
    rereadPakStatus();
}

// Checks the pak before saving (mode 5).
void PakSaveMenu::checkPakForSave() {
    busy = 1;
    mode = 5;
    UiManager* ui = gUiManager;
    if (isPakDamaged()) {
        ui->hideScreen();
        ui->showScreenById(0x2D);
    } else if (isPakFull()) {
        ui->hideScreen();
        ui->showScreenById(0x2C);
    } else if (isPakReady()) {
        ui->hideScreen();
        ui->showScreenById(0x24);
    } else {
        busy = 0;
        newPakDetected = 0;
        ui->hideScreen();
        ui->showScreenById(0x29);
    }
    rereadPakStatus();
}

// While busy, polls the pak every half second and restarts the menu when its status changes.
void PakSaveMenu::pollPak(s32 dt) {
    if (busy == 0) {
        return;
    }
    PakFileSystem* pak = getPak();
    if (sPakPollTime > 500) {
        rereadPak();
        if (pak->getState() == IOERR_NEW_PAK || pak->getState() == 1) {
            if (isPakReady()) {
                if (pak->isInactive()) {
                    notePakChange(TRUE);
                }
            }
        }
        if (pak->getState() != lastStatus && gGameSubContext->bootRepairTried == 0) {
            rereadPakStatus();
            switch (mode) {
                case 1:
                    gUiManager->hideScreen();
                    checkPakForMenu();
                    break;
                case 2:
                case 3:
                    checkPakForLoad();
                    break;
                case 4:
                    startSave();
                    break;
                case 5:
                    checkPakForSave();
                    break;
            }
        }
        sPakPollTime = 0;
    } else {
        sPakPollTime += dt;
    }
}

// Reads the save file into `save`; whether it holds a valid save.
s32 PakSaveMenu::readSave(s32* status) {
    GameSaveFile file;
    file.openOnPak(getPak(), SAVE_FILE, 2, 0, SAVE_SIZE);
    s32 read;
    *status = file.readAt(0, save, SAVE_SIZE, &read);
    PakSaveMenu_Save image;
    memcpy(&image, save, sizeof(image));
    if (image.magic == 12345) {
        return 1;
    }
    return 0;
}

// Whether `pak` has room for the save file (13 free pages).
s32 PakSaveMenu::hasRoomForSave(PakFileSystem* pak) {
    FileInfo info;
    s32 files = 0;
    s32 err = pak->getFileCounts(&files, NULL);
    u32 pages = 123;
    if (err == 0) {
        for (u32 i = 0; i < 16; i++) {
            if (pak->getFileInfo(i, &info) == 0) {
                pages -= (u32)info.fileSize >> 8;
            }
        }
    }
    return !(pages < 13);
}

s32 PakSaveMenu::isPal() {
    return osTvType == OS_TV_PAL;
}

// The first controller port with a controller, or 0.
u8 PakSaveMenu::getPort() {
    N64ControllerSystem* sys = paks->getSystem();
    s32 i = 0;
    do {
        u8 port = i;
        if (sys->isJoyport(port)) {
            return port;
        }
        i++;
    } while ((u8)i < 4);
    return 0;
}

// The first controller's pak file system.
PakFileSystem* PakSaveMenu::getPak() {
    return paks->getPak(getPort());
}

// Re-reads the first controller's pak.
void PakSaveMenu::rereadPak() {
    u8 port = getPort();
    PakFileSystem* pak = paks->getPak(getPort());
    pak->setStateFromPfsError(paks->getSystem()->tryInitAccessory(pak->getPfs(), port));
}

// Re-reads the pak and remembers its status.
void PakSaveMenu::rereadPakStatus() {
    PakFileSystem* pak = paks->getPak(getPort());
    rereadPak();
    if (pak->getState() == IOERR_NEW_PAK || pak->getState() == 1) {
        notePakChange(TRUE);
    }
    lastStatus = pak->getState();
}
