#ifndef SRC_SEG2_DEMO_RECORDING_H
#define SRC_SEG2_DEMO_RECORDING_H

#include "common.h"
#include "types/demo_recording.h"

// The last DemoRecording constructed (cleared by its destructor): the pool owner.
extern DemoRecording* gDemoRecording;

#endif
