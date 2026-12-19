#ifndef SRC_SEG2_ROUND_HUD_H
#define SRC_SEG2_ROUND_HUD_H

#include "common.h"
#include "types/round_hud.h"

extern "C" {
extern RoundHud* gRoundHud;
// The clock second last warned about, the crash hints (pairs of lines) and the low-paper blink
// counter.
extern s32 sLastClockSecond;
extern const char* gCrashQuips[];
extern s32 sLowPaperBlink;
}

#endif
