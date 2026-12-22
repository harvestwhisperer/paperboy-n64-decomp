#ifndef PLAYER_INPUT_H
#define PLAYER_INPUT_H

#include "common.h"
#include "types/input_handler.h"

class Player;

// The player's controls: the event of a press; a release is the next number. The button and stick
// layouts (gButtonLayout, gStickLayout) hold them, CONTROL_NONE where a button has none.
#define CONTROL_PAUSE 2
#define CONTROL_RIGHT 10
#define CONTROL_LEFT 12
#define CONTROL_BACK 14
#define CONTROL_FORWARD 16
#define CONTROL_ACCELERATE 18
#define CONTROL_BRAKE 20
#define CONTROL_HOP 22
#define CONTROL_POWERUP 24
#define CONTROL_THROW_LEFT 26
#define CONTROL_THROW_RIGHT 28
#define CONTROL_ZOOM 30
#define CONTROL_LOOK 32
#define CONTROL_NONE 0xFFFF
#define CONTROL_RELEASED(control) ((control) + 1)

// The state of the 18 buttons of PlayerInput: an event `e` is button e / 2, pressed when e is
// even and released when it is odd.
struct ButtonState {
    /* 0x00 */ u32 time;
    /* 0x04 */ s32 down[18];
    /* 0x4C */ u32 stamp[18]; // time of the last change

    void clear();
    void set(s32 event, s32 isDown, u32 t);
    s32 getDown(s32 event);
    u32 getStamp(s32 event);
};
SIZE_ASSERT(ButtonState, 0x94);

// One action of the controls screen: its id and name ("Go", "Jump", "Zoom", ...).
struct ControlAction {
    /* 0x0 */ u16 id;
    /* 0x2 */ char name[12];
};
SIZE_ASSERT(ControlAction, 0xE);

// One controller button: its name ("CCST", "CCA", "CCB", "CCCN", ...) and code.
struct ControllerButton {
    /* 0x0 */ char name[6];
    /* 0x6 */ u16 code;
};
SIZE_ASSERT(ControllerButton, 0x8);

// The player's controls (player_input, built by game_session's GameSession::create): turns
// the queued controller events into calls on the player (`player`, gPlayer), through the
// button layout the game context selects (gButtonLayout), or replays a recording (gDemoRecording).
class PlayerInput : public InputHandler {
  public:
    /* 0x068 */ ButtonState cur;
    /* 0x0FC */ ButtonState prev;
    /* 0x190 */ Player* player;

    // release is declared first: the vtable is emitted with it (any compiled virtual would do).
    virtual void release();
    s32 handleEvent(s32 event, u32 time);
    virtual s32 processEvents();
    u32 findLayoutSlot(u16 code);
    void selectLayout();
    ControllerButton* getButton(u16 i);
    s32 getButtonCode(s32 i);
    char* getActionName(u16 id);
    u8 getSlotGlyph(u16 i);
    virtual void updateAnalog(s32 a1);
    virtual void clearState();
    virtual void reset();
    void replayChanges(u32 now);
    void snapshot(u32 t);
};
SIZE_ASSERT(PlayerInput, 0x194);

#endif
