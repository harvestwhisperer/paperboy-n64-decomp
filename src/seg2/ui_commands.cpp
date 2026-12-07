#include "common.h"
#include "types/game.h"
#include "types/sound_front_end.h"
#include "types/ui_command_registry.h"
#include "src/main/music_player.h"
#include "src/seg2/game_settings.h"
#include "src/seg2/ui_commands.h"

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5E60);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5E68);

INCLUDE_ASM("src/seg2/ui_commands", UiCmd_GoNextScreen);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5E98);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5E9C);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5EA4);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5EAC);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5EB4);

INCLUDE_ASM("src/seg2/ui_commands", UiCmd_FillScoreScreen);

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

INCLUDE_ASM("src/seg2/ui_commands", UiCmd_FillHighScoresO);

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

INCLUDE_ASM("src/seg2/ui_commands", UiCmd_FillHighScoresN);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B5FF8);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B600C);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B6014);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B601C);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B6024);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B602C);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B6034);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B6048);

INCLUDE_ASM("src/seg2/ui_commands", UiCmd_FillHighScoresB);

INCLUDE_ASM("src/seg2/ui_commands", UiCmd_NextLevelB);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B6058);

INCLUDE_ASM("src/seg2/ui_commands", UiCmd_FillLevelNameN);

INCLUDE_ASM("src/seg2/ui_commands", UiCmd_PrevLevelB);

INCLUDE_ASM("src/seg2/ui_commands", UiCmd_NextLevelN);

INCLUDE_ASM("src/seg2/ui_commands", UiCmd_PrevLevelN);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B6084);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B608C);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B6090);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B6094);

INCLUDE_ASM("src/seg2/ui_commands", UiCmd_OpenSoundMenu);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B60A4);

INCLUDE_ASM("src/seg2/ui_commands", UiCmd_ShowControls);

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

// Handler 0x6B.
#ifdef NON_MATCHING
void UiCmd_SetDifficulty(u32 arg) {  // differs: v0/v1 swapped in the modulo
    gGameSettings->setDifficulty(arg % 3);
    gGameSubContext->updateUnlockedLevels();
}
#else
INCLUDE_ASM("src/seg2/ui_commands", UiCmd_SetDifficulty);
#endif

INCLUDE_ASM("src/seg2/ui_commands", UiCmd_ToggleCheatList);

INCLUDE_ASM("src/seg2/ui_commands", UiCmd_OpenLevelEntry);

INCLUDE_RODATA("src/seg2/ui_commands", D_800B60B4);

INCLUDE_ASM("src/seg2/ui_commands", UiCmd_ShowPakScreen);

INCLUDE_ASM("src/seg2/ui_commands", UiCmd_FillLayoutChoice);

INCLUDE_ASM("src/seg2/ui_commands", UiCmd_FillAngleSliders);

INCLUDE_ASM("src/seg2/ui_commands", UiCmd_SelectSnd);

void UiCmd_LoadGame(s32) {
    gPakSaveMenu->loadGame();
}

INCLUDE_ASM("src/seg2/ui_commands", UiCmd_SaveGame);

INCLUDE_ASM("src/seg2/ui_commands", UiCmd_SelectSdlm);

INCLUDE_ASM("src/seg2/ui_commands", UiCmd_ShowSdlm);

INCLUDE_ASM("src/seg2/ui_commands", UiCmd_SelectSdls);

INCLUDE_ASM("src/seg2/ui_commands", UiCmd_FillLevelNameB);

INCLUDE_ASM("src/seg2/ui_commands", UiCmd_RefreshB);

INCLUDE_ASM("src/seg2/ui_commands", UiCmd_RefreshN);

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

INCLUDE_ASM("src/seg2/ui_commands", UiCmd_FillTotalScore);

INCLUDE_ASM("src/seg2/ui_commands", UiCmd_ShowSdls);

// Handler 0x69: the music volume.
void UiCmd_SetMusicVolume(u8 volume) {
    gGameSettings->setMusicVolume(volume);
    gMusicPlayer->setVolume(volume);
}

INCLUDE_ASM("src/seg2/ui_commands", UiCmd_LeaveSoundMenu);

INCLUDE_ASM("src/seg2/ui_commands", UiCmd_SetSfxVolume);

INCLUDE_ASM("src/seg2/ui_commands", UiCmd_CountdownToDemo);

void UiCmd_ResetAttract(s32) {
    GameSubContext* sub = gGameSubContext;
    sub->unk5BC = 30000;
    sub->unk5B8 = 1;
    sub->unk5C0 = 0;
    sub->unk5C4 = 0;
    sub->unk168 = 0;
    sub->unk164 = 0;
}

void UiCmd_ResetIdleTimer(s32) {
    gGameSubContext->unk5BC = 30000;
}

void func_800D966C(s32) {
    gGameSubContext->unk5C8 = 1;
}

// Plays music track 0x1E (unless it is the current one).
void UiCmd_PlayMusic1E(s32) {
    GameSubContext* sub = gGameSubContext;
    if (sub->unkF0 != 0x1E) {
        sub->unkF0 = 0x1E;
        gMusicPlayer->play(0x1E, 1);
    }
}

// Plays music track 0x1D (unless it is the current one).
void UiCmd_PlayMusic1D(s32) {
    GameSubContext* sub = gGameSubContext;
    if (sub->unkF0 != 0x1D) {
        sub->unkF0 = 0x1D;
        gMusicPlayer->play(0x1D, 1);
    }
}

// Plays music track 0x1C (unless it is the current one).
void UiCmd_PlayMusic1C(s32) {
    GameSubContext* sub = gGameSubContext;
    if (sub->unkF0 != 0x1C) {
        sub->unkF0 = 0x1C;
        gMusicPlayer->play(0x1C, 1);
    }
}

INCLUDE_ASM("src/seg2/ui_commands", UiCmd_ShowPakDelete);

INCLUDE_ASM("src/seg2/ui_commands", func_800D9770);

INCLUDE_ASM("src/seg2/ui_commands", UiCmd_PakDelete);

INCLUDE_ASM("src/seg2/ui_commands", UiCmd_PakAbortDelete);

INCLUDE_ASM("src/seg2/ui_commands", func_800D97E4);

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
