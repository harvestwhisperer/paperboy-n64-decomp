#include "common.h"
#include "types/nnsched.h"
#include "src/main/tu_7660.h"

u32 D_80064470 = 0;
u32 D_80064474 = 0;
u32 D_80064478 = 0;
NNScPerf* D_8006447C = NULL;
u64 D_80064480[NN_SC_STACKSIZE / sizeof(u64)] = { 0 };
u64 D_80066480[NN_SC_STACKSIZE / sizeof(u64)] = { 0 };
u64 D_80068480[NN_SC_STACKSIZE / sizeof(u64)] = { 0 };
static NNScPerf D_80078EF0[NN_SC_PERF_NUM];
static NNScPerf* D_80079350;

void func_80006A60(NNSched* sc) {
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
    osCreateThread(&sc->schedulerThread, 0x13, (void (*)(void*))func_80006C10, sc, D_80064480 + NN_SC_STACKSIZE / sizeof(u64), 0x78);
    osStartThread(&sc->schedulerThread);
    osCreateThread(&sc->audioThread, 0x12, (void (*)(void*))func_80006D50, sc, D_80066480 + NN_SC_STACKSIZE / sizeof(u64), 0x6E);
    osStartThread(&sc->audioThread);
    osCreateThread(&sc->graphicsThread, 0x11, (void (*)(void*))func_80006F50, sc, D_80068480 + NN_SC_STACKSIZE / sizeof(u64), 0x64);
    osStartThread(&sc->graphicsThread);
}

void func_80006C10(NNSched* sc) {
    OSMesg msg = (OSMesg)0;
    while (1) {
        osRecvMesg(&sc->retraceMQ, &msg, OS_MESG_BLOCK);
        D_80064470++;
        switch ((s32)msg) {
            case NN_SC_VIDEO_EVENT:
                func_80007294(sc, &sc->retraceMsg);
                if (D_80064478 == 0) {
                    D_80064478++;
                    D_8006447C = &D_80078EF0[D_80064474];
                    D_80064474 = (D_80064474 + 1) & 3;
                    D_80079350 = &D_80078EF0[D_80064474];
                    D_80079350->autask_cnt = 0;
                    D_80079350->gtask_cnt = 0;
                    D_80079350->retrace_time = ((u64)osGetTime() << 6) / 0xBB8ULL;
                }
                break;
            case NN_SC_PRE_NMI_EVENT:
                func_80007294(sc, &sc->prenmiMsg);
                break;
        }
    }
}

void func_80006D50(NNSched* sc) {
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
        if (D_80079350->autask_cnt < NN_SC_AUTASK_NUM) {
            task_cnt = D_80079350->autask_cnt;
            D_80079350->autask_stime[task_cnt] = ((u64)osGetTime() << 6) / 0xBB8ULL - D_80079350->retrace_time;
        }
        sc->curAudioTask = task;
        osSpTaskLoad(&task->list);
        osSpTaskStartGo(&task->list);
        osRecvMesg(&sc->rspMQ, &msg, OS_MESG_BLOCK);
        sc->curAudioTask = NULL;
        if (D_80079350->autask_cnt < NN_SC_AUTASK_NUM) {
            D_80079350->autask_etime[task_cnt] = ((u64)osGetTime() << 6) / 0xBB8ULL - D_80079350->retrace_time;
            D_80079350->autask_cnt++;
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

void func_80006F50(NNSched* sc) {
    OSMesg msg = (OSMesg)0;
    OSScTask* task;
    u32 task_cnt;
    while (1) {
        osRecvMesg(&sc->graphicsRequestMQ, (OSMesg*)&task, OS_MESG_BLOCK);
        osWritebackDCacheAll();
        func_8000717C(sc, task);
        if (sc->curAudioTask) {
            sc->graphicsTaskSuspended = task;
            osRecvMesg(&sc->waitMQ, &msg, OS_MESG_BLOCK);
            sc->graphicsTaskSuspended = NULL;
        }
        if (D_80079350->gtask_cnt < NN_SC_GTASK_NUM) {
            task_cnt = D_80079350->gtask_cnt;
            D_80079350->gtask_stime[task_cnt] = ((u64)osGetTime() << 6) / 0xBB8ULL - D_80079350->retrace_time;
        }
        sc->curGraphicsTask = task;
        osSpTaskLoad(&task->list);
        osSpTaskStartGo(&task->list);
        osRecvMesg(&sc->rspMQ, &msg, OS_MESG_BLOCK);
        sc->curGraphicsTask = NULL;
        if (D_80079350->gtask_cnt < NN_SC_GTASK_NUM) {
            D_80079350->rsp_etime[task_cnt] = ((u64)osGetTime() << 6) / 0xBB8ULL - D_80079350->retrace_time;
        }
        osRecvMesg(&sc->rdpMQ, &msg, OS_MESG_BLOCK);
        if (D_80079350->gtask_cnt < NN_SC_GTASK_NUM) {
            D_80079350->rdp_etime[task_cnt] = ((u64)osGetTime() << 6) / 0xBB8ULL - D_80079350->retrace_time;
            D_80079350->gtask_cnt++;
        }
        if (task->flags & OS_SC_SWAPBUFFER) {
            osViSwapBuffer(task->framebuffer);
            D_80064478 = 0;
        }
        osSendMesg(task->msgQ, task->msg, OS_MESG_BLOCK);
    }
}

// Copies of func_80007370 and func_800072E0, inlined into func_8000717C.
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

void func_8000717C(NNSched* sc, OSScTask* task) {
    OSMesg msg = (OSMesg)0;
    NNScClient client;
    void* fb = task->framebuffer;
    while (osViGetCurrentFramebuffer() == fb || osViGetNextFramebuffer() == fb) {
        addClient(sc, &client, &sc->waitMQ);
        osRecvMesg(&sc->waitMQ, &msg, OS_MESG_BLOCK);
        removeClient(sc, &client);
    }
}

void func_80007294(NNSched* sc, u32* msg) {
    NNScClient* client;
    for (client = sc->clientList; client != NULL; client = client->next) {
        osSendMesg(client->msgQ, (OSMesg)msg, OS_MESG_NOBLOCK);
    }
}

void func_800072E0(NNSched* sc, NNScClient* c) {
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

void func_80007370(NNSched* sc, NNScClient* c, OSMesgQueue* msgQ) {
    OSIntMask mask;
    mask = osSetIntMask(OS_IM_NONE);
    c->msgQ = msgQ;
    c->next = sc->clientList;
    sc->clientList = c;
    osSetIntMask(mask);
}

OSMesgQueue* func_800073C8(NNSched* sc) {
    return &sc->graphicsRequestMQ;
}

OSMesgQueue* func_800073D0(NNSched* sc) {
    return &sc->audioRequestMQ;
}
