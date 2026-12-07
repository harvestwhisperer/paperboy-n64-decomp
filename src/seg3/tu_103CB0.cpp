#include "common.h"
#include "types/unk_8012B938.h"
#include "types/app.h"
#include "types/game.h"
#include "types/unk_800B4960.h"
#include "types/unk_800B6950.h"
#include "types/unk_800B8730.h"
#include "types/unk_800BC418.h"
#include "types/unk_800C6CA0.h"
#include "types/unk_800D4674.h"
#include "types/unk_800D5E54.h"
#include "types/unk_800DA834.h"
#include "types/unk_801158A8.h"
#include "types/unk_8004b74c.h"
#include "types/camera/n64_camera.h"
#include "types/gol_transform_base.h"
#include "types/render/gol_render_device.h"
#include "src/main/tu_4C370.h"
#include "src/main/tu_8660.h"
#include "src/main/tu_E2C0.h"
#include "src/seg2/tu_96EA0.h"
#include "src/seg2/tu_9C470.h"
#include "src/seg2/tu_9D0B0.h"
#include "src/seg2/tu_9FDA0.h"
#include "src/seg2/tu_A2C70.h"
#include "src/seg2/tu_CA860.h"
#include "src/seg2/tu_DBE20.h"
#include "src/seg3/tu_103CB0.h"

// The compiled constructor stores the vtable, which stays asm under its placeholder name.
asm(".set _vt.12Unk_8012B938, D_8012B938\n");

INCLUDE_RODATA("src/seg3/tu_103CB0", D_8012B850);

// The render device, read anew at each use.
static inline GolRenderDevice* renderDevice() {
    return (GolRenderDevice*)D_8006AB04->unk48->unk78;
}

// Places the menu camera: eye, the target turned round `axis` while turning, the window.
void Unk_8012B938::func_8013B980() {
    GolRenderDevice* dev = renderDevice();
    N64Camera* cam = D_80127670->unkC;
    if (D_8006AB10->unk18 != 0) {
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
        D_80148290 += 0.5235988f;
        func_8000E884(&target, &look, &axis, D_80148290);
    }
    Vec3f pos = eye;
    cam->node->vfunc18(&pos.x);
    cam->flags |= CAMERA_VIEW_DIRTY;
    cam->node->vfunc10(&axis.x, &look.x);
    cam->flags |= CAMERA_VIEW_DIRTY;
    cam->farClip = 3000.0f;
    cam->flags |= CAMERA_PROJ_DIRTY;
    cam->vfunc5(&window);
    dev->vfunc9(cam);
    dev->vfunc24();
}

INCLUDE_RODATA("src/seg3/tu_103CB0", D_8012B870);

INCLUDE_RODATA("src/seg3/tu_103CB0", D_8012B87C);

// Shows and draws every object of the level's object list.
static inline void drawObjects() {
    Unk_800B8730* objs = D_801286E0;
    for (u32 i = 0; i < objs->func_800EB6E4(); i++) {
        Unk_800B8BC8* o = objs->func_800EB6CC(i);
        o->func_800FA544();
        o->vfunc27();
    }
}

// Draws the screen's elements with the menu camera.
static inline void drawWithCamera(Unk_8012B938* screen) {
    GolRenderDevice* dev = renderDevice();
    D_80128010->func_800DC944();
    N64Camera* cam = D_80127670->unkC;
    cam->vfunc5(&screen->window);
    dev->vfunc9(cam);
    dev->vfunc24();
}

// Draws the scene, the turned title, D_80127950's title and the prompts.
s32 Unk_8012B938::vfunc27() {
    renderDevice()->vfunc57();
    func_8013B980();
    drawObjects();
    drawWithCamera(this);
    renderDevice()->vfunc58(0);
    Vec3f dir = D_8012B870;
    Vec3f up = D_8012B87C;
    Vec3f turned;
    func_8000E884(&dir, &turned, &up, angle);
    vfunc31(&turned, &up);
    Unk_800B7570::vfunc27();
    renderDevice()->vfunc57();
    Unk_801158A8* text = D_80129060;
    text->scale = 1.5f;
    text->font = 2;
    text->unk14 = 0;
    renderDevice()->vfunc58(0);
    if (showTitle) {
        s32 lines = text->func_80115248(D_80127950->unk88);
        if (lines == 1) {
            text->scale = 2.0f;
            text->func_80114BB0(D_80127950->unk88, this, 1.5f, 7.0f, 2.3f, 0);
        } else if (lines == 2) {
            text->scale = 2.0f;
            text->func_80114BB0(D_80127950->unk88, this, 1.5f, 8.0f, 2.3f, 0);
        } else if (lines == 3) {
            text->scale = 1.5f;
            text->func_80114BB0(D_80127950->unk88, this, 1.5f, 8.0f, 1.6f, 0);
        }
    }
    text->font = 0;
    text->unkC = 1;
    text->scale = 1.0f;
    if (timer > 1000 && prompt) {
        text->unk14 = 1;
        text->scale = 1.4f;
        text->func_80114BB0("%VABT:GO", this, 0.0f, -3.0f, 1.0f, 0);
    }
    if (rumble == 0 && prompt) {
        text->unk14 = 1;
        text->scale = 1.3f;
        text->func_80114BB0("If Using a Rumble Pak%Cinsert it now", this, 0.0f, -4.5f, 1.3f, 0);
    }
    D_80128010->func_800DC944();
    text->font = 0;
    return 0;
}

// Advances the timers, the turn (until the view has faced forward six times, then the music
// starts) and the camera window, by `steps` ms.
void Unk_8012B938::vfunc26(s32 steps) {
    Vec3f dir = D_8012B870;
    Vec3f up = D_8012B87C;
    if (prompt) {
        rumbleTimer += steps;
        if (rumbleTimer > 1000) {
            rumble = D_80127700->func_800D5D3C();
            rumbleTimer = 0;
        }
    }
    timer += steps;
    if (timer > 2000) {
        rumble = D_80127700->func_800D5D3C();
        prompt = 1;
        timer = 0;
    }
    if (turning) {
        vfunc30(&dir, &up);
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
            Unk_8004BA10* music = D_80076D20;
            GameSubContext* sub = D_8006AB10;
            music->func_8004B8E4();
            sub->unkF0 = 0x38;
            music->func_8004B928(0x38, 0);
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
static inline Unk_800B4960* startView() {
    return D_801274C0;
}

// Gains the focus: starts the flight from the level's start view.
void Unk_8012B938::vfunc60() {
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
    ((Unk_800BC418*)obj)->data->func_800EB424(0xBC);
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
    vfunc44(0xFE);
}

INCLUDE_RODATA("src/seg3/tu_103CB0", D_8012B938);

// Ends the flight: the title and the window at their final places.
void Unk_8012B938::func_8013C3AC() {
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

s32 Unk_8012B938::vfunc65() {
    return 1;
}

s32 Unk_8012B938::vfunc63() {
    return 1;
}

void Unk_8012B938::vfunc61() {
    D_80128010->func_800DC944();
}

#ifdef NON_MATCHING
Unk_8012B938::~Unk_8012B938() {  // differs: matches; needs its atlas name (_._12Unk_8012B938)
}
#else
INCLUDE_ASM("src/seg3/tu_103CB0", func_8013C430);
#endif

Unk_8012B938::Unk_8012B938() {
}

void Unk_8012B938::vfunc24() {
    Unk_800B7570::vfunc24();
}

void Unk_8012B938::func_8013C4A4() {
    drawObjects();
}

void Unk_8012B938::func_8013C524() {
    drawWithCamera(this);
}

void Unk_8012B938::vfunc57() {
    Unk_800B7570::vfunc57();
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

s32 Unk_8012B938::func_8013C614() {
    return done;
}

void Unk_8012B938::vfunc74() {
}

void Unk_8012B938::vfunc73() {
}

void Unk_8012B938::vfunc72() {
}

void Unk_8012B938::vfunc71() {
}

void Unk_8012B938::vfunc68() {
}

s32 Unk_8012B938::vfunc67() {
    return 1;
}

void Unk_8012B938::vfunc70() {
}

s32 Unk_8012B938::vfunc69() {
    return 1;
}

void Unk_8012B938::vfunc66() {
}

void Unk_8012B938::vfunc64() {
}

void Unk_8012B938::vfunc62() {
}
