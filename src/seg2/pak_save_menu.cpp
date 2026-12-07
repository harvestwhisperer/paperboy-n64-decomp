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

// Whether the first controller's pak is present and its file system is usable.
static inline s32 pakReady(PakSaveMenu* self) {
    PakFileSystem* pak = self->getPak();
    N64ControllerSystem* sys = gGameContextPtr->unk48->getControllerSystem();
    self->rereadPak();
    ControllerDevice* dev = sys->entries[0];
    s32 ready;
    if (dev == NULL || !dev->pakInit()) {
        ready = FALSE;
    } else {
        ready = pak->state == 0;
    }
    return ready;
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
    if (gInputRouter->hasRumblePak()) {
        unkC1C = 0;
    } else {
        unkC1C = 1;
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
        if (file.openOnPak(pak, SAVE_FILE, 1, 0, SAVE_SIZE) == 0
            && (buildSaveImage(), file.writeAt(0, save, SAVE_SIZE) == 0)) {
            busy = 0;
            ui->hideScreen();
            ui->showScreenById(0x28);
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
        if (file.openOnPak(pak, SAVE_FILE, 1, 0, SAVE_SIZE) == 0
            && (buildSaveImage(), file.writeAt(0, save, SAVE_SIZE) == 0)) {
            busy = 0;
            ui->hideScreen();
            ui->showScreenById(0x38);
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

INCLUDE_ASM("src/seg2/pak_save_menu", buildSaveImage__11PakSaveMenu);

INCLUDE_ASM("src/seg2/pak_save_menu", applySaveImage__11PakSaveMenu);

#ifdef NON_MATCHING
// differs: the return value is set before the frame is restored
s32 PakSaveMenu::touchPak() {
    FileInfo info;
    s32 r = 1;
    getPak();
    return r;
}
#else
INCLUDE_ASM("src/seg2/pak_save_menu", touchPak__11PakSaveMenu);
#endif

// Checks the pak before the save/load menu (mode 1).
#ifdef NON_MATCHING
// differs: the pak check's branches
void PakSaveMenu::checkPakForMenu() {
    s32 next;
    mode = 1;
    gGameContextPtr->unk48->getControllerSystem();
    UiManager* ui = gUiManager;
    busy = 1;
    if (wasPakSwapped()) {
        next = 1;
    } else if (isPakFull()) {
        next = 4;
    } else {
        next = 0xB;
        if (pakReady(this)) {
            busy = 0;
        } else {
            unkC1C = 0;
            next = 3;
        }
    }
    ui->showScreenById(next);
    rereadPakStatus();
}
#else
INCLUDE_ASM("src/seg2/pak_save_menu", checkPakForMenu__11PakSaveMenu);
#endif

// Checks the pak before loading (modes 2 and 3).
#ifdef NON_MATCHING
// differs: the pak checks' branches (0x214 vs 0x234)
void PakSaveMenu::checkPakForLoad() {
    s32 next;
    busy = 1;
    UiManager* ui = gUiManager;
    if (mode == 2) {
        if (wasPakSwapped()) {
            ui->hideScreen();
            next = 0x10;
        } else if (isPakUnreadable()) {
            ui->hideScreen();
            next = 0x12;
        } else if (!pakReady(this)) {
            busy = 0;
            unkC1C = 0;
            ui->hideScreen();
            next = 0x13;
        } else {
            ui->hideScreen();
            next = 0x19;
        }
        ui->showScreenById(next);
    } else if (mode == 3) {
        if (wasPakSwapped()) {
            ui->hideScreen();
            next = 0x1A;
        } else if (isPakUnreadable()) {
            ui->hideScreen();
            next = 0x1C;
        } else if (!pakReady(this)) {
            busy = 0;
            unkC1C = 0;
            ui->hideScreen();
            next = 0x1D;
        } else {
            ui->hideScreen();
            next = 0x23;
        }
        ui->showScreenById(next);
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
    s32 next;
    busy = 1;
    mode = 5;
    UiManager* ui = gUiManager;
    if (wasPakSwapped()) {
        ui->hideScreen();
        next = 0x2D;
    } else if (isPakFull()) {
        ui->hideScreen();
        next = 0x2C;
    } else if (!pakReady(this)) {
        busy = 0;
        unkC1C = 0;
        ui->hideScreen();
        next = 0x29;
    } else {
        ui->hideScreen();
        next = 0x24;
    }
    ui->showScreenById(next);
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
    if (sPakPollTime <= 500) {
        sPakPollTime += dt;
        return;
    }
    rereadPak();
    s32 changed = FALSE;
    if (pak->state == 0x13 || pak->state == 1) {
        changed = TRUE;
    }
    if (changed) {
        if (pakReady(this) && pak->state == 0) {
            if (gInputRouter->hasRumblePak()) {
                unkC1C = 0;
            } else {
                unkC1C = 1;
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
        if (gInputRouter->hasRumblePak()) {
            unkC1C = 0;
        } else {
            unkC1C = 1;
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
    return pakReady(this);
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

INCLUDE_ASM("src/seg2/pak_save_menu", func_800E69BC);

INCLUDE_ASM("src/seg2/pak_save_menu", func_800E69D8);
