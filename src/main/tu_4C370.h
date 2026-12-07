#ifndef SRC_MAIN_TU_4C370_H
#define SRC_MAIN_TU_4C370_H

#include "common.h"

class MusicPlayer;

extern "C" {
extern MusicPlayer* gMusicPlayer;
extern const char D_80005440[];
/* MusicPlayer::MusicPlayer_ClearTempoFlag/MusicPlayer_SetTempoFlag, as tu_8EB0 calls them. */
void MusicPlayer_ClearTempoFlag(MusicPlayer*, s32);
void MusicPlayer_SetTempoFlag(MusicPlayer*, s32);
}

#endif
