#include "common.h"
#include "types/game.h"
#include "types/sfx.h"
#include "types/sound_front_end.h"
#include "types/game_state.h"
#include "src/main/heap_pool_global.h"
#include "src/main/sound_front_end.h"
#include "src/main/music_player.h"
#include "src/main/game_music.h"
#include "src/main/name_utils.h"
#include "src/seg2/game_state.h"

// Starts the sound front end: the sound player with the sets "General", the level's two (or
// "ui" outside a level) and "game", then the music player.
void SoundFrontEnd::start() {
    char name[8];
    GameSubContext* game;

    this->active = 1;
    game = gGameSubContext;
    this->sounds = new SfxPlayer();
    this->sounds->startup();
    Name8_Copy(name, "General");
    this->sounds->loadSet(name);
    if (gGameState->isInGame() == 0) {
        Name8_Copy(name, "ui");
        this->sounds->loadSet(name);
    } else {
        s32 offset = game->levelIndex * sizeof(gLevelSoundSetsA[0]);
        if (*((char*)gLevelSoundSetsA + offset) != '\0') {
            this->sounds->loadSet((char*)gLevelSoundSetsA + offset);
        }
        if (*((char*)gLevelSoundSetsB + offset) != '\0') {
            this->sounds->loadSet((char*)gLevelSoundSetsB + offset);
        }
    }
    Name8_Copy(name, "game");
    this->sounds->loadSounds(name);
    this->music = new MusicPlayer();
    this->music->activate();
}

void SoundFrontEnd::stopAllSounds() {
    this->sounds->stopAll();
}

s32 SoundFrontEnd::isPaused() {
    return this->unk4;
}

// Resumes the sound effects.
void SoundFrontEnd::resume() {
    if (this->unk4 != 0) {
        this->sounds->resumeAll();
        this->unk4 = 0;
    }
}

// Pauses the sound effects.
void SoundFrontEnd::pause() {
    if (this->unk4 == 0) {
        this->sounds->pauseAll();
        this->unk4 = 1;
    }
}

#ifdef NON_MATCHING
// Per frame: the audio manager, the sound player, the music tempo.
void SoundFrontEnd::update(s32 arg) {  // differs: this/arg in s0/s1 swapped
    gGameMusic->update();
    this->sounds->update(arg);
    this->music->applyTempo();
}
#else
INCLUDE_ASM("src/main/sound_front_end", update__13SoundFrontEndl);
#endif

// Stops and deletes the music player and the sound player.
void SoundFrontEnd::shutdown() {
    this->active = 0;
    this->music->reset();
    if (this->music != NULL) {
        delete this->music;
    }
    this->music = NULL;
    this->sounds->shutdown();
    if (this->sounds != NULL) {
        delete this->sounds;
    }
    this->sounds = NULL;
}

void SoundFrontEnd::attachListener() {
    this->sounds->attachListener();
}

SoundFrontEnd::~SoundFrontEnd() {
    gSoundFrontEnd = NULL;
}

SoundFrontEnd::SoundFrontEnd() {
    this->active = 0;
    this->unk4 = 0;
    this->sounds = NULL;
    this->music = NULL;
    this->unk10 = 0;
    gSoundFrontEnd = this;
}

// The linker filled the rest of the word after the TU's last literal ("game").
RODATA_JUNK("0x00, 0x00, 0x00");
