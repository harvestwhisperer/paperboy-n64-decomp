#ifndef SRC_MAIN_TU_40790_H
#define SRC_MAIN_TU_40790_H

#include "types/audio.h"

extern "C" {
// Semitone offset for each pitch ratio step of 1/1024: 12 * log2(i / 1024), in pairs.
extern f32 gSemitoneTable[2048];
}

#endif
