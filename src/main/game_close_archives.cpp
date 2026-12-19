#include "common.h"
#include "types/app.h"
#include "types/game.h"
#include "types/gol_stream.h"
#include "src/main/pak_note_name.h"
#include "src/main/game_close_archives.h"

// GolApp::closeArchives, inlined here.
static inline void closeArchives(GolApp* app) {
    for (u32 i = 0; i < app->archiveCount; i++) {
        GolFileSource* a = &app->archives[i];
        a->resetRoot();
    }
}

// Closes the app's archives and returns to the GAMEDATA directory (the argument is unused).
void Game_CloseArchives(s32) {
    ::closeArchives(gGameContextPtr->app);
    GolStream::setCurrentDir("GAMEDATA");
}

// The linker filled the rest of the word after "GAMEDATA".
RODATA_JUNK("0x00, 0x00, 0x00");
