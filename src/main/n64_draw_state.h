#ifndef SRC_MAIN_N64_DRAW_STATE_H
#define SRC_MAIN_N64_DRAW_STATE_H

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif
/* The scheduler thread's stack (osCreateScheduler gets its end). */
extern u64 gSchedulerStack[0x2000 / sizeof(u64)];
#ifdef __cplusplus
}
#endif

#endif
