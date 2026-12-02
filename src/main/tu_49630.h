#ifndef SRC_MAIN_TU_49630_H
#define SRC_MAIN_TU_49630_H

#include "common.h"
#include <PR/os_pi.h>
#include "types/gol_stream.h"

class RomFile;

#ifdef __cplusplus
extern "C" {
#endif
s32 func_80048D60(RomFile* self);
extern s32 D_800768B0;
extern OSIoMesg D_800768B4;
extern OSMesg D_800768CC;
extern OSMesgQueue D_800768D0;
void func_80048DD4(void);
#ifdef __cplusplus
}
#endif

#endif
