#include "common.h"
#include "types/menu_text_scroller.h"
#include "types/ui_manager.h"
#include "types/ui_command_registry.h"
#include "types/text_renderer.h"
#include "types/game.h"
#include "types/app.h"
#include "types/world_object.h"
#include "types/render/gol_render_device.h"
#include "src/main/game_context.h"
#include "src/seg2/ui_commands.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/text_renderer.h"

INCLUDE_RODATA("src/seg3/menu_text_scroller", D_8012A1E0);

// Draws the lines inside the window (heights -8..12), fading those near its edges.
s32 MenuTextScroller::render() {
    ObjectRecord_Props6* p = (ObjectRecord_Props6*)props;
    TextRenderer* text = gTextRenderer;
    text->scale = 0.8f;
    text->unkC = 1;
    text->unk14 = 1;
    u32 i = first;
    f32 y = pos;
    for (; i < count; i++) {
        if (y >= -8.0f && y <= 12.0f) {
            s32 alpha = 255;
            if (y < -7.0f) {
                alpha = 255 - (s32)((-7.0f - y) * 255.0f);
            }
            if (y > 11.0f) {
                alpha = 255 - (s32)((y - 11.0f) * 255.0f);
            }
            if (alpha < 0) {
                alpha = 0;
            } else if (alpha > 255) {
                alpha = 255;
            }
            ((GolRenderDevice*)gGameContextPtr->unk48->unk78)->setAlphaOverride(alpha, 1);
            text->drawFormatted((char*)&p->entries[i], this, 0.0f, y, 1.0f, 0);
            ((GolRenderDevice*)gGameContextPtr->unk48->unk78)->clearAlphaOverride();
        }
        y -= lineHeight;
    }
    return 0;
}

s32 MenuTextScroller::pressLeft() {
    return 1;
}

s32 MenuTextScroller::pressRight() {
    return 1;
}

void MenuTextScroller::select() {
}

void MenuTextScroller::focusOut() {
}

// The stub lacks the vtable's 8-byte alignment.
__asm__(".pushsection .rodata\n    .align 3\n.popsection\n");
INCLUDE_RODATA("src/seg3/menu_text_scroller", _vt.16MenuTextScroller);

// Starts the lines below the window.
void MenuTextScroller::focusIn() {
    ObjectRecord_Props6* p = (ObjectRecord_Props6*)props;
    first = 0;
    lineHeight = 1.2f;
    count = p->lineCount;
    pos = -10.0f;
    end = (u32)p->lineCount * lineHeight + 12.0f;
    UiCommandRegistry* events = gUiCommandRegistry;
    events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_FOCUS, 0);
}

MenuTextScroller::~MenuTextScroller() {
}

MenuTextScroller::MenuTextScroller() {
}

void MenuTextScroller::release() {
    UiElement::release();
}

// Scrolls; once the last line has left, starts again below and tells the hub.
void MenuTextScroller::advance(s32 dt) {
    obj->update(dt);
    pos += dt * 0.001f;
    if (pos >= end) {
        pos = -12.0f;
        gUiManager->handleAction(0);
    }
}

void MenuTextScroller::reset() {
    UiElement::reset();
}

void MenuTextScroller::vfunc74() {
}

void MenuTextScroller::vfunc73() {
}

void MenuTextScroller::vfunc72() {
}

void MenuTextScroller::vfunc71() {
}

void MenuTextScroller::releaseUp() {
}

s32 MenuTextScroller::pressUp() {
    return 1;
}

void MenuTextScroller::releaseDown() {
}

s32 MenuTextScroller::pressDown() {
    return 1;
}

void MenuTextScroller::releaseLeft() {
}

void MenuTextScroller::releaseRight() {
}
