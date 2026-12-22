#include "common.h"
#include "types/game_settings.h"
#include "types/game.h"
#include "types/sfx.h"
#include "types/sound_front_end.h"
#include "src/main/music_player.h"
#include "src/main/sfx_player.h"
#include "src/main/name_utils.h"
#include "src/seg2/udb_reader.h"
#include "src/seg2/game_settings.h"
#include "src/seg2/cheat_codes.h"
#include "types/anim_world_object.h"
#include "types/odb_file.h"
#include "types/track_obj.h"
#include "types/object_name_table.h"
#include "types/gol_animated_entity.h"
#include "src/seg2/object_name_table.h"
#include "ids/levels.h"
#include "ids/tokens/obb.h"

s32 gSecondsPerSubscriber = 0;
s32 gPerfectTimeBonus = 0;
s32 gDeliveryTimeBonus = 0;
s32 D_8012749C = 0;
GameSettings* gGameSettings = NULL;
// Camera zoom preset per level, -1: the player's.
s8 gLevelZoomOverrides[LEVEL_COUNT] = {
    -1, -1, 4, -1, 4, -1, 2, -1, 3, -1, 2, 0, -1, 3, -1, 2, -1, 1, 4, -1, 4, -1, 1, -1, 3, -1, 1, 4,
};

// An unused "NULL" of a header's inline function.
static inline const char* nullName() {
    return "NULL";
}

static inline void setDefaultName(GameSettings* p) {
    p->name[0] = '\0';
    strcpy(p->name, "PLAYER");
}

// The camera zoom of level `index` (-1: the default).
s32 GameSettings::getCameraZoom(s8 index) {
    s32 v;

    if (index == -1) {
        return cameraZoom;
    }
    v = gLevelZoomOverrides[index];
    if (v == -1) {
        v = cameraZoom;
    }
    return v;
}

// Sets the camera zoom: level `index`'s override when it has one, else the default.
void GameSettings::setCameraZoom(u8 v, s8 index) {
    if (index == -1) {
        cameraZoom = v;
        return;
    }
    if (gLevelZoomOverrides[index] == -1) {
        cameraZoom = v;
        return;
    }
    gLevelZoomOverrides[index] = v;
}

GameSettings::GameSettings()
    : sfxVolume(85), musicVolume(90), difficulty(0), unk8(0), girl(0), cameraZoom(1), throwAngle(50),
      turnSensitivity(45) {
    u8 i;

    gGameSettings = this;
    loadedFromPak = 0;
    hintsOn = 0;
    mailboxHintDone = 0;
    porchHintDone = 0;
    unkB4 = 0;
    unkB8 = 0;
    poseHintDone = 0;
    setDefaultName(this);
    for (i = 0; i < LEVEL_COUNT; i++) {
        goalMet[i] = 0;
    }
    roundSummary.clear();
}

void RoundSummary::clear() {
    kind = 0;
    level = 0;
    bestGrade = 0;
    gradeBefore = 0;
    newBest = 0;
    firstCoin = 0;
    secondCoin = 0;
}

RoundSummary::RoundSummary() {
    kind = 0;
    level = 0;
    bestGrade = 0;
    newBest = 0;
    firstCoin = 0;
    secondCoin = 0;
    deliveryPct = 0;
}

// Empty, and not called.
RoundSummary::~RoundSummary() {
}

void GameSettings::setName(const char* s) {
    strcpy(name, s);
}

GameSettings::~GameSettings() {
    gGameSettings = NULL;
}

void GameSettings::setGirl(s32 v) {
    girl = v;
}

// Sets animation `id` of the UI object's model.
static inline void setModelAnim(GameObject* e, s32 id) {
    e->obj->obj->animEntity->setAnim((u8)((AnimWorldObject*)e->obj)->data->indexOf(id));
}

// Blends the animated entity into animation `anim`.
static inline void blendTo(GolAnimatedEntity* e, u16 anim) {
    e->blendAnim = anim;
    e->flags &= ~(ENTITY_BLENDING | ENTITY_LOOPING | ENTITY_FINISHED | ENTITY_NEXT_LOOPING);
    e->flags |= ENTITY_QUEUED;
    e->flags |= ENTITY_NEXT_LOOPING;
}

// In the front end (state 1): poses the boy ("BY") and the waving boy ("BYWV") as the paperboy
// (animation 0xBD) or the papergirl (0xBF).
void GameSettings::applyCharacterAnims() {
    GameObject* e;

    if (gGameSubContext->getState() == 1) {
        if (girl == 0) {
            e = gObjectNameTable->find("BY");
            setModelAnim(e, OBB_AS_BOYIDLE);
            e = gObjectNameTable->find("BYWV");
            setModelAnim(e, OBB_AS_BOYIDLE);
        } else if (girl == 1) {
            e = gObjectNameTable->find("BY");
            setModelAnim(e, OBB_AS_GIRLIDLE);
            e = gObjectNameTable->find("BYWV");
            setModelAnim(e, OBB_AS_GIRLIDLE);
        }
    }
}

// The same, turning around: animation 0xC0 blending into 0xBD (paperboy) or 0xBE into 0xBF
// (papergirl).
void GameSettings::blendCharacterAnims() {
    GameObject* e;
    s32 anim;

    if (gGameSubContext->getState() == 1) {
        if (girl == 0) {
            e = gObjectNameTable->find("BY");
            setModelAnim(e, OBB_AS_TOBOY);
            anim = (u8)((AnimWorldObject*)e->obj)->data->indexOf(OBB_AS_BOYIDLE);
            blendTo(e->obj->obj->animEntity, anim);
            e = gObjectNameTable->find("BYWV");
            setModelAnim(e, OBB_AS_TOBOY);
            anim = (u8)((AnimWorldObject*)e->obj)->data->indexOf(OBB_AS_BOYIDLE);
            blendTo(e->obj->obj->animEntity, anim);
        } else if (girl == 1) {
            e = gObjectNameTable->find("BY");
            setModelAnim(e, OBB_AS_TOGIRL);
            anim = (u8)((AnimWorldObject*)e->obj)->data->indexOf(OBB_AS_GIRLIDLE);
            blendTo(e->obj->obj->animEntity, anim);
            e = gObjectNameTable->find("BYWV");
            setModelAnim(e, OBB_AS_TOGIRL);
            anim = (u8)((AnimWorldObject*)e->obj)->data->indexOf(OBB_AS_GIRLIDLE);
            blendTo(e->obj->obj->animEntity, anim);
        }
    }
}

// Sets the difficulty and, unless the game is in mode 5, loads its level list.
void GameSettings::setDifficulty(s32 d) {
    difficulty = d;
    if (gGameSubContext->getState() != 5) {
        switch (difficulty) {
            case 0:
                Udb_Read("LEVELS\\EASY.UDB", 0);
                break;
            case 1:
                Udb_Read("LEVELS\\MEDIUM.UDB", 0);
                break;
            case 2:
                Udb_Read("LEVELS\\HARD.UDB", 0);
                break;
        }
    }
}

// The throw angle, unless one of the cheats sides, fronts, backward, random forces 0x5A, 0, 0xB4
// or a random 0x1C..0x5B.
u8 GameSettings::getThrowAngle() {
    CheatCodes* c = gCheatCodes;

    if (c->sides) {
        return 90;
    }
    if (c->fronts) {
        return 0;
    }
    if (c->backward) {
        return 180;
    }
    if (c->random) {
        gRandIndex = (gRandIndex + 1) & (RAND_TABLE_SIZE - 1);
        return (gRandTable[gRandIndex] & 0x3F) + 28;
    }
    return throwAngle;
}

// Sets the music's volume.
void GameSettings::setMusicVolume(u8 volume) {
    musicVolume = volume;
    gMusicPlayer->setVolume(volume);
}

// Sets the sound effects' volume.
void GameSettings::setSfxVolume(u8 volume) {
    sfxVolume = volume;
    gSfxPlayer->setVolume(volume);
}
