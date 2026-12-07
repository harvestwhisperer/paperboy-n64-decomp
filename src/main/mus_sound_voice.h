#ifndef SRC_MAIN_MUS_SOUND_VOICE_H
#define SRC_MAIN_MUS_SOUND_VOICE_H

#include "types/audio.h"

extern "C" {
// Semitone offset for each pitch ratio step of 1/1024: 12 * log2(i / 1024), in pairs.
extern f32 gSemitoneTable[2048];
}

#endif
