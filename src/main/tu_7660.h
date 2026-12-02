#ifndef SRC_MAIN_TU_7660_H
#define SRC_MAIN_TU_7660_H

#include "common.h"
#include "types/nnsched.h"

#ifdef __cplusplus
extern "C" {
#endif
extern u32 D_80064470;
extern u32 D_80064474;
extern u32 D_80064478;
extern NNScPerf* D_8006447C;
extern u64 D_80064480[];
extern u64 D_80066480[];
extern u64 D_80068480[];
void func_80006A60(NNSched* sc);
void func_80006C10(NNSched* sc);
void func_80006D50(NNSched* sc);
void func_80006F50(NNSched* sc);
void func_8000717C(NNSched* sc, OSScTask* task);
void func_80007294(NNSched* sc, u32* msg);
void func_800072E0(NNSched* sc, NNScClient* c);
void func_80007370(NNSched* sc, NNScClient* c, OSMesgQueue* msgQ);
OSMesgQueue* func_800073C8(NNSched* sc);
OSMesgQueue* func_800073D0(NNSched* sc);
#ifdef __cplusplus
}
#endif

#endif
