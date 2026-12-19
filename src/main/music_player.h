#ifndef SRC_MAIN_MUSIC_PLAYER_H
#define SRC_MAIN_MUSIC_PLAYER_H

#include "common.h"

class MusicPlayer;

extern "C" {
extern MusicPlayer* gMusicPlayer;
/* MusicPlayer::MusicPlayer::clearTempoFlag/MusicPlayer::setTempoFlag, as game_sub_context calls them. */
}

#endif
