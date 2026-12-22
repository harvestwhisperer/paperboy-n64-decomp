#include "common.h"
#include "src/seg2/player_input.h"
#include "types/player.h"
#include "types/game.h"
#include "types/app.h"
#include "types/n64_controller_system.h"
#include "types/demo_recording.h"
#include "src/main/game_context.h"
#include "src/seg2/demo_recording.h"
#include "types/round_clock.h"
#include "src/seg2/round_clock.h"
#include "src/seg2/chase_camera.h"
#include "types/input/input_device.h"

// The actions of the controls screen.
ControlAction gControlActions[9] = {
    { CONTROL_ACCELERATE, "Go" },
    { CONTROL_HOP, "Jump" },
    { CONTROL_ZOOM, "Zoom" },
    { CONTROL_BRAKE, "Brake" },
    { CONTROL_LOOK, "Look" },
    { CONTROL_THROW_LEFT, "Throw L" },
    { CONTROL_THROW_RIGHT, "Throw R" },
    { CONTROL_PAUSE, "Pause" },
    { CONTROL_POWERUP, "Powerup" },
};

ControllerButton gControllerButtons[10] = {
    { "CCST", 12 },
    { "CCA", 15 },
    { "CCB", 14 },
    { "CCCN", 3 },
    { "CCCE", 0 },
    { "CCCW", 1 },
    { "CCCS", 2 },
    { "CCRS", 4 },
    { "CCLS", 5 },
    { "CCZ", 13 },
};

u8 gLayoutSlotGlyphs[16] = { 6, 5, 4, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 1 };

// The controller event of each button, by layout (GameSubContext::buttonLayout); 0xFFFF: none.
u16 gButtonLayoutA[16] = {
    CONTROL_LOOK, CONTROL_POWERUP, CONTROL_HOP, CONTROL_ZOOM,
    CONTROL_THROW_RIGHT, CONTROL_THROW_LEFT, CONTROL_NONE, CONTROL_NONE,
    CONTROL_RIGHT, CONTROL_LEFT, CONTROL_BACK, CONTROL_FORWARD,
    CONTROL_PAUSE, CONTROL_THROW_LEFT, CONTROL_BRAKE, CONTROL_ACCELERATE,
};
u16 gButtonLayoutB[16] = {
    CONTROL_LOOK, CONTROL_POWERUP, CONTROL_HOP, CONTROL_ZOOM,
    CONTROL_THROW_RIGHT, CONTROL_THROW_LEFT, CONTROL_NONE, CONTROL_NONE,
    CONTROL_RIGHT, CONTROL_LEFT, CONTROL_BACK, CONTROL_FORWARD,
    CONTROL_PAUSE, CONTROL_THROW_LEFT, CONTROL_ACCELERATE, CONTROL_BRAKE,
};
u16 gButtonLayoutC[16] = {
    CONTROL_THROW_RIGHT, CONTROL_THROW_LEFT, CONTROL_POWERUP, CONTROL_HOP,
    CONTROL_BRAKE, CONTROL_ACCELERATE, CONTROL_NONE, CONTROL_NONE,
    CONTROL_RIGHT, CONTROL_LEFT, CONTROL_BACK, CONTROL_FORWARD,
    CONTROL_PAUSE, CONTROL_ACCELERATE, CONTROL_LOOK, CONTROL_ZOOM,
};
u16 gButtonLayoutD[16] = {
    CONTROL_LOOK, CONTROL_POWERUP, CONTROL_THROW_RIGHT, CONTROL_ZOOM,
    CONTROL_BRAKE, CONTROL_ACCELERATE, CONTROL_NONE, CONTROL_NONE,
    CONTROL_RIGHT, CONTROL_LEFT, CONTROL_BACK, CONTROL_FORWARD,
    CONTROL_PAUSE, CONTROL_ACCELERATE, CONTROL_HOP, CONTROL_THROW_LEFT,
};

u16 gPlayerInputStickMap[4] = { CONTROL_RIGHT, CONTROL_LEFT, CONTROL_BACK, CONTROL_FORWARD };

AxisButtonPair gPlayerInputAuxAxes[4] = { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } };
AxisButtonPair gPlayerInputPadAxes[4] = {
    { INPUT_PAD_RIGHT, INPUT_PAD_LEFT }, { INPUT_PAD_DOWN, INPUT_PAD_UP }, { 0, 0 }, { 0, 0 }
};

// The layout in use, and the stick's directions.
u16* gButtonLayout = gButtonLayoutA;
u16* gStickLayout = gPlayerInputStickMap;

// The longest press that throws, and the longest that hops short; the code has them as immediates.
const u32 sDoublePressWindows[2] = { 300, 175 };

// Whether button 11 is held and the player allows its combination.
static inline s32 Controls_modifier(PlayerInput* c) {
    return c->cur.down[11] && c->player->poseArmed != 0;
}

void ButtonState::clear() {
    s32 i;
    time = 0;
    for (i = 0; i < 18; i++) {
        down[i] = 0;
        stamp[i] = 0;
    }
}

void ButtonState::set(s32 event, s32 isDown, u32 t) {
    u32 i = event / 2;
    if (i < 18) {
        down[i] = isDown;
        stamp[i] = t;
    }
}

s32 ButtonState::getDown(s32 event) {
    return down[event / 2];
}

u32 ButtonState::getStamp(s32 event) {
    return stamp[event / 2];
}

// Copies the current state into the snapshot, at time `t`.
void PlayerInput::snapshot(u32 t) {
    s32 i;
    prev.time = t;
    for (i = 0; i < 18; i++) {
        prev.down[i] = cur.down[i];
        prev.stamp[i] = cur.stamp[i];
    }
}

// Replays the changes between the last snapshot and the current state up to `now`.
void PlayerInput::replayChanges(u32 now) {
    s32 release = 1;
    s32 press = 0;
    u32 dt = now - prev.time;
    s32 i;
    for (i = 0; i < 18; release += 2, press += 2, i++) {
        if (prev.stamp[i] < prev.time) {
            prev.stamp[i] += dt;
        } else {
            prev.stamp[i] = now;
        }
        if (prev.down[i] != cur.down[i]) {
            u32 t = cur.stamp[i];
            cur.stamp[i] = prev.stamp[i];
            if (cur.down[i] != 0) {
                handleEvent(press, t);
            } else {
                handleEvent(release, t);
            }
        }
    }
}

// Forgets the player and resets.
void PlayerInput::reset() {
    s32 i;
    player = NULL;
    for (i = 5; i >= 0; i--) {
        mapList[i] = NULL;
    }
    for (i = 1; i >= 0; i--) {
        axes[i] = 0.0f;
    }
    clearState();
    snapshot(0);
}

// Clears both button states.
void PlayerInput::clearState() {
    cur.clear();
    prev.clear();
}

void PlayerInput::release() {
}

// Passes the stick (or the recording's) to the player.
void PlayerInput::updateAnalog(s32 a1) {
    if (player != NULL) {
        if (gGameSubContext->playingDemo != 0) {
            axes[0] = gDemoRecording->getFrame()->stick[0];
            axes[1] = gDemoRecording->getFrame()->stick[1];
        }
        player->setStick(a1, axes[0], axes[1]);
    }
}

u8 PlayerInput::getSlotGlyph(u16 i) {
    return gLayoutSlotGlyphs[i];
}

// The name of the action `id`, or NULL.
char* PlayerInput::getActionName(u16 id) {
    u32 i;
    for (i = 0; i < 9; i++) {
        if (gControlActions[i].id == id) {
            return gControlActions[i].name;
        }
    }
    return NULL;
}

s32 PlayerInput::getButtonCode(s32 i) {
    return gControllerButtons[i].code;
}

ControllerButton* PlayerInput::getButton(u16 i) {
    return &gControllerButtons[i];
}

// The button layout setting of the game context.
static inline s32 Controls_layout() {
    return gGameSubContext->buttonLayout;
}

// Selects the button layout of the game context's setting.
void PlayerInput::selectLayout() {
    switch (Controls_layout()) {
        case 0:
            gButtonLayout = gButtonLayoutA;
            break;
        case 1:
            gButtonLayout = gButtonLayoutB;
            break;
        case 2:
            gButtonLayout = gButtonLayoutC;
            break;
        case 3:
            gButtonLayout = gButtonLayoutD;
            break;
    }
}

// The slot of `code` in the current button layout, or 0.
u32 PlayerInput::findLayoutSlot(u16 code) {
    u32 layout = gGameSubContext->buttonLayout;
    u32 i;
    for (i = 0; i < 16; i++) {
        switch (layout) {
            case 0:
                if (gButtonLayoutA[i] == code) {
                    return i;
                }
                break;
            case 1:
                if (gButtonLayoutB[i] == code) {
                    return i;
                }
                break;
            case 2:
                if (gButtonLayoutC[i] == code) {
                    return i;
                }
                break;
            case 3:
                if (gButtonLayoutD[i] == code) {
                    return i;
                }
                break;
        }
    }
    return 0;
}

// Handles one controller event (button event / 2, released if odd) at `time`: calls the
// player's action for it, then updates the button state. Returns -1, or the queue's result for
// the events that end the round's input (0, 2, 8).
s32 PlayerInput::handleEvent(s32 event, u32 time) {
    s32 result = -1;
    s32 handled;

    if (player == NULL) {
        return result;
    }
    handled = FALSE;
    if (player->looking == 0) {
        switch (event) {
            case -1:
                break;
            case CONTROL_RIGHT:
                if (cur.down[CONTROL_BRAKE / 2] != 0) {
                    if (cur.down[CONTROL_ACCELERATE / 2] != 0) {
                        player->pressSkidRight();
                    }
                } else {
                    player->pressTurnRight();
                }
                if (Controls_modifier(this)) {
                    player->pressPose2();
                }
                break;
            case CONTROL_RELEASED(CONTROL_RIGHT):
                player->releaseSkidRight();
                player->releasePose2();
                player->releaseTurnRight();
                break;
            case CONTROL_LEFT:
                if (cur.down[CONTROL_BRAKE / 2] != 0) {
                    if (cur.down[CONTROL_ACCELERATE / 2] != 0) {
                        player->pressSkidLeft();
                    }
                } else {
                    player->pressTurnLeft();
                }
                if (Controls_modifier(this)) {
                    player->pressPose1();
                }
                break;
            case CONTROL_RELEASED(CONTROL_LEFT):
                player->releaseSkidLeft();
                player->releasePose1();
                player->releaseTurnLeft();
                break;
            case CONTROL_BACK:
                if (cur.down[CONTROL_BRAKE / 2] != 0 && cur.down[CONTROL_ACCELERATE / 2] != 0) {
                    player->pressSkidBack();
                }
                player->pressLeanBack();
                if (Controls_modifier(this)) {
                    player->pressPose4();
                }
                break;
            case CONTROL_RELEASED(CONTROL_BACK):
                player->releaseLeanBack();
                player->releaseSkidBack();
                player->releasePose4();
                break;
            case CONTROL_FORWARD:
                if (cur.down[CONTROL_BRAKE / 2] != 0 && cur.down[CONTROL_ACCELERATE / 2] != 0) {
                    player->pressSkidForward();
                }
                player->pressLeanForward();
                if (Controls_modifier(this)) {
                    player->pressPose3();
                }
                break;
            case CONTROL_RELEASED(CONTROL_FORWARD):
                player->releaseLeanForward();
                player->releasePose3();
                player->releaseSkidForward();
                break;
            case CONTROL_ACCELERATE:
                if (cur.down[CONTROL_BRAKE / 2] != 0) {
                    if (cur.down[CONTROL_LEFT / 2] != 0) {
                        player->pressSkidLeft();
                    } else if (cur.down[CONTROL_RIGHT / 2] != 0) {
                        player->pressSkidRight();
                    }
                    if (cur.down[CONTROL_FORWARD / 2] != 0) {
                        player->pressSkidForward();
                    } else if (cur.down[CONTROL_BACK / 2] != 0) {
                        player->pressSkidBack();
                    }
                }
                player->pressAccelerate();
                break;
            case CONTROL_RELEASED(CONTROL_ACCELERATE):
                player->releaseSkidLeft();
                player->releaseSkidRight();
                player->releaseSkidForward();
                player->releaseSkidBack();
                player->releaseAccelerate();
                break;
            case CONTROL_BRAKE:
                if (cur.down[CONTROL_ACCELERATE / 2] != 0) {
                    if (cur.down[CONTROL_LEFT / 2] != 0) {
                        player->pressSkidLeft();
                    } else if (cur.down[CONTROL_RIGHT / 2] != 0) {
                        player->pressSkidRight();
                    }
                    if (cur.down[CONTROL_FORWARD / 2] != 0) {
                        player->pressSkidForward();
                    } else if (cur.down[CONTROL_BACK / 2] != 0) {
                        player->pressSkidBack();
                    }
                }
                player->pressBrake();
                break;
            case CONTROL_RELEASED(CONTROL_BRAKE):
                player->releaseSkidLeft();
                player->releaseSkidRight();
                player->releaseSkidForward();
                player->releaseSkidBack();
                player->releaseBrake();
                break;
            case CONTROL_HOP:
                player->windUpBunnyHop();
                player->poseArmed = 1;
                break;
            case CONTROL_RELEASED(CONTROL_HOP):
                if (time - cur.stamp[CONTROL_HOP / 2] < 175) {
                    player->shortBunnyHop();
                } else {
                    player->fullBunnyHop();
                }
                player->releasePose1();
                player->releasePose2();
                player->releasePose3();
                player->releasePose4();
                break;
            case CONTROL_POWERUP:
                player->windUpPowerup();
                break;
            case CONTROL_RELEASED(CONTROL_POWERUP):
                player->activatePowerup();
                break;
            case CONTROL_THROW_LEFT:
                player->windUpLeft();
                break;
            case CONTROL_RELEASED(CONTROL_THROW_LEFT):
                if (time - cur.stamp[CONTROL_THROW_LEFT / 2] < 300) {
                    player->throwLeft();
                } else {
                    player->throwPowerLeft();
                }
                break;
            case CONTROL_THROW_RIGHT:
                player->windUpRight();
                break;
            case CONTROL_RELEASED(CONTROL_THROW_RIGHT):
                if (time - cur.stamp[CONTROL_THROW_RIGHT / 2] < 300) {
                    player->throwRight();
                } else {
                    player->throwPowerRight();
                }
                break;
            case CONTROL_ZOOM:
                if (gRoundClock->isPaused() == 0) {
                    gChaseCamera->cycleZoom();
                }
                break;
            case CONTROL_RELEASED(CONTROL_ZOOM):
                break;
        }
    }

    switch (event) {
        case CONTROL_LOOK:
            if (gRoundClock->isPaused() == 0) {
                handled = TRUE;
                player->startLook();
                snapshot(time);
                cur.set(event, 1, time);
            }
            break;
        case CONTROL_RELEASED(CONTROL_LOOK):
            if (player->looking != 0) {
                player->stopLook();
                cur.set(event, 0, time);
                handled = TRUE;
                replayChanges(time);
            }
            break;
        case CONTROL_PAUSE:
            handled = TRUE;
            cur.set(event, 1, time);
            queue.clear();
            result = 2;
            break;
        case CONTROL_RELEASED(CONTROL_PAUSE):
            cur.set(event, 0, time);
            handled = TRUE;
            break;
        case 8:
            queue.clear();
            result = 8;
            break;
        case 0:
            queue.clear();
            result = 0;
            break;
        case 35:
            break;
    }

    if (!handled) {
        if (event & 1) {
            cur.set(event, 0, time);
        } else {
            cur.set(event, 1, time);
        }
    }
    return result;
}

// Hands the queued events (or, while a recording plays, the recorded ones) to
// handleEvent until one ends the input; returns its result, or -1.
s32 PlayerInput::processEvents() {
    DemoRecording* rec;
    DemoFrame* entry;
    DemoEvent* item;
    DemoRecording* recorder;
    s32 empty;

    if (player == NULL) {
        return -1;
    }
    rec = NULL;
    entry = NULL;
    item = NULL;
    recorder = NULL;
    if (gGameSubContext->playingDemo != 0) {
        rec = gDemoRecording;
        entry = rec->getFrame();
        if (entry == NULL) {
            return 0;
        }
    }
    if (rec != NULL) {
        item = &entry->items[entry->cursor];
        empty = item == NULL;
        if (queue.count != 0) {
            rec->finish();
        }
    } else {
        empty = queue.count == 0;
    }
    while (!empty) {
        s32 event;
        s32 time;
        s32 r;
        if (item != NULL) {
            event = item->code;
            time = item->time;
        } else {
            InputEvent* e = queue.pop();
            event = getEventCode(e);
            time = e->time;
        }
        if (recorder != NULL) {
            recorder->addEvent(event, time);
        }
        r = handleEvent(event, time);
        if (r != -1) {
            return r;
        }
        if (rec != NULL) {
            item = entry->nextEvent();
            empty = item == NULL;
        } else {
            empty = queue.count == 0;
        }
    }
    return -1;
}

// Whether the controller input mapped to `code` is held: a button of the layout (gButtonLayout) or
// a stick direction (gStickLayout, beyond a quarter of its range).
s32 PlayerInput_IsHeld(s32 code) {
    ControllerDevice* dev = gGameContextPtr->app->getControllerSystem()->entries[0];
    s32 held;
    s32 i;

    if (dev == NULL) {
        return 0;
    }
    held = 0;
    u16* map = gButtonLayout;
    if (map == NULL) {
        return held;
    }
    for (i = 0; i < 16; i++) {
        if (map[i] == code) {
            held = dev->getButtonState(i | INPUT_PAD_BUTTON) != 0;
            if (held) {
                return held;
            }
        }
    }
    if (held) {
        return held;
    }
    u16* stick = gStickLayout;
    if (stick == NULL) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (stick[i] == code) {
            if (i & 1) {
                held = dev->getAxisRaw(i >> 1) <= -0.25f;
            } else {
                held = dev->getAxisRaw(i >> 1) >= 0.25f;
            }
            if (held) {
                return held;
            }
        }
    }
    return held;
}
