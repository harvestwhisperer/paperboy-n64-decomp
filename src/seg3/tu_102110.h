#ifndef SRC_SEG3_TU_102110_H
#define SRC_SEG3_TU_102110_H

#include "common.h"

class UiElement;

extern "C" {
// Called by tu_A2C70 on each kind-8 element it shows.
void UiScrollList_Relayout(UiElement* e);
}

#endif
