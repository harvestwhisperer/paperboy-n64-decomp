#ifndef NNSCHED_H
#define NNSCHED_H

/* The N64 SDK sample scheduler (nnsched.c, NN_SC_PERF build): an audio and a graphics thread
 * fed by request queues, and a retrace thread that broadcasts to clients. */

#include "common.h"
extern "C" {
#include "PR/sched.h"
}

#define NN_SC_STACKSIZE 0x2000
#define NN_SC_MAX_MESGS 8
#define NN_SC_AUTASK_NUM 4
#define NN_SC_GTASK_NUM 8
#define NN_SC_PERF_NUM 4

#define NN_SC_RETRACE_MSG 1
#define NN_SC_PRE_NMI_MSG 3

#define NN_SC_VIDEO_EVENT 0x29A
#define NN_SC_SP_EVENT 0x29B
#define NN_SC_DP_EVENT 0x29C
#define NN_SC_PRE_NMI_EVENT 0x29D

struct NNScClient {
    /* 0x0 */ NNScClient* next;
    /* 0x4 */ OSMesgQueue* msgQ;
};
SIZE_ASSERT(NNScClient, 0x8);

struct NNSched {
    /* 0x000 */ u32 retraceMsg;
    /* 0x004 */ u32 prenmiMsg;
    /* 0x008 */ OSMesgQueue audioRequestMQ;
    /* 0x020 */ OSMesg audioRequestBuf[NN_SC_MAX_MESGS];
    /* 0x040 */ OSMesgQueue graphicsRequestMQ;
    /* 0x058 */ OSMesg graphicsRequestBuf[NN_SC_MAX_MESGS];
    /* 0x078 */ OSMesgQueue retraceMQ;
    /* 0x090 */ OSMesg retraceMsgBuf[NN_SC_MAX_MESGS];
    /* 0x0B0 */ OSMesgQueue rspMQ;
    /* 0x0C8 */ OSMesg rspMsgBuf[NN_SC_MAX_MESGS];
    /* 0x0E8 */ OSMesgQueue rdpMQ;
    /* 0x100 */ OSMesg rdpMsgBuf[NN_SC_MAX_MESGS];
    /* 0x120 */ OSMesgQueue waitMQ;
    /* 0x138 */ OSMesg waitMsgBuf[NN_SC_MAX_MESGS];
    /* 0x158 */ OSThread schedulerThread;
    /* 0x308 */ OSThread audioThread;
    /* 0x4B8 */ OSThread graphicsThread;
    /* 0x668 */ NNScClient* clientList;
    /* 0x66C */ OSScTask* curGraphicsTask;
    /* 0x670 */ OSScTask* curAudioTask;
    /* 0x674 */ OSScTask* graphicsTaskSuspended;
    /* 0x678 */ u32 firstTime;
};
SIZE_ASSERT(NNSched, 0x680);

/* Timings of one frame, in microseconds since its retrace. */
struct NNScPerf {
    /* 0x000 */ u32 gtask_cnt;
    /* 0x004 */ u32 autask_cnt;
    /* 0x008 */ u64 retrace_time;
    /* 0x010 */ u64 gtask_stime[NN_SC_GTASK_NUM];
    /* 0x050 */ u64 rdp_etime[NN_SC_GTASK_NUM];
    /* 0x090 */ u64 rsp_etime[NN_SC_GTASK_NUM];
    /* 0x0D0 */ u64 autask_stime[NN_SC_AUTASK_NUM];
    /* 0x0F0 */ u64 autask_etime[NN_SC_AUTASK_NUM];
    /* 0x110 */ u64 pad110;
};
SIZE_ASSERT(NNScPerf, 0x118);

#endif
