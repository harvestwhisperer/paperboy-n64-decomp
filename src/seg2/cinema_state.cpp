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
#include "types/audio.h"
#include "types/game_settings.h"
#include "types/level_table.h"
#include "types/round_clock.h"
#include "types/track_obj_manager.h"
#include "src/main/name_utils.h"
#include "src/main/game_music.h"
#include "src/seg2/game_settings.h"
#include "src/seg2/directory_stack.h"
#include "src/seg2/level_table.h"
#include "src/seg2/round_clock.h"
#include "src/seg2/track_obj_manager.h"
#include "ids/songs.h"

// Loads the movie set of the cinema named in the game context ("MOVIES\\<cinema>": the boy's
// or the girl's), seg3's cinema player for it, and the cinema's UI ("CINEMA.LDB", screen
// "ECIN"); starts the first movie ("TITLES" starts at movie 3 unless skipping was asked for).
#ifdef NON_MATCHING
void CinemaState::enter() {  // differs: levelName's address kept in a saved register, so every later one shifts
    GameSubContext* sub = gGameSubContext;
    GameSettings* settings = gGameSettings;
    char name[16];
    char levelName[8];
    char setName[16];
    char sceneName[16];
    char dbName[8];

    GameState::enter();
    Name8_ToBaseName(levelName, gLevelTable->levels[sub->levelIndex]->name);
    Name8_ToString(name, levelName);
    strcpy(gGameSubContext->unk17C, name);
    N64App* app = gGameContextPtr->unk48;
    N64Platform* platform = app->unk6C;
    GolRenderDevice* dev = (GolRenderDevice*)app->unk78;
    gDirectoryStack->push("MOVIES");
    char* cinema = sub->unk1B0;
    gDirectoryStack->push(cinema);
    if (settings->unk18 == 0) {
        strcpy(setName, "PBOY.CDB");
        strcpy(sceneName, "PBOY");
    } else {
        strcpy(setName, "PGRL.CDB");
        strcpy(sceneName, "PGRL");
    }
    movies->load(platform, dev, setName, 1);
    if (movies->movieCount == 0) {
        __assert("", 0, 0, 0);
    }
    player->load(platform, dev, gGameMusic, movies, sceneName, 1);
    gCinemaMovieIndex = 0;
    movies->listener = player;
    if (strcmp(cinema, "TITLES") == 0) {
        if (gCinemaSkip != 0) {
            gCinemaSkip = 0;
        } else {
            gCinemaMovieIndex = 3;
        }
    }
    movie = &movies->movies[gCinemaMovieIndex];
    movie->play();
    gDirectoryStack->pop();
    gDirectoryStack->pop();
    names = new ObjectNameTable;
    ui = new UiManager;
    ui->setup();
    unk18 = new UiCommandRegistry;
    unk18->clearFlag();
    ldb = new UiLevelDb;
    ldb->load("UI", gGameContextPtr->unk10 ? "CINEMA.LDB" : "CINEMA.LDF");
    Name8_Copy(dbName, "CINEMA");
    Name8_ToBaseName(ldb->name, dbName);
    ui->useCinemaActions();
    ui->startObjects();
    unk1C = new TextRenderer;
    TextRenderer_Init(unk1C, 1, 1);
    gRoundClock->setPaused(1);
    gUiManager->showScreen("ECIN");
    ColorRGBA black;
    memset(&black, 0, 4);
    black.a = 0xFF;
    gTrackObjManager->setClearColor(black);
    sub->unk5C8 = 0;
    gMusicPlayer->stop();
    playEndingMusic();
    UiCmd_ResetAttract(0);
    unk234 = 0;
}
#else
INCLUDE_ASM("src/seg2/cinema_state", enter__11CinemaState);

INCLUDE_RODATA("src/seg2/cinema_state", D_800B1BC0);

INCLUDE_RODATA("src/seg2/cinema_state", D_800B1BC4);

INCLUDE_RODATA("src/seg2/cinema_state", D_800B1BCC);

INCLUDE_RODATA("src/seg2/cinema_state", D_800B1BD0);

INCLUDE_RODATA("src/seg2/cinema_state", D_800B1BDC);

INCLUDE_RODATA("src/seg2/cinema_state", D_800B1BE8);

INCLUDE_RODATA("src/seg2/cinema_state", D_800B1BF0);
#endif

// Plays the movies one after another (skipping is allowed past the first two of "TITLES";
// "TITLES" starts its music at movies 2 and 3). After the last one: in attract mode, the next
// of the nine cinemas (boy's and girl's endings alternately), back to the state that was left
// after the ninth; "TITLES" played to its end loops from movie 4 with the attract countdown;
// otherwise the game returns to the state that was left.
#ifdef NON_MATCHING
void CinemaState::update(s32 dt) {  // differs: one saved register fewer (the ROM keeps gGameSettings in two), so the registers shift
    GameState::update(dt);
    movie->advance(dt);
    player->update(dt);
    GameSubContext* sub = gGameSubContext;
    if (sub->unk5C8 != 0) {
        if (gCinemaMovieIndex == 0 && strcmp(sub->unk1B0, "TITLES") == 0) {
            sub->unk5C8 = 0;
            return;
        }
        if (gCinemaMovieIndex == 1 && strcmp(sub->unk1B0, "TITLES") == 0) {
            sub->unk5C8 = 0;
            return;
        }
    }
    if (unk234 != 0) {
        UiCmd_CountdownToDemo(dt);
    }
    if (!(movie->flags & 4) && sub->unk5C8 == 0) {
        return;
    }
    if ((u32)gCinemaMovieIndex < movies->movieCount - 1) {
        movie->stop();
        movie->rewind();
        gCinemaMovieIndex++;
        movie = &movies->movies[gCinemaMovieIndex];
        movie->play();
        if (strcmp(sub->unk1B0, "TITLES") == 0 && gCinemaMovieIndex == 3) {
            sub->currentSong = 0x1F;
            gMusicPlayer->play(SONG_APBTHEME, 1);
        }
        if (strcmp(sub->unk1B0, "TITLES") == 0 && gCinemaMovieIndex == 2) {
            sub->currentSong = 0x35;
            gMusicPlayer->play(SONG_HVSINTRO, 1);
        }
        sub->unk5C8 = 0;
        return;
    }
    const char* cinemas[9] = {
        "TITLES", "FTONE", "FTONE", "FTTWO", "FTTWO", "FTTHREE", "FTTHREE", "GAMEEND", "GAMEEND",
    };
    GameSettings* settings = gGameSettings;
    if (sub->unk1C != 0) {
        u32 next = sub->unk5E0 + 1;

        if (next >= 9) {
            next = 0;
            sub->unk100 = 1;
            sub->setNextState(sub->unk5B0);
            sub->unk1C = 0;
            settings->setGirl(next);
        } else {
            GameSettings* s = settings;
            sub->unk100 = 1;
            strcpy(sub->unk1B0, cinemas[next]);
            sub->setNextState(6);
            if (next == 2 || next == 4 || next == 6 || next == 8) {
                s->setGirl(1);
            } else {
                s->setGirl(0);
            }
        }
        sub->unk5E0 = next;
    } else if (sub->unk5E0 == 0 && gCinemaMovieIndex == 4 && sub->unk5C8 == 0) {
        u8 i;

        unk234 = 1;
        movie->stop();
        movie->rewind();
        movie->play();
        for (i = 0; i < 5; i++) {
            movie->advance(200);
        }
    } else {
        sub->unk100 = 1;
        sub->setNextState(sub->unk5B0);
        sub->unk5B0 = 0;
    }
}
#else
INCLUDE_ASM("src/seg2/cinema_state", update__11CinemaStatel);
#endif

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
        sub->currentSong = 0x20;
        found = TRUE;
    } else if (strcmp(name, "FTTWO") == 0) {
        sub->currentSong = 0x21;
        found = TRUE;
    } else if (strcmp(name, "FTTHREE") == 0) {
        sub->currentSong = 0x22;
        found = TRUE;
    } else if (strcmp(name, "GAMEEND") == 0) {
        sub->currentSong = 0x23;
        found = TRUE;
    }
    if (found) {
        gMusicPlayer->play(sub->currentSong, 0);
    }
}

INCLUDE_RODATA("src/seg2/cinema_state", D_800B1C18);

INCLUDE_RODATA("src/seg2/cinema_state", _vt.11CinemaState);

CinemaState::~CinemaState() {
    delete player;
    delete movies;
}

// Clears the state, makes seg3 ready and creates the movie set and seg3's cinema player.
CinemaState::CinemaState() {
    ui = NULL;
    ldb = NULL;
    unk18 = NULL;
    unk1C = NULL;
    names = NULL;
    prepareSeg3();
    unk230 = 0;
    movies = new GolMovieSet;
    player = new CinemaScene;
}

s32 CinemaState_GetMovieIndex(void) {
    return gCinemaMovieIndex;
}
