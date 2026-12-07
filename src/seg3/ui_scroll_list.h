#ifndef SRC_SEG3_UI_SCROLL_LIST_H
#define SRC_SEG3_UI_SCROLL_LIST_H

#include "common.h"

class UiElement;

extern "C" {
// Called by ui_manager on each kind-8 element it shows.
void UiScrollList_Relayout(UiElement* e);
}

#endif
