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

// The index of the movie playing.
s32 gCinemaMovieIndex = 0;
// Whether the next "TITLES" starts at its first movie rather than the fourth.
s32 gCinemaSkip = 1;

// The level's name, as its files have it.
static inline void getLevelName(LevelInfo* level, char* out) {
    Name8_ToBaseName(out, level->name);
}

static inline AudioDriver* gameMusic() {
    return gGameMusic;
}

static inline TrackObjManager* trackObjs() {
    return gTrackObjManager;
}

s32 CinemaState_GetMovieIndex(void) {
    return gCinemaMovieIndex;
}

// Clears the state, makes seg3 ready and creates the movie set and seg3's cinema player.
CinemaState::CinemaState() {
    ui = NULL;
    ldb = NULL;
    commands = NULL;
    text = NULL;
    names = NULL;
    prepareSeg3();
    cameraIndex = 0;
    movies = new GolMovieSet;
    player = new CinemaScene;
}

CinemaState::~CinemaState() {
    delete player;
    delete movies;
}

// Loads the movie set of the cinema named in the game context ("MOVIES\\<cinema>": the boy's
// or the girl's), seg3's cinema player for it, and the cinema's UI ("CINEMA.LDB", screen
// "ECIN"); starts the first movie ("TITLES" starts at movie 3 unless skipping was asked for).
void CinemaState::enter() {
    GameSubContext* sub = gGameSubContext;
    GameSettings* settings = gGameSettings;
    char name[16];
    char levelName[8];
    char setName[16];
    char sceneName[16];
    char dbName[8];

    GameState::enter();
    getLevelName(gLevelTable->levels[sub->levelIndex], levelName);
    Name8_ToString(name, levelName);
    strcpy(gGameSubContext->levelName, name);
    N64App* app = gGameContextPtr->app;
    N64Platform* platform = app->platform;
    GolRenderDevice* dev = app->renderDevice;
    gDirectoryStack->push("MOVIES");
    char* cinema = sub->cinemaName;
    gDirectoryStack->push(cinema);
    if (settings->girl == 0) {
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
    player->load(platform, dev, gameMusic(), movies, sceneName, 1);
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
    commands = new UiCommandRegistry;
    commands->clearCommandCount();
    ldb = new UiLevelDb;
    if (gGameContextPtr->binaryFiles) {
        ldb->load("UI", "CINEMA.LDB");
    } else {
        ldb->load("UI", "CINEMA.LDF");
    }
    Name8_Copy(dbName, "CINEMA");
    Name8_ToBaseName(ldb->dbName, dbName);
    ui->useCinemaActions();
    ui->startObjects();
    text = new TextRenderer;
    text->init(1, 1);
    gRoundClock->setPaused(1);
    gUiManager->showScreen("ECIN");
    ColorRGBA black;
    memset(&black, 0, 4);
    black.a = 0xFF;
    trackObjs()->setClearColor(black);
    sub->skipMovie = 0;
    gMusicPlayer->stop();
    playEndingMusic();
    UiCmd_ResetAttract(0);
    demoCountdown = 0;
}

// Plays the movies one after another (skipping is allowed past the first two of "TITLES";
// "TITLES" starts its music at movies 2 and 3). After the last one: in attract mode, the next
// of the nine cinemas (boy's and girl's endings alternately), back to the state that was left
// after the ninth; "TITLES" played to its end loops from movie 4 with the attract countdown;
// otherwise the game returns to the state that was left.
void CinemaState::update(s32 dt) {
    GameState::update(dt);
    movie->advance(dt);
    player->update(dt);
    GameSubContext* sub = gGameSubContext;
    if (sub->skipMovie != 0) {
        if (gCinemaMovieIndex == 0 && strcmp(sub->cinemaName, "TITLES") == 0) {
            sub->skipMovie = 0;
            return;
        }
        if (gCinemaMovieIndex == 1 && strcmp(sub->cinemaName, "TITLES") == 0) {
            sub->skipMovie = 0;
            return;
        }
    }
    if (demoCountdown != 0) {
        UiCmd_CountdownToDemo(dt);
    }
    if (!(movie->flags & 4) && sub->skipMovie == 0) {
        return;
    }
    if ((u32)gCinemaMovieIndex < movies->movieCount - 1) {
        movie->stop();
        movie->rewind();
        gCinemaMovieIndex++;
        movie = &movies->movies[gCinemaMovieIndex];
        movie->play();
        if (strcmp(sub->cinemaName, "TITLES") == 0 && gCinemaMovieIndex == 3) {
            sub->currentSong = SONG_APBTHEME;
            gMusicPlayer->play(SONG_APBTHEME, 1);
        }
        if (strcmp(sub->cinemaName, "TITLES") == 0 && gCinemaMovieIndex == 2) {
            sub->currentSong = SONG_HVSINTRO;
            gMusicPlayer->play(SONG_HVSINTRO, 1);
        }
        sub->skipMovie = 0;
        return;
    }
    const char* cinemas[9] = {
        "TITLES", "FTONE", "FTONE", "FTTWO", "FTTWO", "FTTHREE", "FTTHREE", "GAMEEND", "GAMEEND",
    };
    GameSettings* settings = gGameSettings;
    GameSettings* s = settings;
    if (sub->cinemaRun != 0) {
        u32 next = sub->cinemaRunIndex;

        next++;
        if (next >= 9) {
            next = 0;
            sub->stateDone = 1;
            sub->setNextState(sub->stateAfterCinema);
            sub->cinemaRun = 0;
            settings->setGirl(next);
        } else {
            sub->stateDone = 1;
            strcpy(sub->cinemaName, cinemas[next]);
            sub->setNextState(6);
            if (next == 2 || next == 4 || next == 6 || next == 8) {
                s->setGirl(1);
            } else {
                s->setGirl(0);
            }
        }
        sub->cinemaRunIndex = next;
    } else if (sub->cinemaRunIndex == 0 && gCinemaMovieIndex == 4 && sub->skipMovie == 0) {
        u8 i;

        demoCountdown = 1;
        movie->stop();
        movie->rewind();
        movie->play();
        for (i = 0; i < 5; i++) {
            movie->advance(200);
        }
    } else {
        sub->stateDone = 1;
        sub->setNextState(sub->stateAfterCinema);
        sub->stateAfterCinema = 0;
    }
}

// Starts the music of the ending cinemas ("FTONE".."GAMEEND": tracks 0x20..0x23).
void CinemaState::playEndingMusic() {
    GameSubContext* sub = gGameSubContext;
    s32 found = FALSE;
    char* name = strupr(sub->cinemaName);

    if (strcmp(name, "FTONE") == 0) {
        sub->currentSong = SONG_BOSS1;
        found = TRUE;
    } else if (strcmp(name, "FTTWO") == 0) {
        sub->currentSong = SONG_BOSS2;
        found = TRUE;
    } else if (strcmp(name, "FTTHREE") == 0) {
        sub->currentSong = SONG_BOSS3;
        found = TRUE;
    } else if (strcmp(name, "GAMEEND") == 0) {
        sub->currentSong = SONG_END;
        found = TRUE;
    }
    if (found) {
        gMusicPlayer->play(sub->currentSong, 0);
    }
}

void CinemaState::exit() {
    ldb->clear();
    delete ldb;
    delete commands;
    ui->destroyElements();
    delete ui;
    text->release();
    delete text;
    delete names;
    GameState::exit();
}

// Draws a frame of the movie.
void CinemaState::draw() {
    GolRenderDevice* dev = gGameContextPtr->app->renderDevice;
    movie->draw(dev, cameraIndex);
    player->drawEffectsLate(dev);
    player->drawEffects(dev);
    player->drawScreen(dev);
}
