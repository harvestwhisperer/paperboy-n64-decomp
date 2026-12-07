#include "common.h"
#include "types/sound_front_end.h"
#include "types/game.h"
#include "types/gol_stream.h"
#include "types/mus_song.h"
#include "src/main/heap_pool_global.h"
#include "src/main/music_player.h"
#include "src/main/game_music.h"
#include "src/seg2/game_settings.h"

// "GAMEDATA" comes before setVolume's float literal in the ROM; as a literal of
// play it would follow it.
INCLUDE_RODATA("src/main/music_player", D_80005440);

// Applies a pending change: the more of the flags 0x01..0x08 are set, the faster the music
// (tempo 10 + 2n percent of 0x500).
void MusicPlayer::applyTempo() {
    if (this->active != 0) {
        u8 flags = this->flags;
        if (flags & 0x20) {
            this->flags = flags & ~0x20;
            if (this->music != NULL) {
                u32 bits = flags & 0xF;
                s32 n = 0;
                while (bits != 0) {
                    n += bits & 1;
                    bits >>= 1;
                }
                u32 tempo = (u32)((n * 2 + 10) * 0x500) / 100;
                if (tempo != 0 && this->music->isPlaying()) {
                    this->music->setTempo(tempo);
                }
            }
        }
    }
}

// Clears a volume flag (flag 0x10 never), marking the volume to update. Called as free
// functions on gMusicPlayer (game_sub_context).
void MusicPlayer_ClearTempoFlag(MusicPlayer* self, s32 flag) {
    if (!(flag & 0x10) && (self->flags & flag)) {
        self->flags = (self->flags | 0x20) & ~flag;
    }
}

// Sets a volume flag, marking the volume to update.
void MusicPlayer_SetTempoFlag(MusicPlayer* self, s32 flag) {
    if (!(self->flags & flag)) {
        self->flags = self->flags | 0x20 | flag;
    }
}

// Sets the music volume (0..150).
void MusicPlayer::setVolume(u8 volume) {
    if (this->music != NULL) {
        this->music->setVolume(volume / 150.0f);
    }
}

// Stops the music.
void MusicPlayer::stop() {
    if (this->music != NULL) {
        this->music->stop();
        this->music = NULL;
    }
}

// Starts a track at the settings' music volume, then returns to GAMEDATA.
void MusicPlayer::play(s32 track, s32 loop) {
    this->flags = 0x20;
    this->track = track;
    this->music = gGameMusic->playSong(track);
    this->music->play(loop);
    this->setVolume(gGameSettings->musicVolume);
    GolStream::setCurrentDir(D_80005440);
}

void MusicPlayer::reset() {
    this->active = 0;
    this->music = NULL;
}

void MusicPlayer::activate() {
    this->active = 1;
}

MusicPlayer::~MusicPlayer() {
    gMusicPlayer = NULL;
}

MusicPlayer::MusicPlayer() {
    this->active = 0;
    this->music = NULL;
    this->flags = 0;
    gMusicPlayer = this;
}
