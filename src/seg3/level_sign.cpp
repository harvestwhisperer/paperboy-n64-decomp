#include "common.h"
#include "types/level_sign.h"
#include "types/game.h"
#include "types/level_slot_flags.h"
#include "types/sound_front_end.h"
#include "types/level_table.h"
#include "types/ui_manager.h"
#include "types/anim_world_object.h"
#include "types/world_object.h"
#include "types/odb_file.h"
#include "types/track_obj.h"
#include "types/object_name_table.h"
#include "types/game_settings.h"
#include "types/ui_command_registry.h"
#include "types/headline_db.h"
#include "types/route.h"
#include "types/gol_animated_entity.h"
#include "types/text_renderer.h"
#include "src/main/name_utils.h"
#include "src/main/music_player.h"
#include "src/seg2/object_name_table.h"
#include "src/seg2/level_table.h"
#include "src/seg2/game_settings.h"
#include "src/seg2/ui_commands.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/route_map.h"
#include "src/seg2/player.h"
#include "src/seg2/text_renderer.h"
#include "src/seg3/level_sign.h"
#include "ids/sounds.h"
#include "ids/songs.h"

INCLUDE_RODATA("src/seg3/level_sign", D_8012AA20);

// drawName, also inlined into slot 27: the level's name on "OVMM".
static inline void drawName(LevelSign* self, const char* name) {
    char buf[0x68];
    strcpy(buf, name);
    TextRenderer* text = gTextRenderer;
    text->unkC = 1;
    text->unk14 = 5;
    text->scale = 1.7f;
    if (self->shown || self->turning) {
        ((UiElement*)gObjectNameTable->find("OVMM"))->drawTextLines(name, 1.6f);
    }
}

// placeSbhp: places "SBHP" 4 above `pos`.
static inline void placeSBHP(Vec3f* pos) {
    GameObject* e = gObjectNameTable->find("SBHP");
    Vec3f p = *pos;
    p.y += 4.0;
    p.z = 1.0f;
    e->moveTo(&p, 1);
}

// updateArrows, also inlined into slot 26: advances the four arrows.
static inline void updateArrows(s32 dt) {
    ObjectNameTable* names = gObjectNameTable;
    GameObject* e = names->find("LRAR");
    e->advance(dt);
    e = names->find("LGAR");
    e->advance(dt);
    e = names->find("RRAR");
    e->advance(dt);
    e = names->find("RGAR");
    e->advance(dt);
}

// Blends the animated entity into animation `anim`.
static inline void blendTo(GolAnimatedEntity* e, u16 anim) {
    e->blendAnim = anim;
    e->flags &= ~0x4E0000;
    e->flags |= 0x100000;
    e->flags |= 0x400000;
}

// Whether GameSubContext::countLevelFlags of the current level is 3 or more and above the byte at
// 0x15C.
static inline s32 beatenLevel(GameSubContext* sub) {
    s32 r = FALSE;
    if ((s8)sub->countLevelFlags((u8)sub->levelIndex) >= 3) {
        r = *(u8*)&sub->pad15C < (s8)sub->countLevelFlags((u8)sub->levelIndex);
    }
    return r;
}

// A UI element by name.
static inline UiElement* element(const char* name) {
    return (UiElement*)gObjectNameTable->find(name);
}

// The level code in a sign's properties.
static inline char* levelCode(UiElement* e) {
    return ((ObjectRecord_Props4*)e->props)->level;
}

// Draws the arrow to link 6 and the one to link 7: open ("RRAR") or closed ("RGAR", with the
// points the level needs and, for 3 s after a refused turn, "GET n more").
#ifdef NON_MATCHING
// differs: registers and scheduling: the link 7 element kept in s1
void LevelSign::drawArrows() {
    Vec3f pos = {0.0f, 0.0f, 1.0f};
    char text[0x20];
    char code[8];
    GameSubContext* sub = gGameSubContext;
    pos.x = -11.0f;
    if (getLink(UI_LINK_LEFT) != NULL) {
        GameObject* e = gObjectNameTable->find("LRAR");
        e->appear();
        e->moveTo(&pos, 1);
        e->render();
        e->disappear();
    }
    LevelTable* levels = gLevelTable;
    UiElement* next = getLink(UI_LINK_RIGHT);
    if (next != NULL) {
        s32 show = TRUE;
        Name8_Copy(code, levelCode(next));
        LevelInfo* level = levels->find(code);
        u32 index = levels->findIndex(code);
        u8 i = index;
        s32 open = sub->unk24[i] != 0;
        s32 known = levels->isAllowedAtDifficulty(i) != 0;
        if ((i == 12 || i == 19) && gGameSettings->unk20[(u8)(index - 1)] == 0 && sub->unk5EC == -1) {
            open = FALSE;
            show = FALSE;
        }
        pos.x = 11.5f;
        if (!open) {
            if (known) {
                GameObject* e = gObjectNameTable->find("RGAR");
                e->appear();
                e->moveTo(&pos, 1);
                e->render();
                e->disappear();
                if (show) {
                    u32 need = level->getUnlockScore();
                    sprintf(text, "%d", need);
                    TextRenderer* t = gTextRenderer;
                    t->scale = 1.5f;
                    t->unk14 = 5;
                    t->unkC = 1;
                    t->draw("NEED", e, 0.5f, 0.8f, 1.5f);
                    t->draw(text, e, 0.5f, -0.8f, 1.5f);
                    if (gLockedLevelTimer != 0) {
                        Vec3f boxPos;
                        Vec3f markPos;
                        e = gObjectNameTable->find("TBOX");
                        e->appear();
                        memset(&boxPos, 0, sizeof(boxPos));
                        boxPos.x = 0.0f;
                        boxPos.y = -1.0f;
                        boxPos.z = -5.0f;
                        e->moveTo(&boxPos, 1);
                        e->render();
                        e->disappear();
                        t->unkC = 0;
                        t->unk14 = 3;
                        t->scale = 2.5f;
                        t->draw("GET", this, -2.0f, 1.7f, 8.0f);
                        sprintf(text, "%d", need - sub->unk94);
                        t->unkC = 2;
                        t->scale = 2.7f;
                        t->draw(text, this, 1.0f, -1.25f, 8.0f);
                        t->unkC = 1;
                        e = gObjectNameTable->find("MBOX");
                        e->appear();
                        memset(&markPos, 0, sizeof(markPos));
                        markPos.x = 1.5f;
                        markPos.y = -1.0f;
                        markPos.z = 10.0f;
                        e->moveTo(&markPos, 1);
                        e->render();
                        e->disappear();
                    }
                }
            }
        } else {
            GameObject* e = gObjectNameTable->find("RRAR");
            e->appear();
            e->moveTo(&pos, 1);
            e->render();
            e->disappear();
        }
    }
}
#else
INCLUDE_RODATA("src/seg3/level_sign", D_8012AA58);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AA64);
INCLUDE_ASM("src/seg3/level_sign", drawArrows__9LevelSign);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AA70);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AA78);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AA7C);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AA84);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AA88);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AA8C);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AA90);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AA94);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AA98);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AA9C);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AAA0);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AAA4);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AAA8);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AAAC);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AAB0);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AAB4);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AAB8);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AABC);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AAC8);
#endif

// Draws the level's medal (record unk140: 0 none, 1 bronze, 2 silver, 3 gold) and "+n".
#ifdef NON_MATCHING
// differs: registers and scheduling of the prologue; 4 instructions short
void LevelSign::drawMedal() {
    GameObject* medal = NULL;
    Vec3f pos = {0.0f, -8.0f, 1.0f};
    char code[8];
    s32 points = 0;
    GameSubContext* sub = gGameSubContext;
    TextRenderer* t = gTextRenderer;
    Name8_Copy(code, levelCode(this));
    LevelRecord* rec = &sub->unk98[(u8)gLevelTable->findIndex(code)];
    t->unk14 = 1;
    t->scale = 1.3f;
    GameObject* box = gObjectNameTable->find("DUMY");
    switch (rec->unk140) {
        case 0:
            points = 0;
            medal = gObjectNameTable->find("UABL");
            break;
        case 1:
            points = 1;
            t->unk14 = 6;
            medal = gObjectNameTable->find("UABZ");
            t->draw("BRONZE", box, 0.5f, -8.5f, 1.5f);
            break;
        case 2:
            points = 2;
            t->unk14 = 1;
            medal = gObjectNameTable->find("UASR");
            t->draw("SILVER", box, 0.5f, -8.2f, 1.5f);
            break;
        case 3:
            points = 3;
            t->unk14 = 5;
            medal = gObjectNameTable->find("UAGD");
            t->draw("GOLD", box, 0.5f, -8.2f, 1.5f);
            break;
    }
    if (points != 0) {
        Vec3f markPos = {-10.0f, -6.6f, 0.0f};
        char text[8];
        GameObject* e = gObjectNameTable->find("MBOX");
        e->moveTo(&markPos, 1);
        sprintf(text, "+%d", points);
        t->scale = 1.6f;
        t->draw(text, e, -1.2f, 0.1f, 1.5f);
        e->appear();
        e->render();
        e->disappear();
    }
    medal->moveTo(&pos, 1);
    medal->appear();
    medal->render();
    medal->disappear();
}
#else
INCLUDE_ASM("src/seg3/level_sign", drawMedal__9LevelSign);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AB08);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AB14);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AB18);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AB1C);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AB20);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AB24);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AB28);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AB2C);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AB30);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AB34);
#endif

// Draws the level's counts ("TOTAL", the points, "n of m") and "LEVEL COMPLETE!".
#ifdef NON_MATCHING
// differs: matches; shares its literals ("%d", "TOTAL", "DUMY", "MBOX") with parked functions
void LevelSign::drawCounts(LevelSlotFlags* save, LevelRecord* rec, LevelInfo* level, s32 index) {
    char buf[0x20];
    s32 got;
    TextRenderer* t = gTextRenderer;
    GameSubContext* sub = gGameSubContext;
    GameObject* box = gObjectNameTable->find("DUMY");
    gRoute->initFromSave(save, index);
    if (save->unk0 == 0) {
        got = gLevelTable->levels[index]->startSubscribers;
    } else {
        got = save->countFlag30();
    }
    s32 total = gLevelTable->levels[index]->houseCount;
    t->unkC = 1;
    t->scale = 1.3f;
    t->unk14 = 1;
    sprintf(buf, "TOTAL");
    t->drawShadowed(buf, box, 9.2f, 7.75f, 5.0f);
    sprintf(buf, "%d", sub->unk94);
    t->unk14 = 3;
    t->drawShadowed(buf, box, 10.5f, 5.95f, 5.0f);
    t->unkC = 1;
    if (total == 0) {
        got = 0;
    }
    t->unkC = 2;
    t->unk14 = 3;
    t->scale = 1.5f;
    sprintf(buf, "%d", got);
    t->drawShadowed(buf, box, -8.0f, -5.5f, 5.0f);
    t->unkC = 0;
    t->scale = 1.3f;
    sprintf(buf, "of %d", total);
    t->drawShadowed(buf, box, -10.0f, -7.5f, 5.0f);
    if (got >= total && gLockedLevelTimer == 0 && D_80127964 == 0 && gLevelSignTurning == 0 && gLevelSignTurnEnded == 0) {
        t->unkC = 1;
        t->drawShadowed("LEVEL", box, 0.0f, 1.0f, 1.5f);
        t->drawShadowed("COMPLETE!", box, 0.0f, -1.0f, 1.5f);
    }
    Vec3f a = {-8.0f, -6.6f, 0.0f};
    Vec3f b = {8.0f, 7.0f, 0.0f};
    box = gObjectNameTable->find("MBOX");
    box->appear();
    box->moveTo(&a, 1);
    box->render();
    box->moveTo(&b, 1);
    box->render();
    box->disappear();
}
#else
INCLUDE_ASM("src/seg3/level_sign", drawCounts__9LevelSignP14LevelSlotFlagsP11LevelRecordP9LevelInfol);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AB58);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AB64);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AB70);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AB74);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AB78);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AB7C);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AB80);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AB84);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AB88);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AB8C);
INCLUDE_RODATA("src/seg3/level_sign", D_8012AB90);
#endif

// Draws "SCORE" and "TOTAL" with the record's score and the level table's total.
#ifdef NON_MATCHING
// differs: matches; shares its literals ("%d", "TOTAL", "DUMY") with parked functions
void LevelSign::drawScore(LevelRecord* rec) {
    char buf[0x20];
    TextRenderer* t = gTextRenderer;
    s32 score = rec->entries[0].unk0;
    s32 total = gLevelTable->getTotalBestScore();
    GameObject* box = gObjectNameTable->find("DUMY");
    t->unkC = 1;
    t->unk14 = 1;
    t->scale = 1.3f;
    strcpy(buf, "SCORE");
    t->drawShadowed(buf, box, -11.0f, -8.5f, 1.5f);
    strcpy(buf, "TOTAL");
    t->drawShadowed(buf, box, -11.0f, -10.0f, 1.5f);
    t->unkC = 0;
    t->unk14 = 2;
    sprintf(buf, "%d", score);
    t->drawShadowed(buf, box, -7.0f, -8.5f, 1.5f);
    sprintf(buf, "%d", total);
    t->drawShadowed(buf, box, -7.0f, -10.0f, 1.5f);
}
#else
INCLUDE_ASM("src/seg3/level_sign", drawScore__9LevelSignP11LevelRecord);
#endif

// Draws the sign while it is shown or turning: the arrows, the name, the info panel, the counts
// or the medal, and the button prompts.
#ifdef NON_MATCHING
// differs: registers and scheduling; 2 instructions short
s32 LevelSign::render() {
    Vec3f pos;
    char code[8];
    LevelTable* levels = gLevelTable;
    s32 visible = FALSE;
    if ((shown && gLevelSignTurning == 0) || turning) {
        visible = TRUE;
    }
    if (visible) {
        pos.x = 0.0f;
        pos.y = -0.7f;
        pos.z = -9.0f;
        moveTo(&pos, 1);
        if (unk18C) {
            f32 scale = getScale();
            setScale(scale * 1.5714285f);
            UiElement::render();
            setScale(scale);
        }
        drawArrows();
        TextRenderer* t = gTextRenderer;
        t->scale = 1.0f;
        Name8_Copy(code, levelCode(this));
        LevelInfo* level = levels->find(code);
        ::drawName(this, level->title);
        GameSubContext* sub = gGameSubContext;
        u32 index = levels->findIndex(code);
        LevelRecord* rec = &sub->unk98[index];
        LevelSlotFlags* save = &rec->slots;
        if (shown) {
            gObjectNameTable->find("INFO");
            t->unk14 = 1;
            t->scale = 0.6f;
            UiElement* info = getLink(UI_LINK_DOWN);
            if (info != NULL) {
                drawInfoPanel(info, index);
            }
        }
        t->scale = 0.8f;
        if (sub->unk24[(u8)index] != 0 && (shown == 1 || turning)) {
            if (level->kind == 0) {
                drawCounts(save, rec, level, index);
            } else if (level->kind != 7) {
                gTextRenderer->scale = 1.3f;
                if (index != 0) {
                    drawMedal();
                }
            }
        }
        GameObject* box = gObjectNameTable->find("DUMY");
        Vec3f zero;
        memset(&zero, 0, sizeof(zero));
        box->moveTo(&zero, 1);
        t->scale = 1.7f;
        t->unk14 = 1;
        char button[7] = "\x02:MENU";
        t->drawShadowed(button, box, 8.7f, -8.5f, 1.5f);
        button[2] = 'G';
        button[3] = 'O';
        button[4] = '\0';
        button[0] = 1;
        t->drawShadowed(button, box, 10.0f, -6.5f, 1.5f);
    }
    return 0;
}
#else
INCLUDE_ASM("src/seg3/level_sign", render__9LevelSign);
INCLUDE_RODATA("src/seg3/level_sign", D_8012ABBC);
INCLUDE_RODATA("src/seg3/level_sign", D_8012ABC4);
INCLUDE_RODATA("src/seg3/level_sign", D_8012ABC8);
INCLUDE_RODATA("src/seg3/level_sign", D_8012ABCC);
INCLUDE_RODATA("src/seg3/level_sign", D_8012ABD0);
INCLUDE_RODATA("src/seg3/level_sign", D_8012ABD4);
INCLUDE_RODATA("src/seg3/level_sign", D_8012ABD8);
INCLUDE_RODATA("src/seg3/level_sign", D_8012ABDC);
INCLUDE_RODATA("src/seg3/level_sign", D_8012ABE0);
INCLUDE_RODATA("src/seg3/level_sign", D_8012ABE4);
INCLUDE_RODATA("src/seg3/level_sign", D_8012ABE8);
INCLUDE_RODATA("src/seg3/level_sign", D_8012ABEC);
INCLUDE_RODATA("src/seg3/level_sign", D_8012ABF0);
#endif

// The info panel: the medal of a finished level, else "DAMT", the coins found ("CN1".."CN3")
// and, for 3 s after a refused turn, "GET n" more coins.
#ifdef NON_MATCHING
// differs: registers and scheduling; 4 instructions short
void LevelSign::drawInfoPanel(UiElement* info, s8 index) {
    GameObject* medal = NULL;
    char code[8];
    Vec3f pos;
    GameSubContext* sub = gGameSubContext;
    Name8_Copy(code, levelCode(info));
    s32 done = 0;
    u32 i = gLevelTable->findIndex(code);
    LevelRecord* rec = &sub->unk98[i];
    pos.x = 0.0f;
    pos.z = 1.0f;
    pos.y = -9.0f;
    if (sub->unk24[(u8)index] != 0) {
        done = sub->unk24[(u8)i] != 0;
    }
    if (done) {
        switch (rec->unk140) {
            case 0:
                medal = gObjectNameTable->find("DABL");
                break;
            case 1:
                medal = gObjectNameTable->find("DABZ");
                break;
            case 2:
                medal = gObjectNameTable->find("DASR");
                break;
            case 3:
                medal = gObjectNameTable->find("DAGD");
                break;
        }
        medal->moveTo(&pos, 1);
        medal->appear();
        medal->render();
        medal->disappear();
    } else {
        GameObject* e = gObjectNameTable->find("DAMT");
        e->moveTo(&pos, 1);
        e->appear();
        e->render();
        e->disappear();
        TextRenderer* t = gTextRenderer;
        char coin[2];
        t->unk14 = 1;
        t->scale = 1.0f;
        coin[0] = 7;
        coin[1] = '\0';
        if (sub->testLevelFlagAt(0, index)) {
            e = gObjectNameTable->find("CN1");
            e->moveTo(&pos, 1);
            e->appear();
            e->render();
            e->disappear();
        }
        if (sub->testLevelFlagAt(1, index)) {
            e = gObjectNameTable->find("CN2");
            e->moveTo(&pos, 1);
            e->appear();
            e->render();
            e->disappear();
        }
        if (sub->testLevelFlagAt(2, index)) {
            e = gObjectNameTable->find("CN3");
            e->moveTo(&pos, 1);
            e->appear();
            e->render();
            e->disappear();
        }
        if (D_80127964 != 0) {
            Vec3f boxPos;
            char text[0x20];
            e = gObjectNameTable->find("TBOX");
            e->appear();
            memset(&boxPos, 0, sizeof(boxPos));
            boxPos.x = 0.0f;
            boxPos.y = -1.0f;
            boxPos.z = -5.0f;
            e->moveTo(&boxPos, 1);
            e->render();
            e->disappear();
            t->unkC = 0;
            t->unk14 = 3;
            t->scale = 2.5f;
            t->draw("GET", this, -2.0f, 1.7f, 8.0f);
            sprintf(text, "%d", 3 - (s8)sub->countLevelFlags((u8)index));
            t->draw(text, this, -2.0f, -1.0f, 8.0f);
            sprintf(text, "%c", 7);
            t->unk14 = 1;
            t->draw(text, this, 1.0f, -1.0f, 8.0f);
        }
    }
}
#else
INCLUDE_ASM("src/seg3/level_sign", drawInfoPanel__9LevelSignP9UiElementSc);
#endif

// Advances the model and the arrows, the prompt timers and the turn animations.
#ifdef NON_MATCHING
// differs: the byte at 0x15C loads into s0, not v1
void LevelSign::advance(s32 dt) {
    obj->update(dt);
    if (shown) {
        gRandIndex = (gRandIndex + 1) & 0x3FF;
        GameSubContext* sub = gGameSubContext;
        ::updateArrows(dt);
        if (strcmp(sub->unk110, getProps()->names[UI_LINK_NAME]) == 0) {
            if (gLevelSignBlink != 0) {
                if (beatenLevel(sub)) {
                    gLevelSignBlinkTimer += dt;
                    if (gLevelSignBlinkTimer > 500) {
                        gLevelSignBlinkTimer = 0;
                        gLevelSignBlinkPhase = gLevelSignBlinkPhase == 0;
                    }
                }
            }
        }
        if (gLockedLevelTimer != 0) {
            gLockedLevelTimer -= dt;
            if (gLockedLevelTimer < 0) {
                gLockedLevelTimer = 0;
            }
        }
        if (D_80127964 != 0) {
            D_80127964 -= dt;
            if (D_80127964 < 0) {
                D_80127964 = 0;
            }
        }
    }
    if (turning && obj->obj->animEntity->isFinished()) {
        gLevelSignTurning = 0;
        turning = 0;
        gLevelSignTurnEnded = 1;
    }
    if (shown && gLevelSignTurnEnded) {
        s32 kind = gLevelSignTurn;
        if (kind == 0) {
            obj->obj->animEntity->setAnim((u8)((AnimWorldObject*)obj)->data->indexOf(0xC8));
            u8 anim = ((AnimWorldObject*)obj)->data->indexOf(0x4D);
            blendTo(obj->obj->animEntity, anim);
            unk18C = 1;
        } else if (kind == 1) {
            obj->obj->animEntity->setAnim((u8)((AnimWorldObject*)obj)->data->indexOf(0xC6));
            u8 anim = ((AnimWorldObject*)obj)->data->indexOf(0x4D);
            blendTo(obj->obj->animEntity, anim);
            unk18C = 1;
        } else if (kind == 2) {
            obj->obj->animEntity->setAnim((u8)((AnimWorldObject*)obj)->data->indexOf(0xCC));
            u8 anim = ((AnimWorldObject*)obj)->data->indexOf(0x4D);
            blendTo(obj->obj->animEntity, anim);
            unk18C = 1;
        } else if (kind == 3) {
            obj->obj->animEntity->setAnim((u8)((AnimWorldObject*)obj)->data->indexOf(0xCA));
            u8 anim = ((AnimWorldObject*)obj)->data->indexOf(0x4D);
            blendTo(obj->obj->animEntity, anim);
            unk18C = 1;
        }
        gLevelSignTurnEnded = 0;
    }
}
#else
INCLUDE_ASM("src/seg3/level_sign", advance__9LevelSignl);
#endif

// Gains the focus: becomes the hub's shown sign, starts the idle animation, event 0x7A.
#ifdef NON_MATCHING
// differs: the byte at 0x15C loads into s0, not v1
void LevelSign::focusIn() {
    gLockedLevelTimer = 0;
    D_80127964 = 0;
    gUiManager->unk5C = this;
    GameSubContext* sub = gGameSubContext;
    shown = 1;
    if (gLevelSignTurnEnded == 0 && gLevelSignTurning == 0) {
        unk18C = 1;
        GolAnimatedEntity* e = obj->obj->animEntity;
        e->setAnim((u8)((AnimWorldObject*)obj)->data->indexOf(0x4D));
    }
    UiCommandRegistry* events = gUiCommandRegistry;
    events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_FOCUS, 0);
    if (strcmp(sub->unk110, getProps()->names[UI_LINK_NAME]) == 0) {
        if (gLevelSignBlink == 0) {
            if (beatenLevel(sub)) {
                gLevelSignBlink = 1;
            }
        }
    }
}
#else
INCLUDE_ASM("src/seg3/level_sign", focusIn__9LevelSign);
#endif

// Pressed: starts the level if it is open (or the cheat unk120 is set).
#ifdef NON_MATCHING
// differs: the level index is masked once, not at each call; registers
void LevelSign::select() {
    char code[8];
    s32 go = TRUE;
    ObjectRecord_Props4* p = (ObjectRecord_Props4*)props;
    GameSubContext* sub = gGameSubContext;
    LevelTable* levels = gLevelTable;
    Name8_Copy(code, p->level);
    u32 i = levels->findIndex(code);
    strcpy(sub->unk17C, p->level);
    s32 locked = FALSE;
    if (sub->unk24[(u8)i] == 0 || levels->isAllowedAtDifficulty((u8)i) == 0) {
        locked = TRUE;
    }
    if (locked) {
        go = FALSE;
    }
    if (levels->isLevelOpen((u8)i) == 0) {
        go = FALSE;
    }
    if (sub->unk120) {
        go = TRUE;
    }
    if (go) {
        playSound(0x106);
        strcpy(sub->unk110, getLink(UI_LINK_NAME)->getProps()->names[UI_LINK_NAME]);
        sub->unk128 = 0;
        if (strcmp(p->level, "STTutor") == 0) {
            gGameSubContext->unk128 = 1;
        }
        gRouteMap->applyLevelPlacement();
        gHeadlineDb->loadPage();
        sub->currentSong = 0x25;
        gMusicPlayer->play(SONG_NEWS, 0);
        findNextLocked();
    }
}
#else
INCLUDE_ASM("src/seg3/level_sign", select__9LevelSign);
#endif

// Finds the first level along links 7 (else 4) that is not open yet.
void LevelSign::findNextLocked() {
    char code[8];
    gNextLevelIndex = -1;
    D_8012795C = 0;
    UiElement* e = getLink(UI_LINK_RIGHT);
    if (e == NULL) {
        e = getLink(UI_LINK_UP);
    }
    s32 searching = TRUE;
    while (e != NULL && searching) {
        ObjectRecord_Props4* p = (ObjectRecord_Props4*)e->props;
        Name8_Copy(code, p->level);
        u32 i = gLevelTable->findIndex(code);
        if (gGameSubContext->unk24[(u8)i] == 0) {
            gNextLevelIndex = i;
            strcpy(gNextLevelName, p->names[0]);
            searching = FALSE;
            D_8012795C = 0;
        }
        e = e->getLink(UI_LINK_RIGHT);
    }
}

// Action 3: turns to link 7 if that level can be entered, else flashes "RGAR" and shows the
// points still needed for 3 s.
#ifdef NON_MATCHING
// differs: registers and scheduling; 2 instructions short
s32 LevelSign::pressRight() {
    char code[8];
    GameSubContext* sub = gGameSubContext;
    D_80127964 = 0;
    UiElement* next = getLink(UI_LINK_RIGHT);
    if (next != NULL) {
        if (gLevelSignTurning != 0 || gLevelSignTurnEnded != 0) {
            return 0;
        }
        s32 go = TRUE;
        s32 hidden = FALSE;
        Name8_Copy(code, levelCode(next));
        LevelTable* levels = gLevelTable;
        u32 index = levels->findIndex(code);
        u8 i = index;
        if (levels->isAllowedAtDifficulty(i) == 0) {
            hidden = gGameSubContext->unk120 < 1;
        }
        if (hidden) {
            go = FALSE;
        }
        if (sub->unk24[(u8)index] == 0) {
            go = FALSE;
        }
        if (levels->isLevelOpen(i) == 0) {
            go = FALSE;
        }
        if (sub->unk120) {
            go = TRUE;
        }
        if (!go) {
            element("RGAR")->select();
            playSound(0xFB);
            gLockedLevelTimer = 3000;
            return 0;
        }
        turning = 1;
        gLevelSignTurning = 1;
        gLevelSignTurn = 1;
        obj->obj->animEntity->setAnim((u8)((AnimWorldObject*)obj)->data->indexOf(0xC5));
        obj->obj->animEntity->flags &= ~0x40000;
        element("RRAR")->select();
        playSound(0xFD);
        return 1;
    }
    playSound(0xFB);
    return 0;
}
#else
INCLUDE_ASM("src/seg3/level_sign", pressRight__9LevelSign);
#endif

// Action 1: turns to link 6.
#ifdef NON_MATCHING
// differs: registers: the found element's copy; delay-slot use
s32 LevelSign::pressLeft() {
    gLockedLevelTimer = 0;
    D_80127964 = 0;
    if (getLink(UI_LINK_LEFT) != NULL) {
        if (gLevelSignTurning != 0 || gLevelSignTurnEnded != 0) {
            element("LGAR")->select();
            return 0;
        }
        turning = 1;
        gLevelSignTurning = 1;
        gLevelSignTurn = 0;
        obj->obj->animEntity->setAnim((u8)((AnimWorldObject*)obj)->data->indexOf(0xC7));
        obj->obj->animEntity->flags &= ~0x40000;
        element("LRAR")->select();
        playSound(0xFD);
        return 1;
    }
    playSound(0xFB);
    return 0;
}
#else
INCLUDE_ASM("src/seg3/level_sign", pressLeft__9LevelSign);
#endif

// Action 5: turns to link 4.
s32 LevelSign::pressUp() {
    playSound(S_CURSMOVE);
    if (getLink(UI_LINK_UP) != NULL) {
        if (gLevelSignTurning == 0 && gLevelSignTurnEnded == 0) {
            turning = 1;
            gLevelSignTurning = 1;
            obj->obj->animEntity->setAnim((u8)((AnimWorldObject*)obj)->data->indexOf(0xCB));
            obj->obj->animEntity->flags &= ~0x40000;
            gLevelSignTurn = 2;
            playSound(0xFD);
            return 1;
        }
    }
    return 0;
}

// Action 7: turns to link 5 if that level can be entered, else shows the coins still needed.
#ifdef NON_MATCHING
// differs: registers and scheduling; 1 instruction short
s32 LevelSign::pressDown() {
    char code[8];
    s32 go = TRUE;
    GameSubContext* sub = gGameSubContext;
    gLockedLevelTimer = 0;
    D_80127964 = 0;
    playSound(S_CURSMOVE);
    UiElement* next = getLink(UI_LINK_DOWN);
    if (next != NULL) {
        if (gLevelSignTurning != 0 || gLevelSignTurnEnded != 0) {
            return 0;
        }
        s32 hidden = FALSE;
        Name8_Copy(code, levelCode(next));
        LevelTable* levels = gLevelTable;
        u32 index = levels->findIndex(code);
        if (levels->isAllowedAtDifficulty((u8)index) == 0) {
            hidden = gGameSubContext->unk120 == 0;
        }
        if (hidden) {
            go = FALSE;
        }
        s32 closed = FALSE;
        if (sub->unk24[(u8)index] == 0) {
            closed = sub->unk120 == 0;
        }
        if (closed) {
            go = FALSE;
        }
        if (!go) {
            playSound(0xFB);
            D_80127964 = 3000;
            return 0;
        }
        turning = 1;
        gLevelSignTurning = 1;
        obj->obj->animEntity->setAnim((u8)((AnimWorldObject*)obj)->data->indexOf(0xC9));
        obj->obj->animEntity->flags &= ~0x40000;
        gLevelSignTurn = 3;
        playSound(0xFD);
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("src/seg3/level_sign", pressDown__9LevelSign);
#endif

void LevelSign::focusOut() {
    shown = 0;
}

INCLUDE_RODATA("src/seg3/level_sign", _vt.9LevelSign);

LevelSign::~LevelSign() {
}

LevelSign::LevelSign() {
}

void LevelSign::release() {
    UiElement::release();
}

void LevelSign::setTextScale() {
    gTextRenderer->scale = 1.3f;
}

void LevelSign::func_80139A7C() {
}

void LevelSign::updateArrows(s32 dt) {
    ::updateArrows(dt);
}

void LevelSign::placeSbhp(Vec3f* pos) {
    placeSBHP(pos);
}

void LevelSign::func_80139BF4() {
}

void LevelSign::drawName(const char* text) {
    ::drawName(this, text);
}

void LevelSign::func_80139C90() {
}

// Hidden: everything back to rest, the model on animation 0x4D.
void LevelSign::reset() {
    UiElement::reset();
    shown = 0;
    turning = 0;
    gLevelSignTurning = 0;
    unk18C = 0;
    GolAnimatedEntity* e = obj->obj->animEntity;
    gLevelSignTurnEnded = 0;
    gLevelSignBlink = 0;
    e->flags |= 0x10000;
    gLockedLevelTimer = 0;
    D_80127964 = 0;
    e->setAnim((u8)((AnimWorldObject*)obj)->data->indexOf(0x4D));
}

void LevelSign::clearPromptTimers() {
    gLockedLevelTimer = 0;
    D_80127964 = 0;
}

char* LevelSign::getNextLevelName() {
    return gNextLevelName;
}

void LevelSign::setNextLevelName(const char* name) {
    strcpy(gNextLevelName, name);
}

s32 LevelSign::func_80139D74() {
    return D_8012795C;
}

s8 LevelSign::getNextLevel() {
    return gNextLevelIndex;
}

void LevelSign::vfunc74() {
}

void LevelSign::vfunc73() {
}

void LevelSign::vfunc72() {
}

void LevelSign::vfunc71() {
}

void LevelSign::releaseUp() {
}

void LevelSign::releaseDown() {
}

void LevelSign::releaseLeft() {
}

void LevelSign::releaseRight() {
}
