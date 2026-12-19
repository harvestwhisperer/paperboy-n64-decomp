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

s32 gSecondsPerSubscriber = 0;
s32 gPerfectTimeBonus = 0;
s32 gDeliveryTimeBonus = 0;
s32 D_8012749C = 0;
GameSettings* gGameSettings = NULL;
// Camera zoom preset per level, -1: the player's.
s8 gLevelZoomOverrides[0x1C] = {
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

// The per-level byte of level `index` (-1: the default).
s32 GameSettings::getCameraZoom(s8 index) {
    s32 v;

    if (index == -1) {
        return unk1C;
    }
    v = gLevelZoomOverrides[index];
    if (v == -1) {
        v = unk1C;
    }
    return v;
}

// Sets the per-level byte: level `index`'s override when it has one, else the default.
void GameSettings::setCameraZoom(u8 v, s8 index) {
    if (index == -1) {
        unk1C = v;
        return;
    }
    if (gLevelZoomOverrides[index] == -1) {
        unk1C = v;
        return;
    }
    gLevelZoomOverrides[index] = v;
}

GameSettings::GameSettings()
    : sfxVolume(0x55), musicVolume(0x5A), difficulty(0), unk8(0), unk18(0), unk1C(1), unk1D(0x32),
      unk1E(0x2D) {
    u8 i;

    gGameSettings = this;
    unkA4 = 0;
    unkA8 = 0;
    unkAC = 0;
    unkB0 = 0;
    unkB4 = 0;
    unkB8 = 0;
    unkBC = 0;
    setDefaultName(this);
    for (i = 0; i < 0x1C; i++) {
        unk20[i] = 0;
    }
    unk90.clear();
}

void RoundSummary::clear() {
    unk0 = 0;
    unk1 = 0;
    unk2 = 0;
    unk3 = 0;
    unk4 = 0;
    unk8 = 0;
    unkC = 0;
}

RoundSummary::RoundSummary() {
    unk0 = 0;
    unk1 = 0;
    unk2 = 0;
    unk4 = 0;
    unk8 = 0;
    unkC = 0;
    unk10 = 0;
}

// An empty destructor of a class the ROM shows nothing else of (no constructor, no callers).
Unk_800CE8FC::~Unk_800CE8FC() {
}

void GameSettings::setName(const char* s) {
    strcpy(name, s);
}

GameSettings::~GameSettings() {
    gGameSettings = NULL;
}

void GameSettings::setGirl(s32 v) {
    unk18 = v;
}

// Sets animation `id` of the UI object's model.
static inline void setModelAnim(GameObject* e, s32 id) {
    e->obj->obj->animEntity->setAnim((u8)((AnimWorldObject*)e->obj)->data->indexOf(id));
}

// Blends the animated entity into animation `anim`.
static inline void blendTo(GolAnimatedEntity* e, u16 anim) {
    e->blendAnim = anim;
    e->flags &= ~0x4E0000;
    e->flags |= 0x100000;
    e->flags |= 0x400000;
}

// In the front end (state 1): poses the boy ("BY") and the waving boy ("BYWV") as the paperboy
// (animation 0xBD) or the papergirl (0xBF).
void GameSettings::applyCharacterAnims() {
    GameObject* e;

    if (gGameSubContext->getState() == 1) {
        if (unk18 == 0) {
            e = gObjectNameTable->find("BY");
            setModelAnim(e, 0xBD);
            e = gObjectNameTable->find("BYWV");
            setModelAnim(e, 0xBD);
        } else if (unk18 == 1) {
            e = gObjectNameTable->find("BY");
            setModelAnim(e, 0xBF);
            e = gObjectNameTable->find("BYWV");
            setModelAnim(e, 0xBF);
        }
    }
}

// The same, turning around: animation 0xC0 blending into 0xBD (paperboy) or 0xBE into 0xBF
// (papergirl).
void GameSettings::blendCharacterAnims() {
    GameObject* e;
    s32 anim;

    if (gGameSubContext->getState() == 1) {
        if (unk18 == 0) {
            e = gObjectNameTable->find("BY");
            setModelAnim(e, 0xC0);
            anim = (u8)((AnimWorldObject*)e->obj)->data->indexOf(0xBD);
            blendTo(e->obj->obj->animEntity, anim);
            e = gObjectNameTable->find("BYWV");
            setModelAnim(e, 0xC0);
            anim = (u8)((AnimWorldObject*)e->obj)->data->indexOf(0xBD);
            blendTo(e->obj->obj->animEntity, anim);
        } else if (unk18 == 1) {
            e = gObjectNameTable->find("BY");
            setModelAnim(e, 0xBE);
            anim = (u8)((AnimWorldObject*)e->obj)->data->indexOf(0xBF);
            blendTo(e->obj->obj->animEntity, anim);
            e = gObjectNameTable->find("BYWV");
            setModelAnim(e, 0xBE);
            anim = (u8)((AnimWorldObject*)e->obj)->data->indexOf(0xBF);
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

// The per-level byte unk1D, unless one of the cheats sides, fronts, backward, random forces 0x5A, 0, 0xB4
// or a random 0x1C..0x5B.
u8 GameSettings::getThrowAngle() {
    CheatCodes* c = gCheatCodes;

    if (c->sides) {
        return 0x5A;
    }
    if (c->fronts) {
        return 0;
    }
    if (c->backward) {
        return 0xB4;
    }
    if (c->random) {
        gRandIndex = (gRandIndex + 1) & 0x3FF;
        return (gRandTable[gRandIndex] & 0x3F) + 0x1C;
    }
    return unk1D;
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
