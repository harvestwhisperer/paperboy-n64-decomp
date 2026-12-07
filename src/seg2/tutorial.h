#ifndef SRC_SEG2_TUTORIAL_H
#define SRC_SEG2_TUTORIAL_H

#include "common.h"
#include "types/tutorial.h"

extern "C" {
extern Tutorial* gTutorial;
extern const char* gTutorialTexts[]; // the steps' texts ("NONE" first)
}

#endif
