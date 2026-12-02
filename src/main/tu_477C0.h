#ifndef SRC_MAIN_TU_477C0_H
#define SRC_MAIN_TU_477C0_H

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif

#include <PR/sched.h>

/* Request messages, 0x20 bytes each, starting with the request code (a short): 7 query the
 * controllers, 10-23 the Controller Pak / Rumble Pak calls. D_800766C0 (code 0) is the reply. */
extern char D_800766A0[];
extern char D_800766C0[];
extern char D_800766E0[];
extern char D_80076700[];
extern char D_80076720[];
extern char D_80076740[];
extern char D_80076760[];
extern char D_80076780[];
extern char D_800767A0[];
extern char D_800767C0[];
extern char D_800767E0[];
extern char D_80076800[];
extern char D_80076820[];
extern char D_80076840[];
extern char D_80076860[];
extern char D_80076880[];
/* Set once the controller thread runs. */
extern s32 D_800768A0;
/* Called after each controller read. */
extern void (*D_800768A4)(void);

/* Request queue (the scheduler's retrace messages arrive here too) and its buffer. */
extern OSMesgQueue D_800AE7C0;
extern OSMesg D_800AE7E0[];
/* Reply queue and its buffer. */
extern OSMesgQueue D_800AE820;
extern OSMesg D_800AE838[];
/* SI event queue and its buffer. */
extern OSMesgQueue D_800AE840;
extern OSMesg D_800AE858[];
extern OSMesgQueue D_800AE860;
extern OSMesg D_800AE878[];
/* The controller thread's scheduler client. */
extern OSScClient D_800AE880;

/* Controller thread: serves the requests posted to D_800AE7C0. */
void func_80046E40(void* arg);
/* Sets the callback run after each controller read. */
void func_800473B8(void (*fn)(void));

#ifdef __cplusplus
}
#endif

#endif
