#ifndef SRC_MAIN_N64_RENDER_CONTEXT_H
#define SRC_MAIN_N64_RENDER_CONTEXT_H

#include "common.h"
#include "types/render/gol_render_device.h"

extern "C" {
void N64RenderContext_SetHeapId(s32);
void N64RenderContext_SetDisplayListSize(s32 v);
void N64RenderContext_PreNmiThread(void* arg);

extern s32 gRenderContextHeapId;
extern s32 gPreNmiThreadStarted;
extern s32 gGfxSubmitEnabled;
extern u32 gDisplayListSize;
extern Mtx gOrthoMtx;
extern u64 gRspDramStack[0x400 / 8];
extern u64 gRspFifoBuffer[0x20000 / 8];
extern u64 gRspYieldBuffer[0xC00 / 8];
extern OSMesgQueue gPreNmiMsgQueue;
extern OSMesg gPreNmiMsgBuf[16];
extern OSThread gPreNmiThread;
extern u64 gPreNmiThreadStack[0x400 / 8];
extern OSScClient gPreNmiScClient;
}

#endif
