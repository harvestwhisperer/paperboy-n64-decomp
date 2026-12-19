#include "common.h"
#include "types/game.h"
#include "types/sound_front_end.h"
#include "types/ui_command_registry.h"
#include "src/main/music_player.h"
#include "src/seg2/game_settings.h"
#include "src/seg2/ui_commands.h"
#include "types/ui_manager.h"
#include "types/ui_element.h"
#include "types/menu_slider.h"
#include "types/controller_pak_menu.h"
#include "types/ui_scroll_list.h"
#include "types/level_table.h"
#include "types/cheat_codes.h"
#include "types/player_input.h"
#include "types/input_router.h"
#include "types/sfx.h"
#include "src/main/name_utils.h"
#include "src/main/sfx_player.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/object_name_table.h"
#include "src/seg2/level_table.h"
#include "src/seg2/cheat_codes.h"
#include "src/seg2/player_input.h"
#include "src/seg2/input_router.h"
#include "src/seg2/route_map.h"
#include "src/seg2/text_renderer.h"
#include "ids/songs.h"

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5E60);

// The Controller Pak menu's element (its name is the TU's first literal).
static inline ControllerPakMenu* pakMenu() {
    return (ControllerPakMenu*)gObjectNameTable->find("MCB0");
}

#ifdef NON_MATCHING
// differs: draft: the screen-name test and the registers differ (0x124 vs 0x118)
// Leaves the focused item and enters the next screen: "NGGO" after a "DID1".."DID3" screen, else
// "GMWM".
void UiCmd_GoNextScreen() {
    UiManager* ui = gUiManager;
    ObjectNameTable* names = gObjectNameTable;
    ui->focus->focusOut();
    UiElement* prev = ui->prevScreen;
    s32 done = FALSE;
    const char* next;
    if (prev != NULL) {
        if (strcmp(prev->getProps()->names[UI_LINK_NAME], "DID1") == 0 || strcmp(prev->getProps()->names[UI_LINK_NAME], "DID2") == 0
            || strcmp(prev->getProps()->names[UI_LINK_NAME], "DID3") == 0) {
            done = TRUE;
        }
    }
    if (done) {
        next = "NGGO";
    } else {
        next = "GMWM";
    }
    UiElement* screen = (UiElement*)names->find(next);
    ui->enterScreen(screen);
    screen->playSound(0xFF);
}
#else
INCLUDE_ASM("src/seg2/ui_commands", UiCmd_GoNextScreen);
#endif

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5E98);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5E9C);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5EA4);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5EAC);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5EB4);

#ifdef NON_MATCHING
// differs: "%d" comes from an earlier helper in the ROM (literal order); registers
// Fills the score screen: the level's name ("YSC1"), the round's score ("YSC3") and the
// player's name ("YSC4").
void UiCmd_FillScoreScreen() {
    char level[8];
    char score[8];
    ObjectRecord_Props5* props = (ObjectRecord_Props5*)gObjectNameTable->find("YSC1")->props;
    Name8_Copy(level, gGameSubContext->unk17C);
    strcpy(props->caption, gLevelTable->find(level)->title);
    LevelTable* levels = gLevelTable;
    props = (ObjectRecord_Props5*)gObjectNameTable->find("YSC3")->props;
    sprintf(score, "%d", levels->unk68 + levels->getExtraScore());
    strcpy(props->caption, score);
    GameObject* name = gObjectNameTable->find("YSC4");
    strcpy(((ObjectRecord_Props5*)name->props)->caption, gGameSettings->name);
    name->playSound(0xFA);
}
#else
INCLUDE_ASM("src/seg2/ui_commands", UiCmd_FillScoreScreen);
#endif

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5ED0);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5ED8);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5EE0);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5EE8);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5EF0);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5EF8);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5F0C);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5F14);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5F1C);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5F24);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5F2C);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5F34);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5F48);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5F50);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5F58);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5F60);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5F68);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5F70);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5F78);

#ifdef NON_MATCHING
// differs: draft: the totals loops differ (0x34C vs 0x35C)
// HighScore_AddName, inlined.
static inline void addName(HighScoreEntry* table, const char* name) {
    s32 found = FALSE;
    s32 i = 0;
    HighScoreEntry* e = table;
    do {
        if (strcmp(e->name, name) == 0) {
            found = TRUE;
        }
        i++;
        e++;
    } while (i < 10 && !found);
    i = 0;
    if (!found) {
        s32 done = FALSE;
        while (!done) {
            if (i >= 10) {
                break;
            }
            if (table[i].name[0] == '\0') {
                strcpy(table[i].name, name);
                done = TRUE;
            }
            i++;
        }
    }
}

// Fills the overall high-score screen: every name of the levels' tables with the sum of its best
// scores, the five best ("OHT1".."OHT5" the names or "NONE", "OHT6".."OHTA" the scores).
void UiCmd_FillHighScoresO() {
    const char* scoreItems[5] = { "OHT6", "OHT7", "OHT8", "OHT9", "OHTA" };
    const char* nameItems[5] = { "OHT1", "OHT2", "OHT3", "OHT4", "OHT5" };
    char text[16];
    HighScoreEntry totals[5];
    u32 i;
    u32 level;
    u32 k;

    LevelRecord* records = gGameSubContext->unk98;
    i = 0;
    do {
        totals[i].score = 0;
        totals[i].unk4 = -1;
        totals[i].name[0] = '\0';
        i++;
    } while (i < 5);
    LevelRecord* rec = records;
    for (level = 0; level < 0x1C; level++, rec++) {
        for (k = 0; k < 5; k++) {
            if (rec->entries[(u8)k].unk0 != 0) {
                addName(totals, rec->entries[(u8)k].name);
            }
        }
    }
    HighScoreEntry* total = totals;
    for (i = 0; i < 5; i++, total++) {
        rec = records;
        for (level = 0; level < 0x1C; level++, rec++) {
            u32 best = 0;
            for (k = 0; k < 5; k++) {
                if (strcmp(rec->entries[(u8)k].name, total->name) == 0) {
                    u32 score = rec->entries[(u8)k].unk0;
                    if (best < score) {
                        best = score;
                    }
                }
            }
            total->score += best;
        }
    }
    qsort(totals, 5, sizeof(HighScoreEntry), HighScore_Compare);
    for (i = 0; i < 5; i++) {
        ObjectRecord_Props5* props = (ObjectRecord_Props5*)gObjectNameTable->find(scoreItems[i])->props;
        sprintf(text, "%06d", totals[i].score);
        strcpy(props->caption, text);
    }
    for (i = 0; i < 5; i++) {
        ObjectRecord_Props5* props = (ObjectRecord_Props5*)gObjectNameTable->find(nameItems[i])->props;
        if (totals[i].name[0] == '\0') {
            strcpy(props->caption, "NONE");
        } else {
            strcpy(props->caption, totals[i].name);
        }
    }
}
#else
INCLUDE_ASM("src/seg2/ui_commands", UiCmd_FillHighScoresO);
#endif

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5F80);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5F94);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5F9C);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5FA4);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5FAC);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5FB4);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5FBC);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5FD0);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5FD8);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5FE0);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5FE8);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5FF0);

#ifdef NON_MATCHING
// differs: draft: loop shapes differ (0x1C8 vs 0x1B0)
// Fills the high-score screen of the shown normal level ("NHT1".."NHT5" the names or "NONE",
// "NHT6".."NHTA" the scores).
void UiCmd_FillHighScoresN() {
    const char* nameItems[5] = { "NHT1", "NHT2", "NHT3", "NHT4", "NHT5" };
    const char* scoreItems[5] = { "NHT6", "NHT7", "NHT8", "NHT9", "NHTA" };
    char text[16];
    u32 i;

    LevelRecord* rec = &gGameSubContext->unk98[gGameSubContext->unkE8];
    for (i = 0; i < 5; i++) {
        ObjectRecord_Props5* props = (ObjectRecord_Props5*)gObjectNameTable->find(scoreItems[i])->props;
        sprintf(text, "%06d", rec->entries[(u8)i].unk0);
        strcpy(props->caption, text);
    }
    for (i = 0; i < 5; i++) {
        ObjectRecord_Props5* props = (ObjectRecord_Props5*)gObjectNameTable->find(nameItems[i])->props;
        if (rec->entries[(u8)i].unk0 == 0) {
            strcpy(props->caption, "NONE");
        } else {
            strcpy(props->caption, rec->entries[(u8)i].name);
        }
    }
}
#else
INCLUDE_ASM("src/seg2/ui_commands", UiCmd_FillHighScoresN);
#endif

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5FF8);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B600C);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B6014);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B601C);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B6024);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B602C);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B6034);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B6048);

#ifdef NON_MATCHING
// differs: draft: loop shapes differ (0x190 vs 0x198)
// Fills the high-score screen of the shown bonus level ("BHT1".."BHT5" the names, "BHT6".."BHTA"
// the scores).
void UiCmd_FillHighScoresB() {
    const char* nameItems[5] = { "BHT1", "BHT2", "BHT3", "BHT4", "BHT5" };
    const char* scoreItems[5] = { "BHT6", "BHT7", "BHT8", "BHT9", "BHTA" };
    char text[16];
    u32 i;

    LevelRecord* rec = &gGameSubContext->unk98[gGameSubContext->unkE8];
    for (i = 0; i < 5; i++) {
        ObjectRecord_Props5* props = (ObjectRecord_Props5*)gObjectNameTable->find(scoreItems[i])->props;
        sprintf(text, "%06d", rec->entries[(u8)i].unk0);
        strcpy(props->caption, text);
    }
    for (i = 0; i < 5; i++) {
        strcpy(((ObjectRecord_Props5*)gObjectNameTable->find(nameItems[i])->props)->caption, rec->entries[(u8)i].name);
    }
}
#else
INCLUDE_ASM("src/seg2/ui_commands", UiCmd_FillHighScoresB);
#endif

#ifdef NON_MATCHING
// differs: draft: the search loop is laid out differently (0x130 vs 0x118)
// Steps the bonus high-score screen to the next bonus level (kind != 0), wrapping.
void UiCmd_NextLevelB() {
    u32 i = gGameSubContext->unkE8 + 1;
    u32 last = gLevelTable->count - 1;
    if (i >= last) {
        i = 0;
    }
    while (gLevelTable->levels[i]->kind == 0 || i >= last) {
        i++;
        if (i >= last) {
            i = 0;
        }
    }
    gGameSubContext->unkE8 = i;
    LevelInfo* level = gLevelTable->levels[i];
    strcpy(((ObjectRecord_Props5*)gObjectNameTable->find("BHB4")->props)->caption, level->title);
    UiElement* arrow = (UiElement*)gObjectNameTable->find("BHAR");
    arrow->select();
    arrow->playSound(0xED);
    UiCmd_FillLevelNameB();
    UiCmd_FillHighScoresB();
}
#else
INCLUDE_ASM("src/seg2/ui_commands", UiCmd_NextLevelB);
#endif

INCLUDE_RODATA("src/seg2/ui_commands", D_800B6058);

#ifdef NON_MATCHING
// differs: load order and registers; "NHB4" is shared with asm functions
// Shows the normal level's name on "NHB4" (and draws it once on "DUMY").
void UiCmd_FillLevelNameN() {
    char name[0x40];
    LevelInfo* level = gLevelTable->levels[gGameSubContext->unkE8];
    ObjectRecord_Props5* props = (ObjectRecord_Props5*)gObjectNameTable->find("NHB4")->props;
    strcpy(name, level->title);
    strcpy(props->caption, name);
    gTextRenderer->drawShadowed(name, gObjectNameTable->find("DUMY"), 0.0f, 0.0f, 1.5f);
}
#else
INCLUDE_ASM("src/seg2/ui_commands", UiCmd_FillLevelNameN);
#endif

#ifdef NON_MATCHING
// differs: draft: the search loop is laid out differently (0x16C vs 0x158)
// Steps the bonus high-score screen to the previous bonus level, wrapping.
void UiCmd_PrevLevelB() {
    u32 count = gLevelTable->count;
    s32 i = gGameSubContext->unkE8 - 1;
    if (i < 0) {
        i = count - 2;
    }
    while (gLevelTable->levels[i]->kind == 0 || i < 0) {
        i--;
        if (i < 0) {
            i = count - 1 - 1;
        }
    }
    gGameSubContext->unkE8 = i;
    LevelInfo* level = gLevelTable->levels[i];
    strcpy(((ObjectRecord_Props5*)gObjectNameTable->find("BHB4")->props)->caption, level->title);
    UiElement* arrow = (UiElement*)gObjectNameTable->find("BHAL");
    arrow->select();
    arrow->playSound(0xED);
    level = gLevelTable->levels[gGameSubContext->unkE8];
    strcpy(((ObjectRecord_Props5*)gObjectNameTable->find("BHB4")->props)->caption, level->title);
    UiCmd_FillHighScoresB();
}
#else
INCLUDE_ASM("src/seg2/ui_commands", UiCmd_PrevLevelB);
#endif

#ifdef NON_MATCHING
// differs: draft: the search loop is laid out differently (0x114 vs 0x100)
// Steps the normal high-score screen to the next normal level (kind 0), wrapping.
void UiCmd_NextLevelN() {
    u32 i = gGameSubContext->unkE8 + 1;
    u32 last = gLevelTable->count - 1;
    if (i >= last) {
        i = 0;
    }
    while (gLevelTable->levels[i]->kind != 0 || i >= last) {
        i++;
        if (i >= last) {
            i = 0;
        }
    }
    gGameSubContext->unkE8 = i;
    LevelInfo* level = gLevelTable->levels[i];
    strcpy(((ObjectRecord_Props5*)gObjectNameTable->find("NHB4")->props)->caption, level->title);
    UiElement* arrow = (UiElement*)gObjectNameTable->find("NHAR");
    arrow->select();
    UiCmd_FillLevelNameN();
    UiCmd_FillHighScoresN();
}
#else
INCLUDE_ASM("src/seg2/ui_commands", UiCmd_NextLevelN);
#endif

#ifdef NON_MATCHING
// differs: draft: the search loop is laid out differently (0x104 vs 0xF4)
// Steps the normal high-score screen to the previous normal level, wrapping.
void UiCmd_PrevLevelN() {
    u32 count = gLevelTable->count;
    s32 i = gGameSubContext->unkE8 - 1;
    if (i < 0) {
        i = count - 2;
    }
    while (gLevelTable->levels[i]->kind != 0 || i < 0) {
        i--;
        if (i < 0) {
            i = count - 1 - 1;
        }
    }
    gGameSubContext->unkE8 = i;
    LevelInfo* level = gLevelTable->levels[i];
    strcpy(((ObjectRecord_Props5*)gObjectNameTable->find("NHB4")->props)->caption, level->title);
    UiElement* arrow = (UiElement*)gObjectNameTable->find("NHAL");
    arrow->select();
    UiCmd_FillLevelNameN();
    UiCmd_FillHighScoresN();
}
#else
INCLUDE_ASM("src/seg2/ui_commands", UiCmd_PrevLevelN);
#endif

INCLUDE_RODATA("src/seg2/ui_commands", D_800B6084);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B608C);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B6090);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B6094);

#ifdef NON_MATCHING
// differs: registers and load order; "SND"/"SDSW" are literals of earlier helpers in the ROM
// Opens the sound menu: "SND" idles, "SDSW" turns (animation 0xB9), the sliders "SDSE" and
// "SDM" take the effects and music volumes.
void UiCmd_OpenSoundMenu() {
    ((UiElement*)gObjectNameTable->find("SND"))->playIdleAnim();
    UiElement* sw = (UiElement*)gObjectNameTable->find("SDSW");
    sw->playAnim(0xB9);
    GameSettings* settings = gGameSettings;
    MenuSlider* slider = (MenuSlider*)gObjectNameTable->find("SDSE");
    slider->setSliderValue(settings->sfxVolume);
    slider->stepAndPose();
    slider = (MenuSlider*)gObjectNameTable->find("SDM");
    slider->setSliderValue(settings->musicVolume);
    slider->stepAndPose();
    sw->playSound(0xFF);
}
#else
INCLUDE_ASM("src/seg2/ui_commands", UiCmd_OpenSoundMenu);
#endif

// The button layout option item.
static inline ObjectRecord_Props2* layoutChoice() {
    return (ObjectRecord_Props2*)gObjectNameTable->find("CCPT")->props;
}

#ifdef NON_MATCHING
// differs: draft: the layout switch and loop differ (0x198 vs 0x1A0)
// Selects button layout `layout` (0..3) and shows each of the ten buttons' action on its item.
void UiCmd_ShowControls(u32 layout) {
    u16 action = 0;
    gGameSubContext->unk130 = layout;
    PlayerInput* input = (PlayerInput*)gInputRouter->handlers[1];
    s32 i;
    input->selectLayout();
    input->setMaps((InputHandler_Maps*)&gButtonLayout);
    for (i = 0; i < 10; i++) {
        ObjectRecord_Props5* props = (ObjectRecord_Props5*)gObjectNameTable->find(input->getButton(i)->name)->props;
        u16 code = input->getButtonCode(i);
        switch (layout) {
        case 0:
            action = gButtonLayoutA[code];
            break;
        case 1:
            action = gButtonLayoutB[code];
            break;
        case 2:
            action = gButtonLayoutC[code];
            break;
        case 3:
            action = gButtonLayoutD[code];
            break;
        }
        strcpy(props->caption, input->getActionName(action));
    }
    gUiManager->focus->playSound(0xF6);
}
#else
INCLUDE_ASM("src/seg2/ui_commands", UiCmd_ShowControls);
#endif

UiCommand::~UiCommand() {
}

UiCommand::UiCommand() {
    name[0] = '\0';
    handler = NULL;
}

static inline UiCommand* commandAt(UiCommandRegistry* list, u8 i) {
    return &list->entries[i];
}

// The command with this name and kind (NULL: none).
static inline UiCommand* findCommand(UiCommandRegistry* list, const char* name, s32 kind) {
    s32 i;
    for (i = 0; i < UNK_800D991C_ENTRIES; i++) {
        UiCommand* e = commandAt(list, i);
        s32 match = FALSE;
        if (strcmp(name, e->name) == 0) {
            match = e->kind == kind;
        }
        if (match) {
            return e;
        }
    }
    return NULL;
}

// Runs the named command's handler with arg (0: no such command).
s32 UiCommandRegistry::run(const char* name, s32 kind, s32 arg) {
    UiCommand* e = findCommand(this, name, kind);
    if (e != NULL) {
        e->handler(arg);
        return 1;
    }
    return 0;
}

UiCommand* UiCommandRegistry::find(const char* name, s32 kind) {
    s32 i;
    for (i = 0; i < UNK_800D991C_ENTRIES; i++) {
        UiCommand* e = commandAt(this, i);
        s32 match = FALSE;
        if (strcmp(name, e->name) == 0) {
            match = e->kind == kind;
        }
        if (match) {
            return e;
        }
    }
    return NULL;
}

// The next command slot (the count, up to 0x6F).
u8 UiCommandRegistry::nextSlot() {
    if (count < 0x6F) {
        count++;
    }
    return count;
}

// Sets the key and the handler it selects.
void UiCommand::setKey(s32 key) {
    u8 i;
    this->key = key;
    for (i = 0; i < 41; i++) {
        if (gUiCommandHandlers[i].key == key) {
            handler = gUiCommandHandlers[i].handler;
        }
    }
}

void UiCommand::setKind(s32 kind) {
    this->kind = kind;
}

void UiCommand::setName(const char* name) {
    strcpy(this->name, name);
}

// Handler of the LDB_SetDifficulty key.
#ifdef NON_MATCHING
void UiCmd_SetDifficulty(u32 arg) {  // differs: v0/v1 swapped in the modulo
    gGameSettings->setDifficulty(arg % 3);
    gGameSubContext->updateUnlockedLevels();
}
#else
INCLUDE_ASM("src/seg2/ui_commands", UiCmd_SetDifficulty);
#endif

// Turns the focused cheat of the "Codes" list on or off.
void UiCmd_ToggleCheatList() {
    CheatCodes* cheats = gCheatCodes;
    char* name = gUiManager->focus->props->text;
    CheatEntry* e = cheats->findEntry(name);
    if (e != NULL) {
        if (e->enabled != 0) {
            e->enabled = 0;
        } else {
            e->enabled = 1;
        }
        cheats->findCheatByName(name)->apply(e->enabled);
    }
}

// Moves the focus to the level entry "LE<n>" of the list "LBX1"'s selection.
void UiCmd_OpenLevelEntry() {
    char name[8];
    ObjectNameTable* names = gObjectNameTable;
    sprintf(name, "LE%d", ((UiScrollList*)names->find("LBX1"))->selected + 1);
    UiManager* ui = gUiManager;
    ui->moveFocus((UiElement*)names->find(name));
}

// Returns from the Controller Pak screens to the screen pak_save_menu was opened from.
void UiCmd_ShowPakScreen() {
    UiManager* ui = gUiManager;
    PakSaveMenu* menu = gPakSaveMenu;
    ui->hideScreen();
    ui->showScreen(menu->screen);
}

// Shows the chosen button layout on the option item "CCPT".
void UiCmd_FillLayoutChoice() {
    ObjectRecord_Props2* choice = layoutChoice();
    s32 layout = gGameSubContext->unk130;
    choice->index = layout;
}

#ifdef NON_MATCHING
// differs: the settings pointer is loaded later; registers
// Sets the sliders "SE3" and "SE4" to the throw angle and GameSettings::unk1E.
void UiCmd_FillAngleSliders() {
    GameSettings* settings = gGameSettings;
    MenuSlider* slider = (MenuSlider*)gObjectNameTable->find("SE3");
    slider->setSliderValue(settings->getThrowAngle());
    slider->stepAndPose();
    slider = (MenuSlider*)gObjectNameTable->find("SE4");
    slider->setSliderValue(settings->unk1E);
    slider->stepAndPose();
}
#else
INCLUDE_ASM("src/seg2/ui_commands", UiCmd_FillAngleSliders);
#endif

#ifdef NON_MATCHING
// differs: matches; "SND" is a literal OpenSoundMenu (asm) uses first
// Plays "SND"'s select animation (vfunc75).
void UiCmd_SelectSnd() {
    ((UiElement*)gObjectNameTable->find("SND"))->vfunc75();
}
#else
INCLUDE_ASM("src/seg2/ui_commands", UiCmd_SelectSnd);
#endif

void UiCmd_LoadGame(s32) {
    gPakSaveMenu->loadGame();
}

#ifdef NON_MATCHING
// differs: the mode tests branch the other way; the ROM keeps the menu in a1
// Saves the game (modes 4: a new save, 5: over the old one).
void UiCmd_SaveGame() {
    PakSaveMenu* menu = gPakSaveMenu;
    if (menu->mode == 4) {
        menu->startSave();
    } else if (menu->mode == 5) {
        menu->saveGame();
    }
}
#else
INCLUDE_ASM("src/seg2/ui_commands", UiCmd_SaveGame);
#endif

#ifdef NON_MATCHING
// differs: matches; "SDLM" is shared with asm functions
// Plays "SDLM"'s select animation.
void UiCmd_SelectSdlm() {
    ((UiElement*)gObjectNameTable->find("SDLM"))->vfunc75();
}
#else
INCLUDE_ASM("src/seg2/ui_commands", UiCmd_SelectSdlm);
#endif

#ifdef NON_MATCHING
// differs: the ROM keeps the first element in s1 (frame 0x20)
// "SDLM" idles; "SDSW" turns to it (animation 0xBA).
void UiCmd_ShowSdlm() {
    UiElement* e = (UiElement*)gObjectNameTable->find("SDLM");
    e->playIdleAnim();
    e = (UiElement*)gObjectNameTable->find("SDSW");
    e->playAnim(0xBA);
    e->playSound(0xFF);
}
#else
INCLUDE_ASM("src/seg2/ui_commands", UiCmd_ShowSdlm);
#endif

#ifdef NON_MATCHING
// differs: matches; "SDLS" is shared with asm functions
// Plays "SDLS"'s select animation.
void UiCmd_SelectSdls() {
    ((UiElement*)gObjectNameTable->find("SDLS"))->vfunc75();
}
#else
INCLUDE_ASM("src/seg2/ui_commands", UiCmd_SelectSdls);
#endif

#ifdef NON_MATCHING
// differs: the globals load in another order; "BHB4" is shared with asm functions
// Shows the bonus level's name on "BHB4".
void UiCmd_FillLevelNameB() {
    LevelInfo* level = gLevelTable->levels[gGameSubContext->unkE8];
    strcpy(((ObjectRecord_Props5*)gObjectNameTable->find("BHB4")->props)->caption, level->title);
}
#else
INCLUDE_ASM("src/seg2/ui_commands", UiCmd_FillLevelNameB);
#endif

#ifdef NON_MATCHING
// differs: draft: the search loop is laid out differently (0x90 vs 0x80)
// Shows the bonus high scores of the shown level, or of the next bonus level.
void UiCmd_RefreshB() {
    u32 i = gGameSubContext->unkE8;
    LevelInfo** levels = gLevelTable->levels;
    u32 last = gLevelTable->count - 1;
    while (levels[i]->kind == 0 || i >= last) {
        i++;
        if (i >= last) {
            i = 0;
        }
    }
    gGameSubContext->unkE8 = i;
    UiCmd_FillHighScoresB();
    UiCmd_FillLevelNameB();
}
#else
INCLUDE_ASM("src/seg2/ui_commands", UiCmd_RefreshB);
#endif

#ifdef NON_MATCHING
// differs: draft: the search loop is laid out differently (0x90 vs 0x84)
// Shows the normal high scores of the shown level, or of the next normal level.
void UiCmd_RefreshN() {
    u32 i = gGameSubContext->unkE8;
    LevelInfo** levels = gLevelTable->levels;
    u32 last = gLevelTable->count - 1;
    while (levels[i]->kind != 0 || i >= last) {
        i++;
        if (i >= last) {
            i = 0;
        }
    }
    gGameSubContext->unkE8 = i;
    UiCmd_FillHighScoresN();
    UiCmd_FillLevelNameN();
}
#else
INCLUDE_ASM("src/seg2/ui_commands", UiCmd_RefreshN);
#endif

// Adds a name to a high-score table of ten unless it is there: into the first empty slot.
void HighScore_AddName(HighScoreEntry* table, const char* name) {
    s32 found = FALSE;
    s32 i = 0;
    HighScoreEntry* e = table;
    do {
        if (strcmp(e->name, name) == 0) {
            found = TRUE;
        }
        i++;
        e++;
    } while (i < 10 && !found);
    i = 0;
    if (!found) {
        s32 done = FALSE;
        while (!done) {
            if (i >= 10) {
                break;
            }
            if (table[i].name[0] == '\0') {
                strcpy(table[i].name, name);
                done = TRUE;
            }
            i++;
        }
    }
}

// qsort order of high-score entries: higher scores first.
int HighScore_Compare(const void* a, const void* b) {
    HighScoreEntry x = *(HighScoreEntry*)a;
    HighScoreEntry y = *(HighScoreEntry*)b;
    if (x.score < y.score) {
        return 1;
    }
    if (x.score == y.score) {
        return 0;
    }
    return -1;
}

#ifdef NON_MATCHING
// differs: matches; "GWC4" and "%d" sit earlier in the ROM (literals of a helper and of FillScoreScreen)
// Shows the sum of the levels' best scores on "GWC4".
void UiCmd_FillTotalScore() {
    char text[16];
    ObjectRecord_Props5* props = (ObjectRecord_Props5*)gObjectNameTable->find("GWC4")->props;
    sprintf(text, "%d", gLevelTable->getTotalBestScore());
    strcpy(props->caption, text);
}
#else
INCLUDE_ASM("src/seg2/ui_commands", UiCmd_FillTotalScore);
#endif

#ifdef NON_MATCHING
// differs: the ROM keeps the first element in s1 (frame 0x20)
// "SDLS" idles; "SDSW" turns to it (animation 0xBB).
void UiCmd_ShowSdls() {
    UiElement* e = (UiElement*)gObjectNameTable->find("SDLS");
    e->playIdleAnim();
    e = (UiElement*)gObjectNameTable->find("SDSW");
    e->playAnim(0xBB);
    e->playSound(0xFF);
}
#else
INCLUDE_ASM("src/seg2/ui_commands", UiCmd_ShowSdls);
#endif

// Handler of the LDB_SetMusicVolume key: the music volume.
void UiCmd_SetMusicVolume(u8 volume) {
    gGameSettings->setMusicVolume(volume);
    gMusicPlayer->setVolume(volume);
}

// Leaves the sound menu: stops the focused slider and the sound effects, returns to the screen
// the menu came from.
void UiCmd_LeaveSoundMenu() {
    ((MenuSlider*)gUiManager->focus)->step = 0;
    gSfxPlayer->stopAll();
    char* back = gUiManager->screen->unk150;
    if (back[0] != '\0') {
        gUiManager->hideScreen();
        gUiManager->showScreen(back);
    }
}

// Handler: the sound effects' volume.
void UiCmd_SetSfxVolume(u8 volume) {
    gGameSettings->setSfxVolume(volume);
    gSfxPlayer->setVolume(volume);
    gUiManager->focus->playSound(0x105);
}

#ifdef NON_MATCHING
// differs: draft: stores scheduled differently (0xB0 vs 0xC0)
// Counts the front end's idle time down by `dt`; at 0 starts the attract demo on the second
// level of the table (the level select's "LV1").
void UiCmd_CountdownToDemo(s32 dt) {
    char base[8];
    char name[0x80];
    GameSubContext* sub = gGameSubContext;
    s32 left = sub->unk5BC - dt;
    sub->unk5BC = left;
    if (left <= 0) {
        Name8_ToBaseName(base, gLevelTable->levels[1]->name);
        Name8_ToString(name, base);
        strcpy(sub->unk16C, name);
        sub->unk5C4 = 1;
        sub->unk5BC = 10000;
        sub->levelIndex = 1;
        strcpy(sub->unk17C, name);
        strcpy(sub->unk110, "LV1");
        sub->unk178 = 1;
        gRouteMap->loadHouses();
    }
}
#else
INCLUDE_ASM("src/seg2/ui_commands", UiCmd_CountdownToDemo);
#endif

void UiCmd_ResetAttract(s32) {
    GameSubContext* sub = gGameSubContext;
    sub->unk5BC = 30000;
    sub->unk5B8 = 1;
    sub->unk5C0 = 0;
    sub->unk5C4 = 0;
    sub->unk168 = 0;
    sub->unk164 = 0;
}

void UiCommandRegistry::resetIdleTimer() {
    gGameSubContext->unk5BC = 30000;
}

void func_800D966C(s32) {
    gGameSubContext->unk5C8 = 1;
}

// Plays music track 0x1E (unless it is the current one).
void UiCmd_PlayCreditsMusic(s32) {
    GameSubContext* sub = gGameSubContext;
    if (sub->currentSong != 0x1E) {
        sub->currentSong = 0x1E;
        gMusicPlayer->play(SONG_CREDITS, 1);
    }
}

// Plays music track 0x1D (unless it is the current one).
void UiCmd_PlayTallyMusic(s32) {
    GameSubContext* sub = gGameSubContext;
    if (sub->currentSong != 0x1D) {
        sub->currentSong = 0x1D;
        gMusicPlayer->play(SONG_TALLY, 1);
    }
}

// Plays music track 0x1C (unless it is the current one).
void UiCmd_PlayMainUiMusic(s32) {
    GameSubContext* sub = gGameSubContext;
    if (sub->currentSong != 0x1C) {
        sub->currentSong = 0x1C;
        gMusicPlayer->play(SONG_MAINUI, 1);
    }
}

// Shows the Controller Pak menu's ("MCB0") delete buttons.
void UiCmd_ShowPakDelete() {
    pakMenu()->showDeleteButtons();
}

// Sets the UI's result to 0x2F.
void func_800D9770() {
    gUiManager->result = 0x2F;
}

// Deletes the Controller Pak menu's chosen note.
void UiCmd_PakDelete() {
    pakMenu()->deleteNote();
}

// Aborts the Controller Pak menu's delete.
void UiCmd_PakAbortDelete() {
    pakMenu()->abortDelete();
}

#ifdef NON_MATCHING
// differs: the second copy of the context pointer is not kept (0x80 vs 0x8C)
// Leaves the front end: result 0x4E when already in state 1, else on to state 1 (6 without
// unk5B4, 5 without unk11C).
void UiCmd_LeaveFrontEnd() {
    GameSubContext* sub = gGameSubContext;
    GameSubContext* s = sub;
    if (sub->getState() == 1) {
        gUiManager->result = 0x4E;
        return;
    }
    sub->unk100 = 1;
    sub->setNextState(1);
    if (sub->unk5B4 == 0) {
        sub->setNextState(6);
    }
    if (s->unk11C == 0) {
        s->setNextState(5);
    }
}
#else
INCLUDE_ASM("src/seg2/ui_commands", UiCmd_LeaveFrontEnd);
#endif

void func_800D9870(u8 value) {
    gGameSettings->unk1E = value;
}

void UiCmd_SetThrowAngle(u8 value) {
    gGameSettings->unk1D = value;
}

void UiCommandRegistry::clearFlag() {
    unk8C4 = 0;
}

UiCommandRegistry::~UiCommandRegistry() {
    gUiCommandRegistry = NULL;
}

UiCommandRegistry::UiCommandRegistry() : count(0) {
    gUiCommandRegistry = this;
}

// The linker filled the rest of the word after the TU's last literal ("LE%d") with junk.
#if defined(VERSION_PAL)
RODATA_JUNK("0x00, 0x00, 0x00");
#else
RODATA_JUNK("0x45, 0x00, 0x00");
#endif
