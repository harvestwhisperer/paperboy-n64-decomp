#include "common.h"
#include "types/app.h"
#include "types/game.h"
#include "types/gol_stream.h"
#include "src/main/tu_7FE0.h"
#include "src/main/tu_8DA0.h"

#ifdef NON_MATCHING
// GolApp::func_8000C6C0, inlined here.
static inline void closeArchives(GolApp* app) {
    for (u32 i = 0; i < app->unk68; i++) {
        app->archives[i].func_80045288();
    }
}

// Closes the app's archives and returns to the GAMEDATA directory (the argument is unused).
void func_800081A0(s32) {  // differs: the inlined loop is rotated (the ROM tests at the top)
    closeArchives(D_8006AB04->unk48);
    GolStream::setCurrentDir("GAMEDATA");
}
#else
INCLUDE_ASM("src/main/tu_8DA0", func_800081A0);
#endif
