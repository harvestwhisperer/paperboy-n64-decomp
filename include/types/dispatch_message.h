#ifndef DISPATCH_MESSAGE_H
#define DISPATCH_MESSAGE_H

#include "common.h"

class DispatchEntity;
class Player;

// A 12-byte message passed by value (paperboy-n64 `Pkt12`): the dispatcher in message_dispatcher hands
// it to every listener of `a` through MessageEntity::onMessage, then, with `a` and `b` swapped, to
// every listener of `b`; `c` is the message's key.
struct DispatchMessage {
    DispatchEntity* a;
    DispatchEntity* b;
    s32 c;

    DispatchMessage() {
    }
    // gPlayer's class derives from DispatchEntity (through game_object's class); until
    // Player says so, its pointers convert here.
    DispatchMessage(Player* aa, Player* bb, s32 cc)
        : a((DispatchEntity*)aa), b((DispatchEntity*)bb), c(cc) {
    }
    DispatchMessage(DispatchEntity* aa, DispatchEntity* bb, s32 cc) : a(aa), b(bb), c(cc) {
    }
    void set(DispatchEntity* aa, DispatchEntity* bb, s32 cc) {
        a = aa;
        b = bb;
        c = cc;
    }
};

#endif
