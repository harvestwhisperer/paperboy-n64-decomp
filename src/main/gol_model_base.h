#ifndef SRC_MAIN_GOL_MODEL_BASE_H
#define SRC_MAIN_GOL_MODEL_BASE_H

#include "common.h"
#include "types/gol_model_base.h"

#ifdef __cplusplus
extern "C" {
#endif
void GolModelBase_ComputePlanes(GolModelBase* self);
void GolModelBase_MirrorY(GolModelBase* self);
void GolModelBase_SetHeap(s32 arg0);
void GolModelBase_AllocFacesAndCommands(GolModelBase* self, s32 faceCount, u32 commandCount);
#ifdef __cplusplus
}
#endif

#endif
