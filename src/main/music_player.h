#ifndef SRC_MAIN_MUSIC_PLAYER_H
#define SRC_MAIN_MUSIC_PLAYER_H

#include "common.h"

class MusicPlayer;

extern "C" {
extern MusicPlayer* gMusicPlayer;
extern const char D_80005440[];
/* MusicPlayer::MusicPlayer_ClearTempoFlag/MusicPlayer_SetTempoFlag, as game_sub_context calls them. */
void MusicPlayer_ClearTempoFlag(MusicPlayer*, s32);
void MusicPlayer_SetTempoFlag(MusicPlayer*, s32);
}

#endif
