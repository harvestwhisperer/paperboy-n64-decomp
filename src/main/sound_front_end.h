#ifndef SRC_MAIN_SOUND_FRONT_END_H
#define SRC_MAIN_SOUND_FRONT_END_H

#include "common.h"

class SoundFrontEnd;

extern "C" {
extern SoundFrontEnd* gSoundFrontEnd;
extern char gLevelSoundSetsA[28][8];
extern char gLevelSoundSetsB[28][8];
}

#endif
