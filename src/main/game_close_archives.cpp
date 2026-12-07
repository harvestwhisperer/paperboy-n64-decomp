#include "common.h"
#include "types/app.h"
#include "types/game.h"
#include "types/gol_stream.h"
#include "src/main/pak_note_name.h"
#include "src/main/game_close_archives.h"

#ifdef NON_MATCHING
// GolApp::closeArchives, inlined here.
static inline void closeArchives(GolApp* app) {
    for (u32 i = 0; i < app->unk68; i++) {
        app->archives[i].resetRoot();
    }
}

// Closes the app's archives and returns to the GAMEDATA directory (the argument is unused).
void Game_CloseArchives(s32) {  // differs: the inlined loop is rotated (the ROM tests at the top)
    ::closeArchives(gGameContextPtr->unk48);
    GolStream::setCurrentDir("GAMEDATA");
}
#else
INCLUDE_ASM("src/main/game_close_archives", Game_CloseArchives);
#endif
