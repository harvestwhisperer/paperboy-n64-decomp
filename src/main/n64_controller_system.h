#ifndef SRC_MAIN_N64_CONTROLLER_SYSTEM_H
#define SRC_MAIN_N64_CONTROLLER_SYSTEM_H

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif

#include <PR/sched.h>

/* Controller thread: serves the requests posted to gContRequestMQ. */
void ControllerSystem_ThreadMain(void* arg);
/* Sets the callback run after each controller read. */
void ControllerSystem_SetReadCallback(void (*fn)(void));

#ifdef __cplusplus
}
#endif

#endif
