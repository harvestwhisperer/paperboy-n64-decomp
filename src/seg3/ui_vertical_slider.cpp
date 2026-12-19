#include "common.h"
#include "types/ui_vertical_slider.h"
#include "types/world_object.h"
#include "types/ui_command_registry.h"
#include "src/seg2/ui_commands.h"

// An unused "NULL" of a header's inline function.
static inline const char* nullName() {
    return "NULL";
}

void UiVerticalSlider::focusOut() {
    UiCommandRegistry* events = gUiCommandRegistry;
    events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_UNFOCUS, 0);
    step = 0;
}

void UiVerticalSlider::focusIn() {
    MenuSlider::focusIn();
    UiCommandRegistry* events = gUiCommandRegistry;
    events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_FOCUS, 0);
}

// Action 6: stops and reports the value (event 0x5B).
void UiVerticalSlider::releaseUp() {
    step = 0;
    UiCommandRegistry* events = gUiCommandRegistry;
    events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_UP, getSliderValue());
}

s32 UiVerticalSlider::pressUp() {
    step = 1;
    return 1;
}

s32 UiVerticalSlider::render() {
    MenuSlider::render();
    return 0;
}

// Action 8: stops and reports the value (event 0x5C).
void UiVerticalSlider::releaseDown() {
    step = 0;
    UiCommandRegistry* events = gUiCommandRegistry;
    events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_DOWN, getSliderValue());
}

s32 UiVerticalSlider::pressDown() {
    step = -1;
    return 1;
}

UiVerticalSlider::~UiVerticalSlider() {
}

UiVerticalSlider::UiVerticalSlider() {
}

void UiVerticalSlider::release() {
    MenuSlider::release();
}

void UiVerticalSlider::advance(s32 dt) {
    MenuSlider::advance(dt);
}

void UiVerticalSlider::reset() {
    MenuSlider::reset();
}
