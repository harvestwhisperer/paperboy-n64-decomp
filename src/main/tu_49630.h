#ifndef SRC_MAIN_TU_49630_H
#define SRC_MAIN_TU_49630_H

#include "common.h"
#include <PR/os_pi.h>
#include "types/gol_stream.h"

class RomFile;

#ifdef __cplusplus
extern "C" {
#endif
s32 RomFile_GetRomAddress(RomFile* self);
extern s32 gRomFileHalted;
extern OSIoMesg gRomFileIoMesg;
extern OSMesg gRomFileDmaMsgBuf;
extern OSMesgQueue gRomFileDmaMQ;
void RomFile_InitDma(void);
#ifdef __cplusplus
}
#endif

#endif
