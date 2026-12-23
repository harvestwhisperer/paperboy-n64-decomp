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
#include "ids/tokens/ldb.h"
#include "ids/levels.h"
#include "ids/tokens/obb.h"

HeadlineDb* gHeadlineDb = NULL;
PakSaveMenu* gPakSaveMenu = NULL;
s8 gNextLevelIndex = -1;
s32 D_8012795C = 0;
s32 gLockedLevelTimer = 0;
s32 gCoinsNeededTimer = 0;
char gNextLevelName[8] = "NULL";
UiCommandRegistry* gUiCommandRegistry = NULL;

// The handlers of the command keys.
UiCommand_Handler gUiCommandHandlers[41] = {
    { LDB_SetSfxVolume, (void (*)(s32))UiCmd_SetSfxVolume },
    { LDB_SetMusicVolume, (void (*)(s32))UiCmd_SetMusicVolume },
    { LDB_LeaveSoundMenu, (void (*)(s32))UiCmd_LeaveSoundMenu },
    { LDB_SetDifficulty, (void (*)(s32))UiCmd_SetDifficulty },
    { LDB_ToggleCheatList, (void (*)(s32))UiCmd_ToggleCheatList },
    { LDB_ShowControls, (void (*)(s32))UiCmd_ShowControls },
    { LDB_ShowSdls, (void (*)(s32))UiCmd_ShowSdls },
    { LDB_SelectSdls, (void (*)(s32))UiCmd_SelectSdls },
    { LDB_ShowSdlm, (void (*)(s32))UiCmd_ShowSdlm },
    { LDB_SelectSdlm, (void (*)(s32))UiCmd_SelectSdlm },
    { LDB_OpenSoundMenu, (void (*)(s32))UiCmd_OpenSoundMenu },
    { LDB_SelectSnd, (void (*)(s32))UiCmd_SelectSnd },
    { LDB_SaveGame, (void (*)(s32))UiCmd_SaveGame },
    { LDB_LoadGame, (void (*)(s32))UiCmd_LoadGame },
    { LDB_FillTotalScore, (void (*)(s32))UiCmd_FillTotalScore },
    { LDB_FillScoreScreen, (void (*)(s32))UiCmd_FillScoreScreen },
    { LDB_RefreshN, (void (*)(s32))UiCmd_RefreshN },
    { LDB_FillHighScoresO, (void (*)(s32))UiCmd_FillHighScoresO },
    { LDB_RefreshB, (void (*)(s32))UiCmd_RefreshB },
    { LDB_NextLevelB, (void (*)(s32))UiCmd_NextLevelB },
    { LDB_PrevLevelB, (void (*)(s32))UiCmd_PrevLevelB },
    { LDB_NextLevelN, (void (*)(s32))UiCmd_NextLevelN },
    { LDB_PrevLevelN, (void (*)(s32))UiCmd_PrevLevelN },
    { LDB_ResetAttract, (void (*)(s32))UiCmd_ResetAttract },
    { LDB_CountdownToDemo, (void (*)(s32))UiCmd_CountdownToDemo },
    { LDB_SkipMovie, (void (*)(s32))UiCmd_SkipMovie },
    { LDB_PlayMainUiMusic, (void (*)(s32))UiCmd_PlayMainUiMusic },
    { LDB_PlayTallyMusic, (void (*)(s32))UiCmd_PlayTallyMusic },
    { LDB_PlayCreditsMusic, (void (*)(s32))UiCmd_PlayCreditsMusic },
    { LDB_LeaveFrontEnd, (void (*)(s32))UiCmd_LeaveFrontEnd },
    { LDB_ShowPakDelete, (void (*)(s32))UiCmd_ShowPakDelete },
    { LDB_PakAbortDelete, (void (*)(s32))UiCmd_PakAbortDelete },
    { LDB_PakDelete, (void (*)(s32))UiCmd_PakDelete },
    { LDB_GoNextScreen, (void (*)(s32))UiCmd_GoNextScreen },
    { LDB_ReturnToLevelSelect, (void (*)(s32))UiCmd_ReturnToLevelSelect },
    { LDB_SetThrowAngle, (void (*)(s32))UiCmd_SetThrowAngle },
    { LDB_SetTurnSensitivity, (void (*)(s32))UiCmd_SetTurnSensitivity },
    { LDB_FillAngleSliders, (void (*)(s32))UiCmd_FillAngleSliders },
    { LDB_FillLayoutChoice, (void (*)(s32))UiCmd_FillLayoutChoice },
    { LDB_OpenLevelEntry, (void (*)(s32))UiCmd_OpenLevelEntry },
    { LDB_ShowPakScreen, (void (*)(s32))UiCmd_ShowPakScreen },
};

// An unused "NULL" of a header's inline function.
static inline const char* nullName() {
    return "NULL";
}

static inline TextRenderer* textRenderer() {
    return gTextRenderer;
}

static inline ObjectNameTable* itemNames() {
    return gObjectNameTable;
}

static inline GameSubContext* subContext() {
    return gGameSubContext;
}

static inline LevelTable* levelTable() {
    return gLevelTable;
}

// strcpy as a call, also for a literal.
static inline void setText(char* out, const char* s) {
    strcpy(out, s);
}

// The screen item with a name.
static inline GameObject* item(const char* name) {
    return itemNames()->find(name);
}

// The Controller Pak menu's element (its name is the TU's first literal).
static inline ControllerPakMenu* pakMenu() {
    return (ControllerPakMenu*)gObjectNameTable->find("MCB0");
}

static inline UiCommand* commandAt(UiCommandRegistry* list, u8 i) {
    return &list->entries[i];
}

UiCommandRegistry::UiCommandRegistry() : count(0) {
    gUiCommandRegistry = this;
}

UiCommandRegistry::~UiCommandRegistry() {
    gUiCommandRegistry = NULL;
}

void UiCommandRegistry::clearCommandCount() {
    commandCount = 0;
}

void UiCmd_SetThrowAngle(u8 value) {
    gGameSettings->throwAngle = value;
}

void UiCmd_SetTurnSensitivity(u8 value) {
    gGameSettings->turnSensitivity = value;
}

// Leaves the front end: result 0x4E when already in state 1, else on to state 1 (6 without
// skipCinemas, 5 without useFrontEnd).
void UiCmd_LeaveFrontEnd() {
    GameSubContext* sub = gGameSubContext;
    GameSubContext* s = sub;
    if (sub->getState() == 1) {
        gUiManager->result = 0x4E;
        return;
    }
    sub->stateDone = 1;
    sub->setNextState(1);
    if (sub->skipCinemas == 0) {
        sub->setNextState(6);
    }
    if (s->useFrontEnd == 0) {
        s->setNextState(5);
    }
}

// Aborts the Controller Pak menu's delete.
void UiCmd_PakAbortDelete() {
    pakMenu()->abortDelete();
}

// Deletes the Controller Pak menu's chosen note.
void UiCmd_PakDelete() {
    pakMenu()->deleteNote();
}

// Sets the UI's result to 0x2F.
void UiCmd_ReturnToLevelSelect() {
    gUiManager->result = 0x2F;
}

// Shows the Controller Pak menu's ("MCB0") delete buttons.
void UiCmd_ShowPakDelete() {
    pakMenu()->showDeleteButtons();
}

// Leaves the focused item and enters the next screen: "NGGO" after a "DID1".."DID3" screen, else
// "GMWM".
void UiCmd_GoNextScreen() {
    UiManager* ui = gUiManager;
    ObjectNameTable* names = gObjectNameTable;
    UiElement* e = ui->focus;
    e->focusOut();
    e = ui->prevScreen;
    if (e != NULL && (strcmp(e->getProps()->names[UI_LINK_NAME], "DID1") == 0 || strcmp(e->getProps()->names[UI_LINK_NAME], "DID2") == 0
                || strcmp(e->getProps()->names[UI_LINK_NAME], "DID3") == 0)) {
        e = (UiElement*)names->find("NGGO");
    } else {
        e = (UiElement*)names->find("GMWM");
    }
    ui->enterScreen(e);
    e->playSound(0xFF);
}

// Plays music track 0x1C (unless it is the current one).
void UiCmd_PlayMainUiMusic(s32) {
    GameSubContext* sub = gGameSubContext;
    if (sub->currentSong != SONG_MAINUI) {
        sub->currentSong = SONG_MAINUI;
        gMusicPlayer->play(SONG_MAINUI, 1);
    }
}

// Plays music track 0x1D (unless it is the current one).
void UiCmd_PlayTallyMusic(s32) {
    GameSubContext* sub = gGameSubContext;
    if (sub->currentSong != SONG_TALLY) {
        sub->currentSong = SONG_TALLY;
        gMusicPlayer->play(SONG_TALLY, 1);
    }
}

// Plays music track 0x1E (unless it is the current one).
void UiCmd_PlayCreditsMusic(s32) {
    GameSubContext* sub = gGameSubContext;
    if (sub->currentSong != SONG_CREDITS) {
        sub->currentSong = SONG_CREDITS;
        gMusicPlayer->play(SONG_CREDITS, 1);
    }
}

void UiCmd_SkipMovie(s32) {
    gGameSubContext->skipMovie = 1;
}

void UiCommandRegistry::resetIdleTimer() {
    gGameSubContext->idleTimer = 30000;
}

void UiCmd_ResetAttract(s32) {
    GameSubContext* sub = gGameSubContext;
    sub->idleTimer = 30000;
    sub->unk5B8 = 1;
    sub->unk5C0 = 0;
    sub->demoRequested = 0;
    sub->playingDemo = 0;
    sub->recordingDemo = 0;
}

// Sets the level select's item of the demo.
static inline void setLevelItem(GameSubContext* sub, const char* name) {
    strcpy(sub->levelSignName, name);
}

// Counts the front end's idle time down by `dt`; at 0 starts the attract demo on the second
// level of the table (the level select's "LV1").
void UiCmd_CountdownToDemo(s32 dt) {
    char base[8];
    char name[128];
    GameSubContext* sub = gGameSubContext;
    s32 left = sub->idleTimer - dt;
    sub->idleTimer = left;
    if (left <= 0) {
        char* level = base;
        Name8_ToBaseName(level, gLevelTable->levels[1]->name);
        Name8_ToString(name, level);
        strcpy(sub->demoName, name);
        sub->demoRequested = 1;
        sub->idleTimer = 10000;
        sub->levelIndex = 1;
        strcpy(sub->levelName, name);
        setLevelItem(sub, "LV1");
        sub->frontEndScreen = 1;
        gRouteMap->loadHouses();
    }
}

// Handler: the sound effects' volume.
void UiCmd_SetSfxVolume(u8 volume) {
    gGameSettings->setSfxVolume(volume);
    gSfxPlayer->setVolume(volume);
    gUiManager->focus->playSound(0x105);
}

// Leaves the sound menu: stops the focused slider and the sound effects, returns to the screen
// the menu came from.
void UiCmd_LeaveSoundMenu() {
    ((MenuSlider*)gUiManager->focus)->step = 0;
    gSfxPlayer->stopAll();
    char* back = gUiManager->screen->callerName;
    if (back[0] != '\0') {
        gUiManager->hideScreen();
        gUiManager->showScreen(back);
    }
}

// Handler of the LDB_SetMusicVolume key: the music volume.
void UiCmd_SetMusicVolume(u8 volume) {
    gGameSettings->setMusicVolume(volume);
    gMusicPlayer->setVolume(volume);
}

// "SDLS" idles; "SDSW" turns to it (animation 0xBB).
void UiCmd_ShowSdls() {
    UiElement* e = (UiElement*)gObjectNameTable->find("SDLS");
    DEBUG_ASSERT(e != NULL);
    e->playIdleAnim();
    e = (UiElement*)gObjectNameTable->find("SDSW");
    DEBUG_ASSERT(e != NULL);
    e->playAnim(OBB_AS_FX);
    e->playSound(0xFF);
}

// Shows the sum of the levels' best scores on "GWC4".
void UiCmd_FillTotalScore() {
    char text[16];
    ObjectRecord_Props5* props = (ObjectRecord_Props5*)gObjectNameTable->find("GWC4")->props;
    sprintf(text, "%d", gLevelTable->getTotalBestScore());
    strcpy(props->caption, text);
}

// Fills the score screen: the level's name ("YSC1"), the round's score ("YSC3") and the
// player's name ("YSC4").
void UiCmd_FillScoreScreen() {
    char level[8];
    char score[16];
    ObjectRecord_Props5* props = (ObjectRecord_Props5*)gObjectNameTable->find("YSC1")->props;
    Name8_Copy(level, gGameSubContext->levelName);
    strcpy(props->caption, gLevelTable->find(level)->title);
    props = (ObjectRecord_Props5*)gObjectNameTable->find("YSC3")->props;
    LevelTable* levels = gLevelTable;
    sprintf(score, "%d", levels->score + levels->getExtraScore());
    strcpy(props->caption, score);
    GameObject* name = gObjectNameTable->find("YSC4");
    strcpy(((ObjectRecord_Props5*)name->props)->caption, gGameSettings->name);
    name->playSound(0xFA);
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
    if (!found) {
        i = 0;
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
    ObjectRecord_Props5* props;
    LevelRecord* rec;
    u32 i;
    u32 level;
    u32 n;

    LevelRecord* records = gGameSubContext->levelRecords;
    for (i = 0; i < 5; i++) {
        totals[i].score = 0;
        totals[i].unk4 = -1;
        totals[i].name[0] = '\0';
    }
    for (level = 0; level < LEVEL_COUNT; level++) {
        rec = &records[level];
        for (i = 0; i < 5; i++) {
            if (rec->entries[(u8)i].score != 0) {
                char* name = rec->entries[(u8)i].name;
                HighScore_AddName(totals, name);
            }
        }
    }
    for (n = 0; n < 5; n++) {
        for (level = 0; level < LEVEL_COUNT; level++) {
            rec = &records[level];
            u32 best = 0;
            for (i = 0; i < 5; i++) {
                if (strcmp(rec->entries[(u8)i].name, totals[n].name) == 0) {
                    u32 score = rec->entries[(u8)i].score;
                    if (best < score) {
                        best = score;
                    }
                }
            }
            totals[n].score += best;
        }
    }
    qsort(totals, 5, sizeof(HighScoreEntry), HighScore_Compare);
    for (i = 0; i < 5; i++) {
        GameObject* e = gObjectNameTable->find(scoreItems[i]);
        props = (ObjectRecord_Props5*)e->props;
        sprintf(text, "%06d", totals[i].score);
        strcpy(props->caption, text);
    }
    for (i = 0; i < 5; i++) {
        GameObject* e = gObjectNameTable->find(nameItems[i]);
        props = (ObjectRecord_Props5*)e->props;
        if (totals[i].name[0] == '\0') {
            setText(props->caption, "NONE");
        } else {
            setText(props->caption, totals[i].name);
        }
    }
}

// Fills the high-score screen of the shown normal level ("NHT1".."NHT5" the names or "NONE",
// "NHT6".."NHTA" the scores).
void UiCmd_FillHighScoresN() {
    const char* nameItems[5] = { "NHT1", "NHT2", "NHT3", "NHT4", "NHT5" };
    const char* scoreItems[5] = { "NHT6", "NHT7", "NHT8", "NHT9", "NHTA" };
    char text[16];
    ObjectRecord_Props5* props;
    u32 i;

    LevelRecord* rec = &gGameSubContext->levelRecords[gGameSubContext->highScoreLevel];
    for (i = 0; i < 5; i++) {
        GameObject* e = gObjectNameTable->find(scoreItems[i]);
        props = (ObjectRecord_Props5*)e->props;
        sprintf(text, "%06d", rec->entries[(u8)i].score);
        strcpy(props->caption, text);
    }
    for (i = 0; i < 5; i++) {
        GameObject* e = gObjectNameTable->find(nameItems[i]);
        props = (ObjectRecord_Props5*)e->props;
        if (rec->entries[(u8)i].score == 0) {
            setText(props->caption, "NONE");
        } else {
            strcpy(props->caption, rec->entries[(u8)i].name);
        }
    }
}

// Fills the high-score screen of the shown bonus level ("BHT1".."BHT5" the names, "BHT6".."BHTA"
// the scores).
void UiCmd_FillHighScoresB() {
    const char* nameItems[5] = { "BHT1", "BHT2", "BHT3", "BHT4", "BHT5" };
    const char* scoreItems[5] = { "BHT6", "BHT7", "BHT8", "BHT9", "BHTA" };
    char text[16];
    ObjectRecord_Props5* props;
    u32 i;

    LevelRecord* rec = &gGameSubContext->levelRecords[gGameSubContext->highScoreLevel];
    for (i = 0; i < 5; i++) {
        GameObject* e = gObjectNameTable->find(scoreItems[i]);
        props = (ObjectRecord_Props5*)e->props;
        sprintf(text, "%06d", rec->entries[(u8)i].score);
        strcpy(props->caption, text);
    }
    for (i = 0; i < 5; i++) {
        GameObject* e = gObjectNameTable->find(nameItems[i]);
        props = (ObjectRecord_Props5*)e->props;
        strcpy(props->caption, rec->entries[(u8)i].name);
    }
}

// Shows the normal high scores of the shown level, or of the next normal level.
void UiCmd_RefreshN() {
    u32 i = gGameSubContext->highScoreLevel;
    u32 last = gLevelTable->count - 1;
    LevelInfo** levels = gLevelTable->levels;
    while (1) {
        if (levels[i]->kind == 0 && i < last) {
            break;
        }
        i++;
        if (i >= last) {
            i = 0;
        }
    }
    gGameSubContext->highScoreLevel = i;
    UiCmd_FillHighScoresN();
    UiCmd_FillLevelNameN();
}

// Shows the bonus high scores of the shown level, or of the next bonus level.
void UiCmd_RefreshB() {
    u32 i = gGameSubContext->highScoreLevel;
    u32 last = gLevelTable->count - 1;
    LevelInfo** levels = gLevelTable->levels;
    while (1) {
        if (levels[i]->kind != 0 && i < last) {
            break;
        }
        i++;
        if (i >= last) {
            i = 0;
        }
    }
    gGameSubContext->highScoreLevel = i;
    UiCmd_FillHighScoresB();
    UiCmd_FillLevelNameB();
}

// Steps the bonus high-score screen to the next bonus level (kind != 0), wrapping.
void UiCmd_NextLevelB() {
    LevelTable* table = gLevelTable;
    u32 i = gGameSubContext->highScoreLevel;
    i++;
    u32 count = table->count;
    u32 last = count - 1;
    if (i >= last) {
        i = 0;
    }
    LevelInfo** levels = table->levels;
    while (1) {
        if (levels[i]->kind != 0 && i < last) {
            break;
        }
        i++;
        if (i >= last) {
            i = 0;
        }
    }
    gGameSubContext->highScoreLevel = i;
    LevelInfo* level = table->levels[i];
    strcpy(((ObjectRecord_Props5*)gObjectNameTable->find("BHB4")->props)->caption, level->title);
    UiElement* arrow = (UiElement*)gObjectNameTable->find("BHAR");
    arrow->select();
    arrow->playSound(0xED);
    UiCmd_FillLevelNameB();
    UiCmd_FillHighScoresB();
}

// Shows the bonus level's name on "BHB4".
void UiCmd_FillLevelNameB() {
    ObjectNameTable* names = gObjectNameTable;
    GameSubContext* sub = gGameSubContext;
    LevelTable* table = gLevelTable;
    LevelInfo* level = table->levels[sub->highScoreLevel];
    strcpy(((ObjectRecord_Props5*)names->find("BHB4")->props)->caption, level->title);
}

// Shows the normal level's name on "NHB4" (and draws it once on "DUMY").
void UiCmd_FillLevelNameN() {
    char name[32];
    LevelInfo* level = levelTable()->levels[subContext()->highScoreLevel];
    ObjectRecord_Props5* props = (ObjectRecord_Props5*)item("NHB4")->props;
    strcpy(name, level->title);
    char* text = name;
    strcpy(props->caption, text);
    GameObject* dummy = item("DUMY");
    textRenderer()->drawShadowed(text, dummy, 0.0f, 0.0f, 1.5f);
}

// Steps the bonus high-score screen to the previous bonus level, wrapping.
void UiCmd_PrevLevelB() {
    LevelTable* table = gLevelTable;
    s32 i = gGameSubContext->highScoreLevel;
    i--;
    u32 count = table->count;
    u32 last = count - 1;
    if (i < 0) {
        i = count - 2;
    }
    LevelInfo** levels = table->levels;
    while (1) {
        if (levels[i]->kind != 0 && i >= 0) {
            break;
        }
        i--;
        if (i < 0) {
            i = last - 1;
        }
    }
    gGameSubContext->highScoreLevel = i;
    LevelInfo* level = table->levels[i];
    strcpy(((ObjectRecord_Props5*)gObjectNameTable->find("BHB4")->props)->caption, level->title);
    UiElement* arrow = (UiElement*)gObjectNameTable->find("BHAL");
    arrow->select();
    arrow->playSound(0xED);
    UiCmd_FillLevelNameB();
    UiCmd_FillHighScoresB();
}

// Steps the normal high-score screen to the next normal level (kind 0), wrapping.
void UiCmd_NextLevelN() {
    LevelTable* table = gLevelTable;
    u32 i = gGameSubContext->highScoreLevel;
    i++;
    u32 count = table->count;
    u32 last = count - 1;
    if (i >= last) {
        i = 0;
    }
    LevelInfo** levels = table->levels;
    while (1) {
        if (levels[i]->kind == 0 && i < last) {
            break;
        }
        i++;
        if (i >= last) {
            i = 0;
        }
    }
    gGameSubContext->highScoreLevel = i;
    LevelInfo* level = table->levels[i];
    strcpy(((ObjectRecord_Props5*)gObjectNameTable->find("NHB4")->props)->caption, level->title);
    UiElement* arrow = (UiElement*)gObjectNameTable->find("NHAR");
    arrow->select();
    UiCmd_FillLevelNameN();
    UiCmd_FillHighScoresN();
}

// Steps the normal high-score screen to the previous normal level, wrapping.
void UiCmd_PrevLevelN() {
    LevelTable* table = gLevelTable;
    s32 i = gGameSubContext->highScoreLevel;
    i--;
    u32 count = table->count;
    u32 last = count - 1;
    if (i < 0) {
        i = count - 2;
    }
    LevelInfo** levels = table->levels;
    while (1) {
        if (levels[i]->kind == 0 && i >= 0) {
            break;
        }
        i--;
        if (i < 0) {
            i = last - 1;
        }
    }
    gGameSubContext->highScoreLevel = i;
    LevelInfo* level = table->levels[i];
    strcpy(((ObjectRecord_Props5*)gObjectNameTable->find("NHB4")->props)->caption, level->title);
    UiElement* arrow = (UiElement*)gObjectNameTable->find("NHAL");
    arrow->select();
    UiCmd_FillLevelNameN();
    UiCmd_FillHighScoresN();
}

// Plays "SDLS"'s select animation.
void UiCmd_SelectSdls() {
    ((UiElement*)gObjectNameTable->find("SDLS"))->playSelectAnim();
}

// "SDLM" idles; "SDSW" turns to it (animation 0xBA).
void UiCmd_ShowSdlm() {
    UiElement* e = (UiElement*)gObjectNameTable->find("SDLM");
    DEBUG_ASSERT(e != NULL);
    e->playIdleAnim();
    e = (UiElement*)gObjectNameTable->find("SDSW");
    DEBUG_ASSERT(e != NULL);
    e->playAnim(OBB_AS_MUSIC);
    e->playSound(0xFF);
}

// Plays "SDLM"'s select animation.
void UiCmd_SelectSdlm() {
    ((UiElement*)gObjectNameTable->find("SDLM"))->playSelectAnim();
}

// Saves the game (modes 4: a new save, 5: over the old one).
void UiCmd_SaveGame() {
    PakSaveMenu* menu = gPakSaveMenu;
    PakSaveMenu* m = menu;
    if (menu->mode == 4) {
        menu->startSave();
    } else if (menu->mode == 5) {
        m->saveGame();
    }
}

void UiCmd_LoadGame(s32) {
    gPakSaveMenu->loadGame();
}

// Plays "SND"'s select animation.
void UiCmd_SelectSnd() {
    ((UiElement*)gObjectNameTable->find("SND"))->playSelectAnim();
}

// Sets the sliders "SE3" and "SE4" to the throw angle and GameSettings::turnSensitivity.
void UiCmd_FillAngleSliders() {
    GameSettings* settings = gGameSettings;
    MenuSlider* slider = (MenuSlider*)gObjectNameTable->find("SE3");
    DEBUG_ASSERT(slider != NULL);
    slider->setSliderValue(settings->getThrowAngle());
    slider->stepAndPose();
    slider = (MenuSlider*)gObjectNameTable->find("SE4");
    DEBUG_ASSERT(slider != NULL);
    slider->setSliderValue(settings->turnSensitivity);
    slider->stepAndPose();
}

// Opens the sound menu: "SND" idles, "SDSW" turns (animation 0xB9), the sliders "SDSE" and
// "SDM" take the effects and music volumes.
void UiCmd_OpenSoundMenu() {
    UiElement* e = (UiElement*)gObjectNameTable->find("SND");
    DEBUG_ASSERT(e != NULL);
    e->playIdleAnim();
    e = (UiElement*)gObjectNameTable->find("SDSW");
    DEBUG_ASSERT(e != NULL);
    e->playAnim(OBB_AS_POWER);
    GameSettings* settings = gGameSettings;
    MenuSlider* slider = (MenuSlider*)gObjectNameTable->find("SDSE");
    DEBUG_ASSERT(slider != NULL);
    slider->setSliderValue(settings->sfxVolume);
    slider->stepAndPose();
    slider = (MenuSlider*)gObjectNameTable->find("SDM");
    DEBUG_ASSERT(slider != NULL);
    slider->setSliderValue(settings->musicVolume);
    slider->stepAndPose();
    e->playSound(0xFF);
}

// Shows the chosen button layout on the option item "CCPT".
void UiCmd_FillLayoutChoice() {
    ObjectRecord_Props2* choice = (ObjectRecord_Props2*)gObjectNameTable->find("CCPT")->props;
    s32 layout = gGameSubContext->buttonLayout;
    choice->index = layout;
}

// Selects button layout `layout` (0..3) and shows each of the ten buttons' action on its item.
void UiCmd_ShowControls(s32 layout) {
    s32 i;
    s32 action = 0;
    s32 mode = layout;
    gGameSubContext->buttonLayout = mode;
    PlayerInput* input = (PlayerInput*)gInputRouter->handlers[1];
    input->selectLayout();
    InputHandler_Maps maps[3] = { { gButtonLayout, gStickLayout }, { NULL, NULL }, { NULL, NULL } };
    input->setMaps(maps);
    for (i = 0; i < 10; i++) {
        ObjectRecord_Props5* props = (ObjectRecord_Props5*)gObjectNameTable->find(input->getButton(i)->name)->props;
        s32 code = input->getButtonCode(i);
        switch (mode) {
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

// Returns from the Controller Pak screens to the screen pak_save_menu was opened from.
void UiCmd_ShowPakScreen() {
    UiManager* ui = gUiManager;
    PakSaveMenu* menu = gPakSaveMenu;
    ui->hideScreen();
    ui->showScreen(menu->screen);
}

// Moves the focus to the level entry "LE<n>" of the list "LBX1"'s selection.
void UiCmd_OpenLevelEntry() {
    char name[8];
    ObjectNameTable* names = gObjectNameTable;
    sprintf(name, "LE%d", ((UiScrollList*)names->find("LBX1"))->selected + 1);
    UiManager* ui = gUiManager;
    ui->moveFocus((UiElement*)names->find(name));
}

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

// Handler of the LDB_SetDifficulty key.
void UiCmd_SetDifficulty(u32 arg) {
    s32 difficulty = arg % 3;
    gGameSettings->setDifficulty(difficulty);
    gGameSubContext->updateUnlockedLevels();
}

void UiCommand::setName(const char* name) {
    strcpy(this->name, name);
}

void UiCommand::setKind(s32 kind) {
    this->kind = kind;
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

// The next command slot (the count, up to 0x6F).
u8 UiCommandRegistry::nextSlot() {
    if (count < 111) {
        count++;
    }
    return count;
}

UiCommand* UiCommandRegistry::find(const char* name, s32 kind) {
    s32 i;
    for (i = 0; i < UI_COMMAND_MAX; i++) {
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

// Runs the named command's handler with arg (0: no such command).
s32 UiCommandRegistry::run(const char* name, s32 kind, s32 arg) {
    UiCommand* e = find(name, kind);
    if (e != NULL) {
        e->handler(arg);
        return 1;
    }
    return 0;
}

UiCommand::UiCommand() {
    name[0] = '\0';
    handler = NULL;
}

UiCommand::~UiCommand() {
}

// The linker filled the rest of the word after the TU's last literal ("LE%d") with junk.
#if defined(VERSION_PAL)
RODATA_JUNK("0x00, 0x00, 0x00");
#else
RODATA_JUNK("0x45, 0x00, 0x00");
#endif
