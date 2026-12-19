#ifndef UI_COMMAND_REGISTRY_H
#define UI_COMMAND_REGISTRY_H

#include "common.h"

#define UI_COMMAND_MAX 0x70

// One named command of UiCommandRegistry: its name, kind, key and the
// handler the key selects from gUiCommandHandlers (ui_commands's table of 41 handlers).
class UiCommand {
  public:
    /* 0x00 */ char name[8];
    /* 0x08 */ s32 kind;
    /* 0x0C */ s32 key;
    /* 0x10 */ void (*handler)(s32 arg);

    ~UiCommand();
    UiCommand();
    void setKey(s32 key);
    void setKind(s32 kind);
    void setName(const char* name);
};
SIZE_ASSERT(UiCommand, 0x14);

// One handler of the table gUiCommandHandlers.
struct UiCommand_Handler {
    /* 0x0 */ s32 key;
    /* 0x4 */ void (*handler)(s32 arg);
};
SIZE_ASSERT(UiCommand_Handler, 0x8);

// ui_commands's 0x8D8-byte object every game state makes (its one
// instance gUiCommandRegistry): the UI's named commands (up to 0x70), each run by name and kind.
class UiCommandRegistry {
  public:
    /* 0x000 */ u8 count;
    /* 0x004 */ UiCommand entries[UI_COMMAND_MAX];
    /* 0x8C4 */ u8 commandCount;
    /* 0x8C5 */ u8 pad8C5[0x8D8 - 0x8C5];

    s32 run(const char* name, s32 kind, s32 arg);
    UiCommand* find(const char* name, s32 kind);
    u8 nextSlot();
    void clearCommandCount();
    void resetIdleTimer();
    ~UiCommandRegistry();
    UiCommandRegistry();
};
SIZE_ASSERT(UiCommandRegistry, 0x8D8);

// A high-score entry of ui_commands's tables (compared by HighScore_Compare, descending score).
struct HighScoreEntry {
    /* 0x00 */ u32 score;
    /* 0x04 */ s8 unk4;
    /* 0x05 */ char name[0x17];
};
SIZE_ASSERT(HighScoreEntry, 0x1C);

#endif
