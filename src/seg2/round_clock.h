#ifndef SRC_SEG2_ROUND_CLOCK_H
#define SRC_SEG2_ROUND_CLOCK_H

#include "common.h"

class RoundClock;
class GameSession;

extern "C" {
extern RoundClock* gRoundClock;
u32 SpanTimer_Now(void);
void SpanTimer_Invalidate(void);
u32 SpanTimer_GetMean(void);
void SpanTimer_End(void);
void SpanTimer_Start(void);
void SpanTimer_Reset(void);
extern s32 D_801274D4;
extern u32 gFrameTimeIndex;
extern u32 gLastFrameTime;
extern u32 gSpanTimerTotal;
extern s32 gSpanTimerCurrent;
extern u32 gSpanTimerCount;
extern u32 gFrameTimes[15];
}

#endif
