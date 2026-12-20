#include "common.h"
#include "types/collectable.h"
#include "types/object_group_iter.h"
#include "types/message_dispatcher.h"
#include "types/game.h"
#include "src/seg2/message_dispatcher.h"
#include "src/seg2/player.h"
#include "ids/sounds.h"
#include "ids/tokens/obb.h"

// The player takes what this object holds (key 0x3A: 1, 10 or a player item); the object then
// plays sound 0xD2 (0xAE for 10) and goes away.
void Collectable::custom(u8 event) {
    Player* player;
    s32 kind;

    if (!(flags & GAMEOBJ_ACTIVE)) {
        return;
    }
    player = gPlayer;
    kind = getVar(OBB_VAR_POWERUP);
    if (kind == 1) {
        if (!hasVar(OBB_VAR_PAPERS)) {
            return;
        }
        if (!player->pickUpBundle(getVar(OBB_VAR_PAPERS))) {
            return;
        }
        playSound(S_Misc1);
        if (event == 0) {
            remove();
        } else {
            disappear();
        }
        player->actions |= PLAYERACT_BUNDLE;
    } else if (kind == 10) {
        if (gGameSubContext->health < gGameSubContext->maxHealth) {
            gGameSubContext->addHealth(event);
            playSound(S_Near);
            remove();
        }
    } else if (player->takePowerup(kind)) {
        playSound(S_Misc1);
        if (event == 0) {
            remove();
        } else {
            disappear();
        }
        if (kind == 9) {
            player->actions |= PLAYERACT_TURBO;
        }
    }
}

void Collectable::reset() {
    ScriptedObject::reset();
}

static inline MessageDispatcher* dispatcher() {
    return gMessageDispatcher;
}

// Tells every object of its list it touches (message 0x3B).
void Collectable::advance(s32 dt) {
    ScriptedObject::advance(dt);
    if (flags & GAMEOBJ_ACTIVE) {
        ObjectGroupIter it;
        Vec3f a;
        Vec3f b;
        GameObject* obj;

        a.z = 0.0f;
        a.y = 0.0f;
        a.x = 0.0f;
        b.z = 0.0f;
        b.y = 0.0f;
        b.x = 0.0f;
        it.start(groups);
        while ((obj = it.nextInWorld()) != NULL) {
            f32 depth;

            if (testCollision(obj, &depth, &a, &b)) {
                DispatchMessage msg(this, obj, OBB_EV_Register1);

                dispatcher()->send(msg, SEND_TO_FIRST);
            }
        }
    }
}

void Collectable::release() {
    ScriptedObject::release();
}

Collectable::Collectable() {
}

Collectable::~Collectable() {
}
