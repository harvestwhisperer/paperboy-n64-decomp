#include "common.h"
#include "types/ui_caption.h"
#include "types/world_object.h"
#include "src/seg2/ui_commands.h"
#include "src/seg2/text_renderer.h"

// An unused "NULL" of a header's inline function.
static inline const char* nullName() {
    return "NULL";
}

void UiCaption::focusOut() {
}

void UiCaption::select() {
}

s32 UiCaption::pressRight() {
    return 1;
}

s32 UiCaption::pressLeft() {
    return 1;
}

void UiCaption::releaseRight() {
}

void UiCaption::releaseLeft() {
}

s32 UiCaption::pressDown() {
    return 1;
}

void UiCaption::releaseDown() {
}

s32 UiCaption::pressUp() {
    return 1;
}

void UiCaption::releaseUp() {
}

void UiCaption::pressCLeft() {
}

void UiCaption::pressCUp() {
}

void UiCaption::pressCDown() {
}

void UiCaption::pressCRight() {
}

void UiCaption::setElapsed(s32 elapsed) {
    this->elapsed = elapsed;
}

void UiCaption::reset() {
    UiElement::reset();
    shown = TRUE;
    timer = 0;
    pos = 0;
    delay = 0;
    elapsed = 0;
}

void UiCaption::advance(s32 dt) {
    obj->update(dt);
    ObjectRecord_Props5* desc = (ObjectRecord_Props5*)props;
    if (desc->blinks) {
        updateBlink(dt, desc);
    }
    if (desc->scrolls) {
        updateScroll(dt, desc);
    }
}

// Scrolls the caption up or down by scrollStep, wrapping back to its start.
void UiCaption::updateScroll(s32 dt, ObjectRecord_Props5* desc) {
    TextRenderer* text = gTextRenderer;
    if (desc->direction == 0) {
        f32 limit = desc->top;
        if (pos < limit + text->getWidth(desc->caption)) {
            pos = pos + desc->scrollStep;
        } else {
            pos = desc->start;
        }
    }
    if (desc->direction == 1) {
        f32 limit = desc->bottom;
        if (limit - text->getWidth(desc->caption) < pos) {
            pos = pos - desc->scrollStep;
        } else {
            pos = desc->start;
        }
    }
}

void UiCaption::release() {
    UiElement::release();
}

UiCaption::UiCaption() {
}

UiCaption::~UiCaption() {
}

void UiCaption::focusIn() {
    delay = ((ObjectRecord_Props5*)props)->delay;
    UiCommandRegistry* events = gUiCommandRegistry;
    events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_FOCUS, 0);
}

// Blinks the caption: shown for onTime, hidden for offTime, until duration is up.
void UiCaption::updateBlink(s32 dt, ObjectRecord_Props5* desc) {
    if (delay <= 0.0f) {
        s32 running = FALSE;
        if (desc->duration == 0 || elapsed < desc->duration) {
            running = TRUE;
        }
        if (running) {
            if (shown) {
                if (desc->onTime < timer) {
                    shown = !shown;
                    timer = 0;
                } else {
                    timer += dt;
                }
            } else if (desc->offTime < timer) {
                shown = TRUE;
                timer = 0;
            } else {
                timer += dt;
            }
        }
    }
    if (delay > 0.0f) {
        delay -= dt;
    }
    if (desc->duration != 0) {
        elapsed += dt;
        if (elapsed >= desc->duration) {
            elapsed = 0;
            shown = FALSE;
            desc->setHidden(1);
            disappear();
        }
    }
}

static inline UiCaption_Style* styleOf(ObjectRecord_Props5* desc) {
    return &desc->style;
}

static inline f32 bottomOf(ObjectRecord_Props5* desc) {
    return desc->bottom;
}

static inline f32 topOf(ObjectRecord_Props5* desc) {
    return desc->top;
}

// Draws the caption: blinking, scrolling, or still.
s32 UiCaption::render() {
    TextRenderer* text = gTextRenderer;
    text->scale = 1.0f;
    ObjectRecord_Props5* desc = (ObjectRecord_Props5*)props;
    if (desc != NULL) {
        UiCaption_Style* style = styleOf(desc);
        u8 colour = style->colour;
        if (colour >= 7) {
            colour = 0;
        }
        if (style->scale == 0xFF) {
            text->scale = 1.0f;
        } else {
            text->scale = style->scale / 100.0f;
        }
        if (shown && desc->blinks && delay <= 0.0f) {
            text->color = colour;
            text->align = 1;
            text->drawFormatted(desc->caption, this, pos, 0.0f, 1.0f, 1);
        } else if (shown && desc->scrolls) {
            text->color = colour;
            text->align = 0;
            text->drawClipped(desc->caption, this, pos, 0.0f, bottomOf(desc), topOf(desc));
        } else {
            s32 still = FALSE;
            if (!desc->scrolls) {
                still = !desc->blinks;
            }
            if (still) {
                text->color = colour;
                text->align = 1;
                text->drawFormatted(desc->caption, this, 0.0f, 0.0f, 1.2f, 1);
            }
        }
        text->align = 1;
    }
    return 0;
}
