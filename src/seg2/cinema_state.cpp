#include "common.h"
#include "types/app.h"
#include "types/game.h"
#include "types/cinema_state.h"
#include "types/ui_level_db.h"
#include "types/ui_manager.h"
#include "types/object_name_table.h"
#include "types/ui_command_registry.h"
#include "types/text_renderer.h"
#include "types/cinema_scene.h"
#include "src/main/pak_note_name.h"
#include "src/main/music_player.h"
#include "types/sound_front_end.h"
#include "src/seg2/cinema_state.h"
#include "src/seg2/object_name_table.h"
#include "src/seg2/ui_level_db.h"
#include "src/seg2/ui_commands.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/text_renderer.h"
#include "src/seg3/movie.h"
#include "types/gol_movie_set.h"
#include "src/seg3/cinema_scene.h"

INCLUDE_ASM("src/seg2/cinema_state", enter__11CinemaState);

INCLUDE_RODATA("src/seg2/cinema_state", D_800B1BC0);

INCLUDE_RODATA("src/seg2/cinema_state", D_800B1BC4);

INCLUDE_RODATA("src/seg2/cinema_state", D_800B1BCC);

INCLUDE_RODATA("src/seg2/cinema_state", D_800B1BD0);

INCLUDE_RODATA("src/seg2/cinema_state", D_800B1BDC);

INCLUDE_RODATA("src/seg2/cinema_state", D_800B1BE8);

INCLUDE_RODATA("src/seg2/cinema_state", D_800B1BF0);

INCLUDE_ASM("src/seg2/cinema_state", update__11CinemaStatel);

// Draws a frame of the movie.
void CinemaState::draw() {
    s32 ctx = gGameContextPtr->unk48->unk78;
    movie->draw((GolRenderDevice*)ctx, unk230);
    player->drawEffectsLate((GolRenderDevice*)ctx);
    player->drawEffects((GolRenderDevice*)ctx);
    player->drawScreen((GolRenderDevice*)ctx);
}

void CinemaState::exit() {
    ldb->clear();
    delete ldb;
    delete unk18;
    ui->destroyElements();
    delete ui;
    TextRenderer_Release(unk1C);
    delete unk1C;
    delete names;
    GameState::exit();
}

// Starts the music of the ending cinemas ("FTONE".."GAMEEND": tracks 0x20..0x23).
void CinemaState::playEndingMusic() {
    GameSubContext* sub = gGameSubContext;
    s32 found = FALSE;
    char* name = strupr(sub->unk1B0);

    if (strcmp(name, "FTONE") == 0) {
        sub->unkF0 = 0x20;
        found = TRUE;
    } else if (strcmp(name, "FTTWO") == 0) {
        sub->unkF0 = 0x21;
        found = TRUE;
    } else if (strcmp(name, "FTTHREE") == 0) {
        sub->unkF0 = 0x22;
        found = TRUE;
    } else if (strcmp(name, "GAMEEND") == 0) {
        sub->unkF0 = 0x23;
        found = TRUE;
    }
    if (found) {
        gMusicPlayer->play(sub->unkF0, 0);
    }
}

INCLUDE_RODATA("src/seg2/cinema_state", D_800B1C18);

INCLUDE_RODATA("src/seg2/cinema_state", _vt.11CinemaState);

INCLUDE_ASM("src/seg2/cinema_state", _._11CinemaState);

INCLUDE_ASM("src/seg2/cinema_state", __11CinemaState);

s32 CinemaState_GetMovieIndex(void) {
    return gCinemaMovieIndex;
}
