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

#define SAVE_FILE "PBOY.1"
#define SAVE_SIZE 0xC00

INCLUDE_RODATA("src/seg2/pak_save_menu", D_800B6F50);

INCLUDE_RODATA("src/seg2/pak_save_menu", D_800B6F58);

// The first controller port with a controller, or 0.
static inline u8 firstPort(PakSaveMenu* self) {
    N64ControllerSystem* sys = self->paks->system;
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

// The device on port i.
static inline ControllerDevice* deviceAt(N64ControllerSystem* sys, s32 i) {
    return sys->entries[i];
}

// Whether the first controller's pak is present and its file system is usable.
static inline s32 pakReady(PakSaveMenu* self) {
    PakFileSystem* pak = self->getPak();
    N64ControllerSystem* sys = gGameContextPtr->unk48->getControllerSystem();
    self->rereadPak();
    ControllerDevice* dev = deviceAt(sys, 0);
    if (dev == NULL) {
        return FALSE;
    }
    if (!dev->pakInit()) {
        return FALSE;
    }
    return pak->state == 0;
}

// Asks to delete the save file (modes 4 and 5) when it is there.
#ifdef NON_MATCHING
// differs: the save-file object's construction and the branch layout
void PakSaveMenu::askDeleteSave() {
    GameSaveFile file;
    UiManager* ui = gUiManager;
    PakFileSystem* pak = getPak();
    switch (mode) {
        case 4:
            if (pak->deleteFile(SAVE_FILE)) {
                ui->hideScreen();
                ui->showScreenById(0x37);
            } else {
                startSave();
            }
            break;
        case 5:
            if (pak->deleteFile(SAVE_FILE)) {
                ui->hideScreen();
                ui->showScreenById(0x2B);
            } else {
                saveGame();
            }
            break;
    }
}
#else
INCLUDE_ASM("src/seg2/pak_save_menu", askDeleteSave__11PakSaveMenu);
#endif

// Handles a screen's result code; nonzero leaves the menu.
#ifdef NON_MATCHING
// differs: draft; the switch's case blocks are laid out differently (0x498 vs 0x42C)
s32 PakSaveMenu::handleResult(s32 result) {
    UiManager* ui = gUiManager;
    GameSubContext* sub = gGameSubContext;
    PakFileSystem* pak = getPak();
    switch (result) {
        case 0x56: {
            s32 ok = FALSE;
            if (!wasPakSwapped() && !isPakFull()) {
                ok = isPakReady() != 0;
            }
            if (!ok) {
                ui->hideScreen();
                ui->showScreenById(9);
                return 0;
            }
            ui->hideScreen();
            ui->showScreenById(0xB);
            return 0;
        }
        case 0x6D:
            busy = 0;
            break;
        case 0x6B:
            busy = 0;
            sub->resetProgress();
            ui->hideScreen();
            ui->showScreenById(0xB);
            return 0;
        case 0x5C:
        case 0x66:
        case 0x67:
        case 0x68:
        case 0x69:
        case 0x6A:
            busy = 0;
        case 0x3D:
            ui->hideScreen();
            ui->showScreenById(0xD);
            return 0;
        case 0x63:
            mode = 4;
            startMode();
            return 0;
        case 0x64:
            startSave();
            return 0;
        case 0x5E:
            if (gGameSubContext->unk8 == 0) {
                checkPakForLoad();
                return 0;
            }
            mode = 1;
            ui->hideScreen();
            ui->showScreenById(6);
            return 0;
        case 0x61:
            mode = 5;
            startMode();
            return 0;
        case 0x5D:
            mode = 3;
            startMode();
            return 0;
        case 0x59:
            if (gGameSubContext->unk8 == 0) {
                checkPakForLoad();
                return 0;
            }
            mode = 1;
            ui->hideScreen();
            ui->showScreenById(6);
            return 0;
        case 0x58:
            mode = 2;
            startMode();
            return 0;
        case 0x4E:
            switch (mode) {
                case 4:
                    startSave();
                    unkC1C = pak->flag;
                    pak->flag = 0;
                    break;
                case 5:
                    saveGame();
                    return 0;
                default:
                    busy = 0;
                    gUiManager->result = 0x4D;
                    break;
                case 1:
                    ui->hideScreen();
                    checkPakForMenu();
                    return 0;
            }
            break;
        case 0x62:
            saveGame();
            return 0;
        case 0x53:
        case 0x57:
            busy = 0;
            ui->hideScreen();
            ui->showScreenById(0xB);
            return 0;
        case 0x54:
            if (gGameSubContext->unk8 == 0) {
                ui->hideScreen();
                checkPakForMenu();
                return 0;
            }
        case 0x55:
            mode = 1;
            ui->hideScreen();
            ui->showScreenById(6);
            return 0;
        case 0x52:
            mode = 1;
            startMode();
            return 0;
        case 0x4A:
            ui->hideScreen();
            ui->showScreenById(0x25);
            return 0;
        case 0x43:
            mode = 5;
            askDeleteSave();
            return 0;
        case 0x65:
            mode = 4;
            askDeleteSave();
            return 0;
        case 0x36:
            unkC1C = pak->flag;
            pak->flag = 0;
            mode = 2;
            strcpy(screen, "MCLG");
            checkPakForLoad();
            return 0;
        case 0x37:
            unkC1C = pak->flag;
            pak->flag = 0;
            mode = 3;
            strcpy(screen, "M2LG");
            checkPakForLoad();
            return 0;
        case 0x5A:
            mode = 2;
            gUiManager->hideScreen();
            gUiManager->showScreenById(0x16);
            return 0;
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
            return 0;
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
            return 0;
        case 0x3E:
            return 1;
        case 0x45:
            ui->hideScreen();
            busy = 0;
            if (unkC0C != 0) {
                sub->resetProgress();
                ui->showScreenById(0xB);
                unkC0C = 0;
                break;
            }
            ui->showScreenById(0xD);
            return 0;
        case 0x44:
            unkC0C = 1;
            mode = 5;
            ui->hideScreen();
            ui->showScreen("SGF0");
            break;
        case 0x3C:
            strcpy(screen, "M2LG");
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
#else
INCLUDE_ASM("src/seg2/pak_save_menu", handleResult__11PakSaveMenul);
#endif

INCLUDE_RODATA("src/seg2/pak_save_menu", D_800B6F68);

INCLUDE_RODATA("src/seg2/pak_save_menu", D_800B6F70);

INCLUDE_RODATA("src/seg2/pak_save_menu", jtbl_800B6F78);

// Whether the pak holds no save file but has files: nonzero when it can't be read.
#ifdef NON_MATCHING
// differs: the pak check's branches and the result's register
s32 PakSaveMenu::isPakUnreadable() {
    s32 files = 0;
    if (pakReady(this)) {
        PakFileSystem* pak = getPak();
        s32 err = pak->getFileCounts(&files, NULL);
        if (files == 0) {
            return err == 0;
        }
        if (err != 0) {
            return FALSE;
        }
        return pak->findFile(SAVE_FILE) != 0;
    }
    return FALSE;
}
#else
INCLUDE_ASM("src/seg2/pak_save_menu", isPakUnreadable__11PakSaveMenu);
#endif

// Whether the pak is too full for the save file (fewer than 12 free pages, or 16 files).
#ifdef NON_MATCHING
// differs: loop and branch layout of the page count
s32 PakSaveMenu::isPakFull() {
    FileInfo info;
    s32 files = 0;
    PakFileSystem* pak = getPak();
    if (!pak->findFile(SAVE_FILE)) {
        return FALSE;
    }
    u32 pages = 123;
    if (pak->getFileCounts(&files, NULL) != 0) {
        return pages < 12;
    }
    for (u32 i = 0; i < 16; i++) {
        if (pak->getFileInfo(i, &info) == 0) {
            pages -= (u32)info.fileSize >> 8;
        }
    }
    if ((u32)files >= 16) {
        return TRUE;
    }
    return pages < 12;
}
#else
INCLUDE_ASM("src/seg2/pak_save_menu", isPakFull__11PakSaveMenu);
#endif

// Whether the pak was swapped (status 10 after a change): remembers it in unkC20.
#ifdef NON_MATCHING
// differs: the status tests' branch order
s32 PakSaveMenu::wasPakSwapped() {
    s32 buf[2];
    PakFileSystem* pak = getPak();
    u8 port = getPort();
    pak->getFreeBlocks(buf);
    s32 state = pak->state;
    s32 status = paks->system->tryInitAccessory(&pak->pfs, port);
    if (state != 0x13 || unkC20 != 0) {
        if (unkC20 == 0) {
            goto check;
        }
        if (status == 10) {
            unkC20 = 1;
            return 1;
        }
        if (status == 1) {
            goto check;
        }
    }
    unkC20 = 0;
    if (!gInputRouter->hasRumblePak()) {
        unkC1C = 1;
    } else {
        unkC1C = 0;
    }
check:
    if (status == 10) {
        unkC20 = 1;
        return 1;
    }
    if (status != 1) {
        unkC20 = 0;
    }
    return 0;
}
#else
INCLUDE_ASM("src/seg2/pak_save_menu", wasPakSwapped__11PakSaveMenu);
#endif

// Opens the screen that starts mode `mode` (whether the pak is present picks which).
#ifdef NON_MATCHING
// differs: cross-jumped calls and the mode tests' layout
void PakSaveMenu::startMode() {
    UiManager* ui = gUiManager;
    s32 ok = getPak()->repair();
    if (ok == 0) {
        busy = 0;
        unkC20 = 0;
    }
    if (mode == 1) {
        if (gGameSubContext->unk8 != 0) {
            gGameSubContext->unkC = mode;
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
#else
INCLUDE_ASM("src/seg2/pak_save_menu", startMode__11PakSaveMenu);
#endif

// Loads the game from the pak and goes to the level select ("LV1").
#ifdef NON_MATCHING
// differs: branch layout and the file object's frame
void PakSaveMenu::loadGame() {
    GameSaveFile file;
    UiManager* ui = gUiManager;
    s32 err = file.openOnPak(getPak(), SAVE_FILE, 2, 0, SAVE_SIZE);
    if (!readSave(&err)) {
        err = 1;
    }
    if (err == 0) {
        GameSubContext* sub = gGameSubContext;
        sub->resetProgress();
        applySaveImage();
        busy = 0;
        ui->hideScreen();
        gGameSettings->unkA8 = 0;
        gGameSettings->unkA4 = 1;
        gGameSettings->applyCharacterAnims();
        ui->showScreen("LV1");
        ui->moveFocus((UiElement*)gObjectNameTable->find(sub->unk110));
        err = file.close();
    } else if (mode == 2) {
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
#else
INCLUDE_ASM("src/seg2/pak_save_menu", loadGame__11PakSaveMenu);
#endif

// Saves the game to the pak (mode 5).
#ifdef NON_MATCHING
// differs: branch layout of the checks
void PakSaveMenu::saveGame() {
    GameSaveFile file;
    UiManager* ui = gUiManager;
    PakFileSystem* pak = getPak();
    if (wasPakSwapped()) {
        ui->hideScreen();
        ui->showScreenById(0x2D);
    } else if (isPakFull()) {
        ui->hideScreen();
        ui->showScreenById(0x2C);
    } else if (!pakReady(this)) {
        busy = 0;
        unkC1C = 0;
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
#else
INCLUDE_ASM("src/seg2/pak_save_menu", saveGame__11PakSaveMenu);
#endif

// Saves the game to the pak (mode 4).
#ifdef NON_MATCHING
// differs: register allocation and branch layout of the checks
void PakSaveMenu::startSave() {
    GameSaveFile file;
    mode = 4;
    UiManager* ui = gUiManager;
    PakFileSystem* pak = getPak();
    busy = 1;
    if (wasPakSwapped()) {
        ui->hideScreen();
        ui->showScreenById(0x30);
        rereadPakStatus();
    } else if (isPakFull()) {
        ui->hideScreen();
        ui->showScreenById(0x33);
    } else if (!pakReady(this)) {
        busy = 0;
        unkC1C = 0;
        ui->hideScreen();
        ui->showScreenById(0x32);
    } else if (!pak->findFile(SAVE_FILE)) {
        ui->hideScreen();
        ui->showScreenById(0x2E);
    } else {
        if (file.openOnPak(pak, SAVE_FILE, 1, 0, SAVE_SIZE) == 0) {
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
#else
INCLUDE_ASM("src/seg2/pak_save_menu", startSave__11PakSaveMenu);
#endif

#ifdef NON_MATCHING
// differs: draft; the image's frame and the loops' registers are unverified, and "SGB4" (after
// "Paperboy" in the ROM, used by no code) is not emitted
// Builds the save image in `save`: the options, the entered cheats, each level's progress and its
// high scores, whose names are pooled in `names` (ten at most), then the magic 12345.
void PakSaveMenu::buildSaveImage() {
    GameSettings* settings = gGameSettings;
    PakSaveMenu_Save image;
    u32 i;
    s32 k;
    s32 n;

    strcpy(image.name, "Paperboy");
    GameSubContext* sub = gGameSubContext;
    strcpy(image.name, settings->name);
    image.musicVolume = settings->musicVolume;
    image.cameraZoom = settings->getCameraZoom(-1);
    image.sfxVolume = settings->sfxVolume;
    image.difficulty = settings->difficulty;
    image.unk18 = settings->unk8;
    image.girl = settings->unk18;
    strcpy(image.screen, sub->unk110);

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

    PakSaveMenu_SaveRoute* route = image.routes;
    PakSaveMenu_SaveBonus* bonus = image.bonuses;
    for (i = 0; i < 0x1C; i++) {
        LevelInfo* level = gLevelTable->levels[i];
        if (level->kind == 0) {
            LevelRecord* rec = &gGameSubContext->unk98[i];
            route->unk20 = rec->slots.unk0;
            for (u32 j = 0; j < 32; j++) {
                route->slots[j].flag30 = rec->slots.slots[j].unkBit30;
                route->slots[j].flag31 = rec->slots.slots[j].unkBit31;
            }
            route++;
        } else {
            bonus->unk4 = sub->unk98[i].slots.unk0;
            bonus->unk0 = level->grade1;
            bonus->unk1 = level->grade2;
            bonus->unk2 = level->grade3;
            bonus++;
        }
    }

    char names[SAVE_NAME_COUNT][SAVE_NAME_LENGTH];
    char name[0x10];
    for (i = 0; i < SAVE_NAME_COUNT; i++) {
        names[i][0] = '\0';
    }
    LevelRecord* records = sub->unk98;
    LevelRecord* rec = records;
    for (i = 0; i < 0x1C; i++, rec++) {
        for (k = 0; k < 5; k++) {
            strcpy(name, rec->entries[(u8)k].name);
            s32 found = FALSE;
            for (n = 0; n < SAVE_NAME_COUNT && !found; n++) {
                if (strcmp(names[n], name) == 0) {
                    found = TRUE;
                }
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
        strcpy(image.names[i], names[i]);
    }
    rec = records;
    for (i = 0; i < 0x1C; i++, rec++) {
        PakSaveMenu_SaveScore* score = image.scores[i];
        for (k = 0; k < 5; k++, score++) {
            score->score = rec->entries[(u8)k].unk0;
            strcpy(name, rec->entries[(u8)k].name);
            s32 found = FALSE;
            s8 index = -1;
            for (n = 0; n < SAVE_NAME_COUNT && !found; n++) {
                if (strcmp(names[n], name) == 0) {
                    found = TRUE;
                    index = n;
                }
            }
            score->name = index;
        }
    }

    RoundSummary* summary = &settings->unk90;
    image.summary0 = summary->unk0;
    image.summary1 = summary->unk1;
    image.summary2 = summary->unk2;
    image.summary4 = summary->unk4;
    image.summary8 = summary->unk8;
    image.summaryC = summary->unkC;
    image.summary10 = summary->unk10;
    image.unkA21 = sub->unk130;
    image.throwAngle = settings->getThrowAngle();
    image.unk92E = settings->unk1E;
    for (i = 0; i < 0x1C; i++) {
        image.settings20[i] = settings->unk20[(u8)i];
    }
    for (i = 0; i < 0x1C; i++) {
        image.sub24[i] = sub->unk24[(u8)i];
    }
    i = 0;
    do {
        image.records[i].unk13C = sub->unk98[i].unk13C;
        image.records[i].unk140 = sub->unk98[i].unk140;
        i++;
    } while (i < 0x1C);
    image.magic = 12345;
    image.unkB04 = sub->unk94;
    memset(save, 0, SAVE_SIZE);
    *(PakSaveMenu_Save*)save = image;
}
#else
INCLUDE_ASM("src/seg2/pak_save_menu", buildSaveImage__11PakSaveMenu);
#endif

#ifdef NON_MATCHING
// differs: draft; the frame and the loops' registers are unverified
// Applies the save image in `save`: the reverse of buildSaveImage (the cheats are entered again
// and their functions called, the route map is marked for redrawing).
void PakSaveMenu::applySaveImage() {
    PakSaveMenu_Save image;
    s32 i;
    s32 k;

    GameSubContext* sub = gGameSubContext;
    image = *(PakSaveMenu_Save*)save;
    GameSettings* settings = gGameSettings;
    settings->setMusicVolume(image.musicVolume);
    settings->setCameraZoom(image.cameraZoom, -1);
    settings->setSfxVolume(image.sfxVolume);
    settings->setDifficulty(image.difficulty);
    settings->unk8 = image.unk18;
    settings->setGirl(image.girl);
    settings->setName(image.name);
    strcpy(sub->unk110, image.screen);

    CheatCodes* cheats = gCheatCodes;
    cheats->resetCheats();
    for (i = 0; i < image.cheatCount; i++) {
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

    PakSaveMenu_SaveRoute* route = image.routes;
    PakSaveMenu_SaveBonus* bonus = image.bonuses;
    for (i = 0; i < 0x1C; i++) {
        LevelInfo* level = gLevelTable->levels[i];
        if (level->kind == 0) {
            LevelRecord* rec = &gGameSubContext->unk98[i];
            if (route->unk20 != 0) {
                rec->slots.unk0 = 1;
            }
            for (u32 j = 0; j < 32; j++) {
                rec->slots.slots[j].unkBit30 = route->slots[j].flag30;
                rec->slots.slots[j].unkBit31 = route->slots[j].flag31;
            }
            route++;
        } else {
            if (bonus->unk4 != 0) {
                sub->unk98[i].slots.unk0 = 1;
            }
            level->grade1 = bonus->unk0;
            level->grade2 = bonus->unk1;
            level->grade3 = bonus->unk2;
            bonus++;
        }
        gRoute->dirty = 1;
    }

    char names[SAVE_NAME_COUNT][SAVE_NAME_LENGTH];
    for (i = 0; i < SAVE_NAME_COUNT; i++) {
        strcpy(names[i], image.names[i]);
    }
    LevelRecord* rec = sub->unk98;
    for (i = 0; i < 0x1C; i++, rec++) {
        PakSaveMenu_SaveScore* score = image.scores[i];
        for (k = 0; k < 5; k++, score++) {
            rec->entries[(u8)k].unk0 = score->score;
            strcpy(rec->entries[(u8)k].name, names[(u8)score->name]);
        }
    }

    RoundSummary* summary = &settings->unk90;
    summary->unk0 = image.summary0;
    summary->unk1 = image.summary1;
    summary->unk2 = image.summary2;
    summary->unk4 = image.summary4;
    summary->unk8 = image.summary8;
    summary->unkC = image.summaryC;
    summary->unk10 = image.summary10;
    settings->unk1D = image.throwAngle;
    settings->unk1E = image.unk92E;
    for (i = 0; (u8)i < 0x1C; i++) {
        settings->unk20[(u8)i] = image.settings20[(u8)i];
    }
    for (i = 0; (u8)i < 0x1C; i++) {
        sub->unk24[(u8)i] = image.sub24[(u8)i];
    }
    i = 0;
    do {
        u8 j = i;
        sub->unk98[j].unk13C = image.records[j].unk13C;
        sub->unk98[j].unk140 = image.records[j].unk140;
        i++;
    } while ((u8)i < 0x1C);
    sub->unk94 = image.unkB04;
    sub->unk130 = image.unkA21;
}
#else
INCLUDE_ASM("src/seg2/pak_save_menu", applySaveImage__11PakSaveMenu);
#endif

#ifdef NON_MATCHING
// differs: the return value is set before the frame is restored
s32 PakSaveMenu::touchPak() {
    FileInfo info;
    getPak();
    return 1;
}
#else
INCLUDE_ASM("src/seg2/pak_save_menu", touchPak__11PakSaveMenu);
#endif

// Checks the pak before the save/load menu (mode 1).
#ifdef NON_MATCHING
// differs: the pak check's branches
void PakSaveMenu::checkPakForMenu() {
    mode = 1;
    gGameContextPtr->unk48->getControllerSystem();
    UiManager* ui = gUiManager;
    busy = 1;
    if (wasPakSwapped()) {
        ui->showScreenById(1);
    } else if (isPakFull()) {
        ui->showScreenById(4);
    } else if (pakReady(this)) {
        busy = 0;
        ui->showScreenById(0xB);
    } else {
        unkC1C = 0;
        ui->showScreenById(3);
    }
    rereadPakStatus();
}
#else
INCLUDE_ASM("src/seg2/pak_save_menu", checkPakForMenu__11PakSaveMenu);
#endif

// Checks the pak before loading (modes 2 and 3).
#ifdef NON_MATCHING
// differs: the pak checks' branches (0x214 vs 0x234)
void PakSaveMenu::checkPakForLoad() {
    busy = 1;
    UiManager* ui = gUiManager;
    if (mode == 2) {
        if (wasPakSwapped()) {
            ui->hideScreen();
            ui->showScreenById(0x10);
        } else if (isPakUnreadable()) {
            ui->hideScreen();
            ui->showScreenById(0x12);
        } else if (pakReady(this)) {
            ui->hideScreen();
            ui->showScreenById(0x19);
        } else {
            busy = 0;
            unkC1C = 0;
            ui->hideScreen();
            ui->showScreenById(0x13);
        }
    } else if (mode == 3) {
        if (wasPakSwapped()) {
            ui->hideScreen();
            ui->showScreenById(0x1A);
        } else if (isPakUnreadable()) {
            ui->hideScreen();
            ui->showScreenById(0x1C);
        } else if (pakReady(this)) {
            ui->hideScreen();
            ui->showScreenById(0x23);
        } else {
            busy = 0;
            unkC1C = 0;
            ui->hideScreen();
            ui->showScreenById(0x1D);
        }
    }
    rereadPakStatus();
}
#else
INCLUDE_ASM("src/seg2/pak_save_menu", checkPakForLoad__11PakSaveMenu);
#endif

// Checks the pak before saving (mode 5).
#ifdef NON_MATCHING
// differs: the pak check's branches
void PakSaveMenu::checkPakForSave() {
    busy = 1;
    mode = 5;
    UiManager* ui = gUiManager;
    if (wasPakSwapped()) {
        ui->hideScreen();
        ui->showScreenById(0x2D);
    } else if (isPakFull()) {
        ui->hideScreen();
        ui->showScreenById(0x2C);
    } else if (pakReady(this)) {
        ui->hideScreen();
        ui->showScreenById(0x24);
    } else {
        busy = 0;
        unkC1C = 0;
        ui->hideScreen();
        ui->showScreenById(0x29);
    }
    rereadPakStatus();
}
#else
INCLUDE_ASM("src/seg2/pak_save_menu", checkPakForSave__11PakSaveMenu);
#endif

// While busy, polls the pak every half second and restarts the menu when its status changes.
#ifdef NON_MATCHING
// differs: the timer test and the switch's layout
void PakSaveMenu::pollPak(s32 dt) {
    if (busy == 0) {
        return;
    }
    PakFileSystem* pak = getPak();
    if (sPakPollTime > 500) {
    rereadPak();
    s32 changed = FALSE;
    if (pak->state == 0x13 || pak->state == 1) {
        changed = TRUE;
    }
    if (changed) {
        if (pakReady(this) && pak->state == 0) {
            if (!gInputRouter->hasRumblePak()) {
                unkC1C = 1;
            } else {
                unkC1C = 0;
            }
        }
    }
    if (pak->state != lastStatus && gGameSubContext->unkC == 0) {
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
#else
INCLUDE_ASM("src/seg2/pak_save_menu", pollPak__11PakSaveMenul);
#endif

// Re-reads the first controller's pak.
void PakSaveMenu::rereadPak() {
    u8 port = firstPort(this);
    PakFileSystem* pak = paks->getPak(firstPort(this));
    pak->setStateFromPfsError(paks->system->tryInitAccessory(&pak->pfs, port));
}

// Re-reads the pak and remembers its status.
#ifdef NON_MATCHING
// differs: the port loop's exit and the status test
void PakSaveMenu::rereadPakStatus() {
    N64ControllerSystem* sys = paks->system;
    s32 i = 0;
    u8 port;
    do {
        port = i;
        i++;
        if (sys->isJoyport(port)) {
            goto found;
        }
    } while ((u8)i < 4);
    port = 0;
found:
    PakFileSystem* pak = paks->getPak(port);
    rereadPak();
    s32 changed = FALSE;
    if (pak->state == 0x13 || pak->state == 1) {
        changed = TRUE;
    }
    if (changed) {
        if (!gInputRouter->hasRumblePak()) {
            unkC1C = 1;
        } else {
            unkC1C = 0;
        }
    }
    lastStatus = pak->state;
}
#else
INCLUDE_ASM("src/seg2/pak_save_menu", rereadPakStatus__11PakSaveMenu);
#endif

// The first controller's pak file system.
PakFileSystem* PakSaveMenu::getPak() {
    return paks->getPak(firstPort(this));
}

u8 PakSaveMenu::getPort() {
    return firstPort(this);
}

s32 PakSaveMenu::isPal() {
    return osTvType == OS_TV_PAL;
}

// Whether `pak` has room for the save file (13 free pages).
#ifdef NON_MATCHING
// differs: the prologue's scheduling of the first call's arguments
s32 PakSaveMenu::hasRoomForSave(PakFileSystem* pak) {
    FileInfo info;
    s32 files;
    u32 pages = 123;
    files = 0;
    if (pak->getFileCounts(&files, NULL) == 0) {
        for (u32 i = 0; i < 16; i++) {
            if (pak->getFileInfo(i, &info) == 0) {
                pages -= (u32)info.fileSize >> 8;
            }
        }
    }
    return !(pages < 13);
}
#else
INCLUDE_ASM("src/seg2/pak_save_menu", hasRoomForSave__11PakSaveMenuP13PakFileSystem);
#endif

INCLUDE_RODATA("src/seg2/pak_save_menu", D_800B7090);

// Reads the save file into `save`; whether it holds a valid save.
#ifdef NON_MATCHING
// differs: the save image copy is a word loop in the ROM
s32 PakSaveMenu::readSave(s32* status) {
    GameSaveFile file;
    file.openOnPak(getPak(), SAVE_FILE, 2, 0, SAVE_SIZE);
    s32 read;
    *status = file.readAt(0, save, SAVE_SIZE, &read);
    PakSaveMenu_Save image = *(PakSaveMenu_Save*)save;
    if (image.magic != 12345) {
        return 0;
    }
    return 1;
}
#else
INCLUDE_ASM("src/seg2/pak_save_menu", readSave__11PakSaveMenuPl);
#endif

#ifdef NON_MATCHING
// differs: the pak check's return paths
s32 PakSaveMenu::isPakReady() {
    PakFileSystem* pak = getPak();
    N64ControllerSystem* sys = gGameContextPtr->unk48->getControllerSystem();
    rereadPak();
    ControllerDevice* dev = deviceAt(sys, 0);
    if (dev == NULL) {
        return FALSE;
    }
    if (dev->pakInit()) {
        return pak->state == 0;
    }
    return FALSE;
}
#else
INCLUDE_ASM("src/seg2/pak_save_menu", isPakReady__11PakSaveMenu);
#endif

void PakSaveMenu::notePakChange(s32 a) {
    if (a != 0 && !gInputRouter->hasRumblePak()) {
        unkC1C = 1;
        return;
    }
    unkC1C = 0;
}

void PakSaveMenu::ackPakChange() {
    if (unkC1C != 0) {
        getPak()->flag = 0;
        unkC1C = 0;
    }
}

void PakSaveMenu::shutdown() {
    paks->detachAll();
    delete paks;
}

INCLUDE_RODATA("src/seg2/pak_save_menu", D_800B7128);

#ifdef NON_MATCHING
// differs: matches; constructs GamePakManager, whose local vtable copy waits for the TU's others
void PakSaveMenu::init() {
    paks = new GamePakManager;
    screen[0] = '\0';
#if defined(VERSION_PAL)
    paks->attach(gGameContextPtr->unk48->getControllerSystem(), 0x3544, 0x4E595050); // "NYPP"
#else
    paks->attach(gGameContextPtr->unk48->getControllerSystem(), 0x3544, 0x4E595045); // "NYPE"
#endif
    unkC0C = 0;
    mode = 0;
    lastStatus = 0;
    busy = 0;
    unkC1C = 0;
    unkC20 = 0;
}
#else
INCLUDE_ASM("src/seg2/pak_save_menu", init__11PakSaveMenu);
#endif

void PakSaveMenu::setReturnScreen(const char* name) {
    strcpy(screen, name);
}

PakSaveMenu::~PakSaveMenu() {
    gPakSaveMenu = NULL;
}

PakSaveMenu::PakSaveMenu() {
    gPakSaveMenu = this;
}

#ifdef NON_MATCHING
// differs: compiler-made: the local copies of GameSaveFile's and GamePakManager's implicit
// destructors (with their vtables) that the class definitions (types/game_save_file.h,
// game_pak_manager.h) make the compiler emit here; under the compiler's names
// _._12GameSaveFile/_._14GamePakManager, the atlas's func_800E69BC/func_800E69D8
#else
INCLUDE_ASM("src/seg2/pak_save_menu", func_800E69BC);

INCLUDE_ASM("src/seg2/pak_save_menu", func_800E69D8);
#endif
