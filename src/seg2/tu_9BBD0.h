#ifndef SRC_SEG2_TU_9BBD0_H
#define SRC_SEG2_TU_9BBD0_H

#include "common.h"
#include "types/free_camera.h"

extern "C" {
extern FreeCamera* gFreeCamera;
FreeCamera* FreeCamera_GetInstance(void);
}

#endif
