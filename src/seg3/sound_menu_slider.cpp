#include "common.h"
#include "types/sound_menu_slider.h"
#include "types/world_object.h"
#include "types/track_obj.h"
#include "types/object_name_table.h"
#include "types/ui_command_registry.h"
#include "types/text_renderer.h"
#include "types/n64_model.h"
#include "types/gol_model_entity.h"
#include "types/sfx.h"
#include "src/main/sfx_player.h"
#include "src/seg2/object_name_table.h"
#include "src/seg2/ui_commands.h"
#include "src/seg2/text_renderer.h"

INCLUDE_RODATA("src/seg3/sound_menu_slider", D_8012A780);

// The "SDSE" and "SDM" sliders stand on the skeleton root of "SDRD" ("SDM" also draws "BACK"
// there); then the slider's own drawing.
#ifdef NON_MATCHING
// differs: s0/s1 swapped (the properties pointer, the flag)
s32 SoundMenuSlider::render() {
    Vec3f pos;
    Mat3f rot;
    Vec3f offset;
    Vec3f root;

    memset(&pos, 0, sizeof(pos));
    memset(&offset, 0, sizeof(offset));
    s32 sound = FALSE;
    ObjectRecord_Props* desc = props;
    if (strcmp(desc->names[0], "SDSE") == 0) {
        sound = TRUE;
    } else if (strcmp(desc->names[0], "SDM") == 0) {
        sound = TRUE;
    }
    if (sound) {
        GameObject* anchor = gObjectNameTable->find("SDRD");
        if (strcmp(desc->names[0], "SDM") == 0) {
            TextRenderer* text = gTextRenderer;
            text->scale = 1.2f;
            text->unk14 = 1;
            text->draw("BACK", anchor, -1.0f, -5.3f, 4.0f);
        }
        anchor->obj->obj->getSkeletonPos(&root);
        anchor->obj->obj->getRotation(&rot);
        pos.x = offset.x * rot.m[0][0];
        pos.y = offset.x * rot.m[0][1];
        pos.z = offset.x * rot.m[0][2];
        pos.x += offset.y * rot.m[1][0];
        pos.y += offset.y * rot.m[1][1];
        pos.z += offset.y * rot.m[1][2];
        pos.x += offset.z * rot.m[2][0];
        pos.y += offset.z * rot.m[2][1];
        pos.z += offset.z * rot.m[2][2];
        f32 scale = anchor->obj->obj->model->scale;
        pos.x += root.x * scale;
        pos.y += root.y * scale;
        pos.z = pos.z + root.z * scale + 0.1f;
        moveTo(&pos, 0);
        obj->obj->entity->setRotation(&rot);
    }
    MenuSlider::render();
    return 0;
}
#else
INCLUDE_ASM("src/seg3/sound_menu_slider", render__15SoundMenuSlider);
INCLUDE_RODATA("src/seg3/sound_menu_slider", D_8012A790);
INCLUDE_RODATA("src/seg3/sound_menu_slider", D_8012A794);
INCLUDE_RODATA("src/seg3/sound_menu_slider", D_8012A79C);
INCLUDE_RODATA("src/seg3/sound_menu_slider", D_8012A7A4);
INCLUDE_RODATA("src/seg3/sound_menu_slider", D_8012A7A8);
INCLUDE_RODATA("src/seg3/sound_menu_slider", D_8012A7AC);
INCLUDE_RODATA("src/seg3/sound_menu_slider", D_8012A7B0);
#endif

void SoundMenuSlider::focusOut() {
    UiCommandRegistry* events = gUiCommandRegistry;
    focused = 0;
    events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_UNFOCUS, 0);
    step = 0;
}

void SoundMenuSlider::focusIn() {
    MenuSlider::focusIn();
    UiCommandRegistry* events = gUiCommandRegistry;
    events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_FOCUS, 0);
}

void SoundMenuSlider::releaseRight() {
    step = 0;
    gSfxPlayer->stopAll();
}

s32 SoundMenuSlider::pressRight() {
    step = 1;
    return 1;
}

void SoundMenuSlider::releaseLeft() {
    step = 0;
    gSfxPlayer->stopAll();
}

s32 SoundMenuSlider::pressDown() {
    step = 0;
    gSfxPlayer->stopAll();
    return 1;
}

s32 SoundMenuSlider::pressUp() {
    step = 0;
    gSfxPlayer->stopAll();
    return 1;
}

s32 SoundMenuSlider::pressLeft() {
    step = -1;
    return 1;
}

INCLUDE_RODATA("src/seg3/sound_menu_slider", _vt.15SoundMenuSlider);

SoundMenuSlider::~SoundMenuSlider() {
}

SoundMenuSlider::SoundMenuSlider() {
}

void SoundMenuSlider::release() {
    MenuSlider::release();
}

// Reports the value while it moves (event 0x5E down, 0x5D up).
void SoundMenuSlider::advance(s32 dt) {
    MenuSlider::advance(dt);
    if (step == -1) {
        UiCommandRegistry* events = gUiCommandRegistry;
        events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_LEFT, getSliderValue());
    } else if (step == 1) {
        UiCommandRegistry* events = gUiCommandRegistry;
        events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_RIGHT, getSliderValue());
    }
}

void SoundMenuSlider::reset() {
    MenuSlider::reset();
}
