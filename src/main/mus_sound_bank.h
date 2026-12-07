#ifndef SRC_MAIN_MUS_SOUND_BANK_H
#define SRC_MAIN_MUS_SOUND_BANK_H

#include "types/audio.h"

extern "C" {
extern s32 gSoundBankHeapId;

void MusSoundBank_SetHeapId(s32);
}

#endif
