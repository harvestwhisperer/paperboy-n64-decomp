#ifndef TU_109C0_H
#define TU_109C0_H

#include "common.h"
#include "PR/os.h"

#ifdef __cplusplus
extern "C" {
#endif
void Boot_ParseArgs(void);
void __pure_virtual(void);
void boot(void);
void idle(void* arg);
void mainproc(void* arg);
extern s32 gHeapSize;
#ifdef __cplusplus
}
#endif

#endif
