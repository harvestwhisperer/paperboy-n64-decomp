#include "common.h"
#include "types/ui_title_screen.h"
#include "types/app.h"
#include "types/game.h"
#include "types/world_level_db.h"
#include "types/ui_manager.h"
#include "types/game_object_manager.h"
#include "types/anim_world_object.h"
#include "types/odb_file.h"
#include "types/camera_rig.h"
#include "types/input_router.h"
#include "types/headline_db.h"
#include "types/text_renderer.h"
#include "types/sound_front_end.h"
#include "types/camera/n64_camera.h"
#include "types/gol_transform_base.h"
#include "types/render/gol_render_device.h"
#include "src/main/music_player.h"
#include "src/main/game_context.h"
#include "src/main/math.h"
#include "src/seg2/world_level_db.h"
#include "src/seg2/camera_rig.h"
#include "src/seg2/input_router.h"
#include "src/seg2/ui_commands.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/player.h"
#include "src/seg2/text_renderer.h"
#include "src/seg3/ui_title_screen.h"
#include "ids/songs.h"

INCLUDE_RODATA("src/seg3/ui_title_screen", D_8012B850);

// The render device, read anew at each use.
static inline GolRenderDevice* renderDevice() {
    return (GolRenderDevice*)gGameContextPtr->unk48->unk78;
}

// Places the menu camera: eye, the target turned round `axis` while turning, the window.
void UiTitleScreen::placeCamera() {
    GolRenderDevice* dev = renderDevice();
    N64Camera* cam = gCameraRig->unkC;
    if (gGameSubContext->unk18 != 0) {
        startEye.z = eye.z;
        window.top = -1.7f;
        window.left = -2.2f;
        window.right = 2.2f;
        window.bottom = 1.7f;
    }
    Vec3f look;
    look.x = target.x;
    look.y = target.y;
    look.z = target.z;
    if (turning) {
        gTitleSceneAngle += 0.5235988f;
        vec3_rotate_axis_angle(&target, &look, &axis, gTitleSceneAngle);
    }
    Vec3f pos = eye;
    cam->node->setPosition(&pos.x);
    cam->flags |= CAMERA_VIEW_DIRTY;
    cam->node->setForwardUp(&axis.x, &look.x);
    cam->flags |= CAMERA_VIEW_DIRTY;
    cam->farClip = 3000.0f;
    cam->flags |= CAMERA_PROJ_DIRTY;
    cam->setWindow(&window);
    dev->setCamera(cam);
    dev->applyCamera();
}

INCLUDE_RODATA("src/seg3/ui_title_screen", gTitleFlightDir);

INCLUDE_RODATA("src/seg3/ui_title_screen", gTitleFlightUp);

// Shows and draws every object of the level's object list.
static inline void drawObjects() {
    GameObjectManager* objs = gGameObjectManager;
    for (u32 i = 0; i < objs->getCount(); i++) {
        GameObject* o = objs->getItem(i);
        o->appear();
        o->render();
    }
}

// Draws the screen's elements with the menu camera.
static inline void drawWithCamera(UiTitleScreen* screen) {
    GolRenderDevice* dev = renderDevice();
    gUiManager->setHudCamera();
    N64Camera* cam = gCameraRig->unkC;
    cam->setWindow(&screen->window);
    dev->setCamera(cam);
    dev->applyCamera();
}

// Draws the scene, the turned title, gHeadlineDb's title and the prompts.
s32 UiTitleScreen::render() {
    renderDevice()->enableZBuffer();
    placeCamera();
    drawObjects();
    drawWithCamera(this);
    renderDevice()->disableZBuffer(0);
    Vec3f dir = gTitleFlightDir;
    Vec3f up = gTitleFlightUp;
    Vec3f turned;
    vec3_rotate_axis_angle(&dir, &turned, &up, angle);
    turnTo(&turned, &up);
    UiElement::render();
    renderDevice()->enableZBuffer();
    TextRenderer* text = gTextRenderer;
    text->scale = 1.5f;
    text->font = 2;
    text->unk14 = 0;
    renderDevice()->disableZBuffer(0);
    if (showTitle) {
        s32 lines = text->countLines(gHeadlineDb->unk88);
        if (lines == 1) {
            text->scale = 2.0f;
            text->drawFormatted(gHeadlineDb->unk88, this, 1.5f, 7.0f, 2.3f, 0);
        } else if (lines == 2) {
            text->scale = 2.0f;
            text->drawFormatted(gHeadlineDb->unk88, this, 1.5f, 8.0f, 2.3f, 0);
        } else if (lines == 3) {
            text->scale = 1.5f;
            text->drawFormatted(gHeadlineDb->unk88, this, 1.5f, 8.0f, 1.6f, 0);
        }
    }
    text->font = 0;
    text->unkC = 1;
    text->scale = 1.0f;
    if (timer > 1000 && prompt) {
        text->unk14 = 1;
        text->scale = 1.4f;
        text->drawFormatted("%VABT:GO", this, 0.0f, -3.0f, 1.0f, 0);
    }
    if (rumble == 0 && prompt) {
        text->unk14 = 1;
        text->scale = 1.3f;
        text->drawFormatted("If Using a Rumble Pak%Cinsert it now", this, 0.0f, -4.5f, 1.3f, 0);
    }
    gUiManager->setHudCamera();
    text->font = 0;
    return 0;
}

// Advances the timers, the turn (until the view has faced forward six times, then the music
// starts) and the camera window, by `steps` ms.
void UiTitleScreen::advance(s32 steps) {
    Vec3f dir = gTitleFlightDir;
    Vec3f up = gTitleFlightUp;
    if (prompt) {
        rumbleTimer += steps;
        if (rumbleTimer > 1000) {
            rumble = gInputRouter->hasRumblePak();
            rumbleTimer = 0;
        }
    }
    timer += steps;
    if (timer > 2000) {
        rumble = gInputRouter->hasRumblePak();
        prompt = 1;
        timer = 0;
    }
    if (turning) {
        getOrientation(&dir, &up);
        f32 x = dir.x;
        f32 y = dir.y;
        f32 a;
        if (x == 0.0f) {
            a = -1.5707964f;
            if (y > 0.0f) {
                a = 1.5707964f;
            }
        } else if (x > 0.0f) {
            a = atanf(y / x);
        } else {
            a = 3.1415927f - atanf(y / -x);
        }
        if (a > -0.017453292f && a < 0.017453292f) {
            facings++;
        }
    }
    if (facings >= 6) {
        angle = 0.0f;
        turning = 0;
        showTitle = 1;
        facings = 5;
        if (!musicStarted) {
            MusicPlayer* music = gMusicPlayer;
            GameSubContext* sub = gGameSubContext;
            music->stop();
            sub->currentSong = 0x38;
            music->play(SONG_NEWS2, 0);
            musicStarted = 1;
        }
    } else {
        angle += 0.5235988f;
    }
    window.left += 1.0f;
    if (window.left >= -2.2f) {
        done = 1;
        window.left = -2.2f;
        angle = 0.0f;
        facings = 5;
    }
    window.top += 0.75f;
    if (window.top >= -1.7f) {
        window.top = -1.7f;
    }
    window.right -= 1.0f;
    if (window.right <= 2.2f) {
        window.right = 2.2f;
    }
    window.bottom -= 0.75f;
    if (window.bottom <= 1.7f) {
        window.bottom = 1.7f;
    }
}

// The level's start view, read anew at each use.
static inline WorldLevelDb* startView() {
    return gWorldLevelDb;
}

// Gains the focus: starts the flight from the level's start view.
void UiTitleScreen::focusIn() {
    Vec3f v;
    v = *(Vec3f*)&startView()->unk1C;
    eye.x = v.x;
    eye.y = v.y;
    eye.z = v.z;
    startEye.x = v.x;
    startEye.y = v.y;
    startEye.z = v.z;
    v = *(Vec3f*)&startView()->unk28;
    target.x = v.x;
    target.y = v.y;
    target.z = v.z;
    v = *(Vec3f*)&startView()->unk34;
    axis.x = v.x;
    axis.y = v.y;
    axis.z = v.z;
    v = *(Vec3f*)&startView()->unk28;
    startTarget.x = v.x;
    startTarget.y = v.y;
    startTarget.z = v.z;
    unk1E8 = 1;
    turning = 1;
    ((AnimWorldObject*)obj)->data->indexOf(0xBC);
    unk1A0.x = 0.0f;
    unk1A0.y = 0.0f;
    unk1A0.z = 0.0f;
    angle = 0.0f;
    done = 0;
    showTitle = 0;
    timer = 0;
    facings = 0;
    unk1AC = 0.05f;
    window.left = -20.0f;
    window.top = -15.0f;
    window.right = 20.0f;
    window.bottom = 15.0f;
    playSound(0xFE);
}

INCLUDE_RODATA("src/seg3/ui_title_screen", _vt.13UiTitleScreen);

// Ends the flight: the title and the window at their final places.
void UiTitleScreen::skipFlight() {
    angle = 0.0f;
    turning = 0;
    showTitle = 1;
    facings = 6;
    done = 1;
    window.right = 2.0f;
    window.bottom = 1.5f;
    window.top = -1.5f;
    window.left = -2.0f;
}

s32 UiTitleScreen::pressLeft() {
    return 1;
}

s32 UiTitleScreen::pressRight() {
    return 1;
}

void UiTitleScreen::focusOut() {
    gUiManager->setHudCamera();
}

UiTitleScreen::~UiTitleScreen() {
}

UiTitleScreen::UiTitleScreen() {
}

void UiTitleScreen::release() {
    UiElement::release();
}

void UiTitleScreen::drawLevelObjects() {
    drawObjects();
}

void UiTitleScreen::drawElements() {
    drawWithCamera(this);
}

void UiTitleScreen::reset() {
    UiElement::reset();
    unk1E8 = 0;
    prompt = 0;
    timer = 0;
    musicStarted = 0;
    turning = 1;
    done = 0;
    showTitle = 0;
    facings = 0;
    rumble = 1;
    rumbleTimer = 0;
}

s32 UiTitleScreen::isDone() {
    return done;
}

void UiTitleScreen::vfunc74() {
}

void UiTitleScreen::vfunc73() {
}

void UiTitleScreen::vfunc72() {
}

void UiTitleScreen::vfunc71() {
}

void UiTitleScreen::releaseUp() {
}

s32 UiTitleScreen::pressUp() {
    return 1;
}

void UiTitleScreen::releaseDown() {
}

s32 UiTitleScreen::pressDown() {
    return 1;
}

void UiTitleScreen::releaseLeft() {
}

void UiTitleScreen::releaseRight() {
}

void UiTitleScreen::select() {
}
