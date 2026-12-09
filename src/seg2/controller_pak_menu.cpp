#include "common.h"
#include "types/controller_pak_menu.h"
#include "types/pak_file_system.h"
#include "types/world_object.h"
#include "types/ui_manager.h"
#include "types/game.h"
#include "src/seg2/object_name_table.h"
#include "src/seg2/ui_commands.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/controller_pak_menu.h"
#include "src/seg2/text_renderer.h"

INCLUDE_RODATA("src/seg2/controller_pak_menu", D_800B7150);

INCLUDE_RODATA("src/seg2/controller_pak_menu", D_800B7158);

#ifdef NON_MATCHING
// Marks every note "EMPTY".
static inline void clearEntries(ControllerPakMenu* menu) {
    u8 i = 0;
    do {
        strcpy(menu->entries[i].name, "EMPTY");
        menu->entries[i].pages = 0;
        i++;
    } while (i < 16);
}
#endif

#ifdef NON_MATCHING
// differs: the ROM keeps the colour 5 in a register (bnel); frame 8 bytes larger
// Lists the notes (number, name, pages) with the cursor's in colour 5, then the dialogue and
// the title.
s32 ControllerPakMenu::render() {
    f32 y = 7.0f;
    u8 i = 0;
    TextRenderer* text = gTextRenderer;
    text->scale = 0.8f;
    text->unk14 = 1;
    while (i < 16) {
        char buf[0x200];
        sprintf(buf, "%d.", i + 1);
        text->unkC = 0;
        if (i != cursor) {
            text->unk14 = 1;
        } else {
            text->unk14 = 5;
        }
        text->draw(buf, this, -5.0f, y, 1.5f);
        text->draw(entries[i].name, this, -3.5f, y, 1.5f);
        sprintf(buf, "%d", entries[i].pages);
        text->unkC = 1;
        text->draw(buf, this, 15.0f, y, 1.5f);
        i++;
        y -= 0.8f;
    }
    drawDialogue();
    text->unk14 = 3;
    text->unkC = 1;
    text->scale = 1.2f;
    text->draw("CONTROLLER PAK MENU", this, 5.0f, 9.0f, 1.5f);
    text->scale = 1.0f;
    return 0;
}
#else
INCLUDE_ASM("src/seg2/controller_pak_menu", render__17ControllerPakMenu);
#endif

// Draws the free pages.
static inline void drawFreePages(ControllerPakMenu* menu, TextRenderer* text) {
    char buf[0x20];
    text->scale = 0.8f;
    sprintf(buf, "Free Pages %d", menu->freePages);
    text->unkC = 1;
    text->unk14 = 1;
    text->draw(buf, menu, 5.0f, -6.0f, 1.5f);
}

// The delete dialogue, or the free pages and the buttons' help.
void ControllerPakMenu::drawDialogue() {
    char buf[0x68];
    TextRenderer* text = gTextRenderer;
    text->unkC = 1;
    text->unk14 = 3;
    text->scale = 0.8f;
    switch (state) {
        case 0:
            sprintf(buf, "Delete file?");
            text->draw(buf, this, 5.0f, -6.0f, 1.5f);
            break;
        case 1:
            sprintf(buf, "File will be lost forever!");
            text->draw(buf, this, 5.0f, -6.0f, 1.5f);
            sprintf(buf, "Do you really want to delete it?");
            text->draw(buf, this, 5.0f, -7.0f, 1.5f);
            break;
        case 2:
            sprintf(buf, "Delete Aborted");
            text->draw(buf, this, 5.0f, -6.0f, 1.5f);
            break;
        case 3:
            sprintf(buf, "File deleted");
            text->draw(buf, this, 5.0f, -6.0f, 1.5f);
            break;
        default:
            ::drawFreePages(this, text);
            text->unk14 = 1;
            sprintf(buf, "Paperboy save uses 1 note, 12 pages");
            text->draw(buf, this, 5.0f, -7.0f, 1.5f);
            text->unk14 = 3;
            text->scale = 1.2f;
            text->draw("\x02:exit", this, 13.5f, -8.0f, 1.5f);
            text->unk14 = 2;
            text->draw("\x01:delete note", this, 0.0f, -8.0f, 1.5f);
            break;
    }
}

#ifdef NON_MATCHING
// differs: one saved register more (s7); the PBOY.1 test builds a flag
// Reads the pak's notes and free pages; a "PBOY.1" note shows only when it is a good save.
void ControllerPakMenu::readNotes(PakFileSystem* pak) {
    FileInfo info;
    s32 freeBlocks = 0;
    s32 err;
    u32 i;
    clearEntries(this);
    err = pak->getFileCounts(&freeBlocks, NULL);
    freePages = 123;
    PakSaveMenu* paks = gPakSaveMenu;
    if (err == 0) {
        i = 0;
        do {
            err = pak->getFileInfo(i, &info);
            if (err == 0) {
                if (strcmp(info.name, "PBOY.1") == 0 && paks->readSave(&err) == 0) {
                } else {
                    strcpy(entries[i].name, info.name);
                    u32 pages = (u32)info.fileSize >> 8;
                    entries[i].pages = pages;
                    freePages -= pages;
                }
            }
            i++;
        } while (i < 16);
    }
    pak->setStateFromPfsError(0);
}
#else
INCLUDE_ASM("src/seg2/controller_pak_menu", readNotes__17ControllerPakMenuP13PakFileSystem);
#endif

INCLUDE_RODATA("src/seg2/controller_pak_menu", D_800B72A4);

INCLUDE_RODATA("src/seg2/controller_pak_menu", D_800B72AC);

INCLUDE_RODATA("src/seg2/controller_pak_menu", D_800B72B4);

#ifdef NON_MATCHING
// differs: the ROM keeps gUiManager/gObjectNameTable in two registers each
// The first time: asks to confirm. The second: deletes the note under the cursor.
// Asks to confirm the delete: the "MCB6" button gets the focus.
static inline void askConfirm(ControllerPakMenu* menu, UiManager* hub, ObjectNameTable* names) {
    menu->state = 1;
    menu->unk3A4 = 0;
    hub->moveFocus((UiElement*)names->find("MCB6"));
}

void ControllerPakMenu::deleteNote() {
    UiManager* hub = gUiManager;
    ObjectNameTable* names = gObjectNameTable;
    if (unk3A4) {
        askConfirm(this, hub, names);
        return;
    }
    PakSaveMenu* paks = gPakSaveMenu;
    char name[0x18];
    sprintf(name, entries[cursor].name);
    PakFileSystem* pak = paks->getPak();
    pak->deleteFile(name);
    ObjectNameTable* names2 = gObjectNameTable;
    unk3A4 = 1;
    state = 3;
    names2->find("MCB7")->disappear();
    names2->find("MCB6")->disappear();
    hub->moveFocus((UiElement*)names->find("MCB0"));
    readNotes(pak);
}
#else
INCLUDE_ASM("src/seg2/controller_pak_menu", deleteNote__17ControllerPakMenu);
#endif

void ControllerPakMenu::focusIn() {
    unk398 = 1;
    gPakSaveMenu->ackPakChange();
}

#ifdef NON_MATCHING
// differs: matches; kept asm: shares MCB7/MCB6 with deleteNote
// Shows the delete buttons when the note under the cursor exists.
void ControllerPakMenu::showDeleteButtons() {
    ObjectNameTable* names = gObjectNameTable;
    PakFileSystem* pak = gPakSaveMenu->getPak();
    FileInfo info;
    if (pak->getFileInfo(cursor, &info) == 0) {
        names->find("MCB7")->appear();
        GameObject* no = names->find("MCB6");
        no->appear();
        gUiManager->moveFocus((UiElement*)no);
        state = 0;
    }
}
#else
INCLUDE_ASM("src/seg2/controller_pak_menu", showDeleteButtons__17ControllerPakMenu);
#endif

#ifdef NON_MATCHING
// differs: matches; kept asm: shares MCB7/MCB6/MCB0 with deleteNote
void ControllerPakMenu::abortDelete() {
    ObjectNameTable* names = gObjectNameTable;
    state = 2;
    names->find("MCB7")->disappear();
    names->find("MCB6")->disappear();
    UiManager* hub = gUiManager;
    hub->moveFocus((UiElement*)names->find("MCB0"));
    unk3A4 = 1;
}
#else
INCLUDE_ASM("src/seg2/controller_pak_menu", abortDelete__17ControllerPakMenu);
#endif

#ifdef NON_MATCHING
// differs: matches; kept asm: shares MCB7/MCB6 with deleteNote
void ControllerPakMenu::hideDeleteButtons() {
    ObjectNameTable* names = gObjectNameTable;
    names->find("MCB7")->disappear();
    names->find("MCB6")->disappear();
}
#else
INCLUDE_ASM("src/seg2/controller_pak_menu", hideDeleteButtons__17ControllerPakMenu);
#endif

s32 ControllerPakMenu::pressDown() {
    if (cursor < 15) {
        cursor++;
    }
    return 1;
}

s32 ControllerPakMenu::pressUp() {
    if (cursor != 0) {
        cursor--;
    }
    return 1;
}

void ControllerPakMenu::select() {
    UiCommandRegistry* events = gUiCommandRegistry;
    events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_SELECT, 0);
}

INCLUDE_RODATA("src/seg2/controller_pak_menu", _vt.17ControllerPakMenu);

ControllerPakMenu::ControllerPakMenu() {
    cursor = 0;
    freePages = 0;
    unk398 = 0;
    refresh = 1;
    state = -1;
    unk3A4 = 1;
}

void ControllerPakMenu::release() {
    UiElement::release();
}

// Re-reads the notes when asked to or when a pak is put in; times the delete result out.
void ControllerPakMenu::advance(s32 dt) {
    obj->update(dt);
    PakSaveMenu* paks = gPakSaveMenu;
    PakFileSystem* pak = paks->getPak();
    if (pak->state == 0 && refresh) {
        readNotes(pak);
        refresh = 0;
    }
    if (pak->state == 0x13) {
        paks->notePakChange(1);
        readNotes(pak);
    }
    if (state == 2 || state == 3) {
        sPakMessageTime -= dt;
        if (sPakMessageTime <= 0) {
            sPakMessageTime = 2000;
            state = -1;
        }
    }
}

void ControllerPakMenu::drawFreePages(TextRenderer* text) {
    ::drawFreePages(this, text);
}

#ifdef NON_MATCHING
// differs: matches; kept asm: shares EMPTY with readNotes
void ControllerPakMenu::reset() {
    UiElement::reset();
    clearEntries(this);
}
#else
INCLUDE_ASM("src/seg2/controller_pak_menu", reset__17ControllerPakMenu);
#endif

void ControllerPakMenu::setState(s32 state) {
    this->state = state;
}

void ControllerPakMenu::vfunc74() {
}

void ControllerPakMenu::vfunc73() {
}

void ControllerPakMenu::vfunc72() {
}

void ControllerPakMenu::vfunc71() {
}

void ControllerPakMenu::releaseUp() {
}

void ControllerPakMenu::releaseDown() {
}

void ControllerPakMenu::releaseLeft() {
}

void ControllerPakMenu::releaseRight() {
}

s32 ControllerPakMenu::pressLeft() {
    return 1;
}

s32 ControllerPakMenu::pressRight() {
    return 1;
}

void ControllerPakMenu::focusOut() {
    unk398 = 0;
}

ControllerPakMenu::~ControllerPakMenu() {
}
