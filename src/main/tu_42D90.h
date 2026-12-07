#ifndef SRC_MAIN_TU_42D90_H
#define SRC_MAIN_TU_42D90_H

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 DirectionPad_OnKeyRepeat(void* listener, s32 timestamp, void* device);
s32 DirectionPad_Tick(void* listener, s32 timestamp, void* device);

#ifdef __cplusplus
}
#endif

#endif
