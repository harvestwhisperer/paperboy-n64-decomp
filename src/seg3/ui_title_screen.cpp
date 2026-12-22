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

f32 gTitleSceneAngle = 0.0f;

// An unused "NULL" of a header's inline function.
static inline const char* nullName() {
    return "NULL";
}

// The render device, read anew at each use.
static inline GolRenderDevice* renderDevice() {
    return gGameContextPtr->app->renderDevice;
}

// Places the menu camera: eye, the up vector turned round `viewDir` while turning, the window.
void UiTitleScreen::placeCamera() {
    GolRenderDevice* dev = renderDevice();
    N64Camera* cam = gCameraRig->uiCamera;
    if (gGameSubContext->headlineRun != 0) {
        startEye.z = eye.z;
        window.top = -1.7f;
        window.left = -2.2f;
        window.right = 2.2f;
        window.bottom = 1.7f;
    }
    Vec3f look;
    look.x = viewUp.x;
    look.y = viewUp.y;
    look.z = viewUp.z;
    if (turning) {
        gTitleSceneAngle += 0.5235988f;
        vec3_rotate_axis_angle(&viewUp, &look, &viewDir, gTitleSceneAngle);
    }
    Vec3f pos = eye;
    cam->node->setPosition(&pos.x);
    cam->flags |= CAMERA_VIEW_DIRTY;
    cam->node->setForwardUp(&viewDir.x, &look.x);
    cam->flags |= CAMERA_VIEW_DIRTY;
    cam->farClip = 3000.0f;
    cam->flags |= CAMERA_PROJ_DIRTY;
    cam->setWindow(&window);
    dev->setCamera(cam);
    dev->applyCamera();
}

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
    N64Camera* cam = gCameraRig->uiCamera;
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
    Vec3f dir = { 1.0f, 0.0f, 0.0f };
    Vec3f up = { 0.0f, 0.0f, 1.0f };
    Vec3f turned;
    vec3_rotate_axis_angle(&dir, &turned, &up, angle);
    turnTo(&turned, &up);
    UiElement::render();
    renderDevice()->enableZBuffer();
    TextRenderer* text = gTextRenderer;
    text->scale = 1.5f;
    text->font = 2;
    text->color = 0;
    renderDevice()->disableZBuffer(0);
    if (showTitle) {
        s32 lines = text->countLines(gHeadlineDb->title);
        if (lines == 1) {
            text->scale = 2.0f;
            text->drawFormatted(gHeadlineDb->title, this, 1.5f, 7.0f, 2.3f, 0);
        } else if (lines == 2) {
            text->scale = 2.0f;
            text->drawFormatted(gHeadlineDb->title, this, 1.5f, 8.0f, 2.3f, 0);
        } else if (lines == 3) {
            text->scale = 1.5f;
            text->drawFormatted(gHeadlineDb->title, this, 1.5f, 8.0f, 1.6f, 0);
        }
    }
    text->font = 0;
    text->align = 1;
    text->scale = 1.0f;
    if (timer > 1000 && prompt) {
        text->color = 1;
        text->scale = 1.4f;
        text->drawFormatted("%VABT:GO", this, 0.0f, -3.0f, 1.0f, 0);
    }
    if (rumble == 0 && prompt) {
        text->color = 1;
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
    Vec3f dir = { 1.0f, 0.0f, 0.0f };
    Vec3f up = { 0.0f, 0.0f, 1.0f };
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
            sub->currentSong = SONG_NEWS2;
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
    v = startView()->cameraPos;
    eye.x = v.x;
    eye.y = v.y;
    eye.z = v.z;
    startEye.x = v.x;
    startEye.y = v.y;
    startEye.z = v.z;
    v = startView()->cameraUp;
    viewUp.x = v.x;
    viewUp.y = v.y;
    viewUp.z = v.z;
    v = startView()->cameraDir;
    viewDir.x = v.x;
    viewDir.y = v.y;
    viewDir.z = v.z;
    v = startView()->cameraUp;
    startViewUp.x = v.x;
    startViewUp.y = v.y;
    startViewUp.z = v.z;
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

void UiTitleScreen::select() {
}

void UiTitleScreen::releaseRight() {
}

void UiTitleScreen::releaseLeft() {
}

s32 UiTitleScreen::pressDown() {
    return 1;
}

void UiTitleScreen::releaseDown() {
}

s32 UiTitleScreen::pressUp() {
    return 1;
}

void UiTitleScreen::releaseUp() {
}

void UiTitleScreen::pressCLeft() {
}

void UiTitleScreen::pressCUp() {
}

void UiTitleScreen::pressCDown() {
}

void UiTitleScreen::pressCRight() {
}

s32 UiTitleScreen::isDone() {
    return done;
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

void UiTitleScreen::drawElements() {
    drawWithCamera(this);
}

void UiTitleScreen::drawLevelObjects() {
    drawObjects();
}

void UiTitleScreen::release() {
    UiElement::release();
}

UiTitleScreen::UiTitleScreen() {
}

UiTitleScreen::~UiTitleScreen() {
}

void UiTitleScreen::focusOut() {
    gUiManager->setHudCamera();
}

s32 UiTitleScreen::pressRight() {
    return 1;
}

s32 UiTitleScreen::pressLeft() {
    return 1;
}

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
