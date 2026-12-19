#ifndef SRC_MAIN_MUS_AUDIO_DRIVER_H
#define SRC_MAIN_MUS_AUDIO_DRIVER_H

#include "common.h"
#include "types/audio.h"

extern "C" {
#include <PR/sched.h>
}

extern "C" {
extern s32 gAudioDriverHeapId;

void MusAudioDriver_ThreadMain(MusAudioDriver*);
void MusAudioDriver_SetHeapId(s32);
void MusAudioDriver_Clear(MusAudioDriver*);
s32 MusAudioDriver_IsPaused(MusAudioDriver*);
s32 MusAudioDriver_GetChannelCount(MusAudioDriver*);
void MusAudioDriver_SetScheduler(MusAudioDriver*, void*);
}

#endif
