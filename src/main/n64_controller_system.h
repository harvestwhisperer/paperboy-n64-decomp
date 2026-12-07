#ifndef SRC_MAIN_N64_CONTROLLER_SYSTEM_H
#define SRC_MAIN_N64_CONTROLLER_SYSTEM_H

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif

#include <PR/sched.h>

/* Request messages, 0x20 bytes each, starting with the request code (a short): 7 query the
 * controllers, 10-23 the Controller Pak / Rumble Pak calls. gContReplyMsg (code 0) is the reply. */
extern char gContQueryMsg[];
extern char gContReplyMsg[];
extern char gPfsIsPlugMsg[];
extern char gPfsInitPakMsg[];
extern char gPfsAllocateFileMsg[];
extern char gPfsFindFileMsg[];
extern char gPfsDeleteFileMsg[];
extern char gPfsReadWriteFileMsg[];
extern char gPfsRepairIdMsg[];
extern char gMotorInitMsg[];
extern char gMotorStartMsg[];
extern char gMotorStopMsg[];
extern char gMotorForceStopMsg[];
extern char gPfsNumFilesMsg[];
extern char gPfsFileStateMsg[];
extern char gPfsFreeBlocksMsg[];
/* Set once the controller thread runs. */
extern s32 gContThreadStarted;
/* Called after each controller read. */
extern void (*gContReadCallback)(void);

/* Request queue (the scheduler's retrace messages arrive here too) and its buffer. */
extern OSMesgQueue gContRequestMQ;
extern OSMesg gContRequestMsgBuf[];
/* Reply queue and its buffer. */
extern OSMesgQueue gContReplyMQ;
extern OSMesg gContReplyMsgBuf[];
/* SI event queue and its buffer. */
extern OSMesgQueue gContSiMQ;
extern OSMesg gContSiMsgBuf[];
extern OSMesgQueue gContSpareMQ;
extern OSMesg gContSpareMsgBuf[];
/* The controller thread's scheduler client. */
extern OSScClient gContScClient;

/* Controller thread: serves the requests posted to D_800AE7C0. */
void ControllerSystem_ThreadMain(void* arg);
/* Sets the callback run after each controller read. */
void ControllerSystem_SetReadCallback(void (*fn)(void));

#ifdef __cplusplus
}
#endif

#endif
