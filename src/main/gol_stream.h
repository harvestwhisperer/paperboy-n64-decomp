#ifndef SRC_MAIN_GOL_STREAM_H
#define SRC_MAIN_GOL_STREAM_H

#include "common.h"

class GolFileSource;

#ifdef __cplusplus
extern "C" {
#endif
extern GolFileSource* gGolStreamArchives;
extern char* gGolStreamErrorMessages[26];
extern u32 gGolStreamArchiveCount;
extern u32 gGolStreamSearchPathCount;
extern char gGolStreamCurrentDir[256];
extern s32 gGolStreamHeapId;
extern char gGolStreamPath[256];
extern char* gGolStreamSearchPaths[4];
#ifdef __cplusplus
}
#endif

#endif
