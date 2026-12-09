#ifndef SRC_SEG3_UI_ROUND_RESULTS_H
#define SRC_SEG3_UI_ROUND_RESULTS_H

#include "common.h"

extern "C" {
// The results screen's step: 3 the houses, 4 the other results, 5 done.
extern s32 gResultsStep;
extern const char* gSecretCodes[]; // each level's secret code (hard), by level
}

#endif
