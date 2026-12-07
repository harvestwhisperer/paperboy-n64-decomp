#include "common.h"
#include "types/nnsched.h"
#include "src/main/nnsched.h"

u32 framecont = 0;
u32 nnsc_perf_index = 0;
u32 nnsc_perf_flag = 0;
NNScPerf* nnsc_perf_ptr = NULL;
u64 nnScStack[NN_SC_STACKSIZE / sizeof(u64)] = { 0 };
u64 nnScAudioStack[NN_SC_STACKSIZE / sizeof(u64)] = { 0 };
u64 nnScGraphicsStack[NN_SC_STACKSIZE / sizeof(u64)] = { 0 };
static NNScPerf nnsc_perf[NN_SC_PERF_NUM];
static NNScPerf* nnsc_perf_inptr;

void nnScCreateScheduler(NNSched* sc) {
    sc->firstTime = 1;
    sc->retraceMsg = NN_SC_RETRACE_MSG;
    sc->curGraphicsTask = NULL;
    sc->curAudioTask = NULL;
    sc->graphicsTaskSuspended = NULL;
    sc->clientList = NULL;
    sc->prenmiMsg = NN_SC_PRE_NMI_MSG;
    osCreateMesgQueue(&sc->retraceMQ, sc->retraceMsgBuf, NN_SC_MAX_MESGS);
    osCreateMesgQueue(&sc->rspMQ, sc->rspMsgBuf, NN_SC_MAX_MESGS);
    osCreateMesgQueue(&sc->rdpMQ, sc->rdpMsgBuf, NN_SC_MAX_MESGS);
    osCreateMesgQueue(&sc->graphicsRequestMQ, sc->graphicsRequestBuf, NN_SC_MAX_MESGS);
    osCreateMesgQueue(&sc->audioRequestMQ, sc->audioRequestBuf, NN_SC_MAX_MESGS);
    osCreateMesgQueue(&sc->waitMQ, sc->waitMsgBuf, NN_SC_MAX_MESGS);
    osViSetEvent(&sc->retraceMQ, (OSMesg)NN_SC_VIDEO_EVENT, 1);
    osSetEventMesg(OS_EVENT_SP, &sc->rspMQ, (OSMesg)NN_SC_SP_EVENT);
    osSetEventMesg(OS_EVENT_DP, &sc->rdpMQ, (OSMesg)NN_SC_DP_EVENT);
    osSetEventMesg(OS_EVENT_PRENMI, &sc->retraceMQ, (OSMesg)NN_SC_PRE_NMI_EVENT);
    osCreateThread(&sc->schedulerThread, 0x13, (void (*)(void*))nnScEventHandler, sc, nnScStack + NN_SC_STACKSIZE / sizeof(u64), 0x78);
    osStartThread(&sc->schedulerThread);
    osCreateThread(&sc->audioThread, 0x12, (void (*)(void*))nnScExecuteAudio, sc, nnScAudioStack + NN_SC_STACKSIZE / sizeof(u64), 0x6E);
    osStartThread(&sc->audioThread);
    osCreateThread(&sc->graphicsThread, 0x11, (void (*)(void*))nnScExecuteGraphics, sc, nnScGraphicsStack + NN_SC_STACKSIZE / sizeof(u64), 0x64);
    osStartThread(&sc->graphicsThread);
}

void nnScEventHandler(NNSched* sc) {
    OSMesg msg = (OSMesg)0;
    while (1) {
        osRecvMesg(&sc->retraceMQ, &msg, OS_MESG_BLOCK);
        framecont++;
        switch ((s32)msg) {
            case NN_SC_VIDEO_EVENT:
                nnScEventBroadcast(sc, &sc->retraceMsg);
                if (nnsc_perf_flag == 0) {
                    nnsc_perf_flag++;
                    nnsc_perf_ptr = &nnsc_perf[nnsc_perf_index];
                    nnsc_perf_index = (nnsc_perf_index + 1) & 3;
                    nnsc_perf_inptr = &nnsc_perf[nnsc_perf_index];
                    nnsc_perf_inptr->autask_cnt = 0;
                    nnsc_perf_inptr->gtask_cnt = 0;
                    nnsc_perf_inptr->retrace_time = ((u64)osGetTime() << 6) / 0xBB8ULL;
                }
                break;
            case NN_SC_PRE_NMI_EVENT:
                nnScEventBroadcast(sc, &sc->prenmiMsg);
                break;
        }
    }
}

void nnScExecuteAudio(NNSched* sc) {
    OSMesg msg = (OSMesg)0;
    OSScTask* task = (OSScTask*)0;
    OSScTask* gfxTask = (OSScTask*)0;
    u32 yieldFlag = 0;
    u32 task_cnt;
    while (1) {
        osRecvMesg(&sc->audioRequestMQ, (OSMesg*)&task, OS_MESG_BLOCK);
        osWritebackDCacheAll();
        yieldFlag = 0;
        gfxTask = sc->curGraphicsTask;
        if (gfxTask) {
            osSpTaskYield();
            osRecvMesg(&sc->rspMQ, &msg, OS_MESG_BLOCK);
            if (osSpTaskYielded(&gfxTask->list)) {
                yieldFlag = 1;
            } else {
                yieldFlag = 2;
            }
        }
        if (nnsc_perf_inptr->autask_cnt < NN_SC_AUTASK_NUM) {
            task_cnt = nnsc_perf_inptr->autask_cnt;
            nnsc_perf_inptr->autask_stime[task_cnt] = ((u64)osGetTime() << 6) / 0xBB8ULL - nnsc_perf_inptr->retrace_time;
        }
        sc->curAudioTask = task;
        osSpTaskLoad(&task->list);
        osSpTaskStartGo(&task->list);
        osRecvMesg(&sc->rspMQ, &msg, OS_MESG_BLOCK);
        sc->curAudioTask = NULL;
        if (nnsc_perf_inptr->autask_cnt < NN_SC_AUTASK_NUM) {
            nnsc_perf_inptr->autask_etime[task_cnt] = ((u64)osGetTime() << 6) / 0xBB8ULL - nnsc_perf_inptr->retrace_time;
            nnsc_perf_inptr->autask_cnt++;
        }
        if (sc->graphicsTaskSuspended) {
            osSendMesg(&sc->waitMQ, &msg, OS_MESG_BLOCK);
        }
        if (yieldFlag == 1) {
            osSpTaskLoad(&gfxTask->list);
            osSpTaskStartGo(&gfxTask->list);
        } else if (yieldFlag == 2) {
            osSendMesg(&sc->rspMQ, &msg, OS_MESG_BLOCK);
        }
        osSendMesg(task->msgQ, task->msg, OS_MESG_BLOCK);
    }
}

void nnScExecuteGraphics(NNSched* sc) {
    OSMesg msg = (OSMesg)0;
    OSScTask* task;
    u32 task_cnt;
    while (1) {
        osRecvMesg(&sc->graphicsRequestMQ, (OSMesg*)&task, OS_MESG_BLOCK);
        osWritebackDCacheAll();
        nnScWaitTaskReady(sc, task);
        if (sc->curAudioTask) {
            sc->graphicsTaskSuspended = task;
            osRecvMesg(&sc->waitMQ, &msg, OS_MESG_BLOCK);
            sc->graphicsTaskSuspended = NULL;
        }
        if (nnsc_perf_inptr->gtask_cnt < NN_SC_GTASK_NUM) {
            task_cnt = nnsc_perf_inptr->gtask_cnt;
            nnsc_perf_inptr->gtask_stime[task_cnt] = ((u64)osGetTime() << 6) / 0xBB8ULL - nnsc_perf_inptr->retrace_time;
        }
        sc->curGraphicsTask = task;
        osSpTaskLoad(&task->list);
        osSpTaskStartGo(&task->list);
        osRecvMesg(&sc->rspMQ, &msg, OS_MESG_BLOCK);
        sc->curGraphicsTask = NULL;
        if (nnsc_perf_inptr->gtask_cnt < NN_SC_GTASK_NUM) {
            nnsc_perf_inptr->rsp_etime[task_cnt] = ((u64)osGetTime() << 6) / 0xBB8ULL - nnsc_perf_inptr->retrace_time;
        }
        osRecvMesg(&sc->rdpMQ, &msg, OS_MESG_BLOCK);
        if (nnsc_perf_inptr->gtask_cnt < NN_SC_GTASK_NUM) {
            nnsc_perf_inptr->rdp_etime[task_cnt] = ((u64)osGetTime() << 6) / 0xBB8ULL - nnsc_perf_inptr->retrace_time;
            nnsc_perf_inptr->gtask_cnt++;
        }
        if (task->flags & OS_SC_SWAPBUFFER) {
            osViSwapBuffer(task->framebuffer);
            nnsc_perf_flag = 0;
        }
        osSendMesg(task->msgQ, task->msg, OS_MESG_BLOCK);
    }
}

// Copies of nnScAddClient and nnScRemoveClient, inlined into func_8000717C.
static inline void addClient(NNSched* sc, NNScClient* c, OSMesgQueue* msgQ) {
    OSIntMask mask;
    mask = osSetIntMask(OS_IM_NONE);
    c->msgQ = msgQ;
    c->next = sc->clientList;
    sc->clientList = c;
    osSetIntMask(mask);
}

static inline void removeClient(NNSched* sc, NNScClient* c) {
    NNScClient* client = sc->clientList;
    NNScClient* prev = NULL;
    OSIntMask mask;
    mask = osSetIntMask(OS_IM_NONE);
    while (client != NULL) {
        if (client == c) {
            if (prev) {
                prev->next = c->next;
            } else {
                sc->clientList = c->next;
            }
            break;
        }
        prev = client;
        client = client->next;
    }
    osSetIntMask(mask);
}

void nnScWaitTaskReady(NNSched* sc, OSScTask* task) {
    OSMesg msg = (OSMesg)0;
    NNScClient client;
    void* fb = task->framebuffer;
    while (osViGetCurrentFramebuffer() == fb || osViGetNextFramebuffer() == fb) {
        addClient(sc, &client, &sc->waitMQ);
        osRecvMesg(&sc->waitMQ, &msg, OS_MESG_BLOCK);
        removeClient(sc, &client);
    }
}

void nnScEventBroadcast(NNSched* sc, u32* msg) {
    NNScClient* client;
    for (client = sc->clientList; client != NULL; client = client->next) {
        osSendMesg(client->msgQ, (OSMesg)msg, OS_MESG_NOBLOCK);
    }
}

void nnScRemoveClient(NNSched* sc, NNScClient* c) {
    NNScClient* client = sc->clientList;
    NNScClient* prev = NULL;
    OSIntMask mask;
    mask = osSetIntMask(OS_IM_NONE);
    while (client != NULL) {
        if (client == c) {
            if (prev) {
                prev->next = c->next;
            } else {
                sc->clientList = c->next;
            }
            break;
        }
        prev = client;
        client = client->next;
    }
    osSetIntMask(mask);
}

void nnScAddClient(NNSched* sc, NNScClient* c, OSMesgQueue* msgQ) {
    OSIntMask mask;
    mask = osSetIntMask(OS_IM_NONE);
    c->msgQ = msgQ;
    c->next = sc->clientList;
    sc->clientList = c;
    osSetIntMask(mask);
}

OSMesgQueue* nnScGetGfxMQ(NNSched* sc) {
    return &sc->graphicsRequestMQ;
}

OSMesgQueue* nnScGetAudioMQ(NNSched* sc) {
    return &sc->audioRequestMQ;
}
