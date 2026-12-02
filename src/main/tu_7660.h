#ifndef SRC_MAIN_TU_7660_H
#define SRC_MAIN_TU_7660_H

#include "common.h"
#include "types/nnsched.h"

#ifdef __cplusplus
extern "C" {
#endif
extern u32 framecont;
extern u32 nnsc_perf_index;
extern u32 nnsc_perf_flag;
extern NNScPerf* nnsc_perf_ptr;
extern u64 nnScStack[];
extern u64 nnScAudioStack[];
extern u64 nnScGraphicsStack[];
void nnScCreateScheduler(NNSched* sc);
void nnScEventHandler(NNSched* sc);
void nnScExecuteAudio(NNSched* sc);
void nnScExecuteGraphics(NNSched* sc);
void nnScWaitTaskReady(NNSched* sc, OSScTask* task);
void nnScEventBroadcast(NNSched* sc, u32* msg);
void nnScRemoveClient(NNSched* sc, NNScClient* c);
void nnScAddClient(NNSched* sc, NNScClient* c, OSMesgQueue* msgQ);
OSMesgQueue* nnScGetGfxMQ(NNSched* sc);
OSMesgQueue* nnScGetAudioMQ(NNSched* sc);
#ifdef __cplusplus
}
#endif

#endif
