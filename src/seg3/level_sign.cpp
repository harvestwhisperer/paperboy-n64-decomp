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
#include "ids/tokens/obb.h"

s32 gLevelSignTurn = 0;
s32 gLevelSignTurning = 0;
s32 gLevelSignTurnEnded = 0;
s32 gLevelSignBlink = 0;
s32 gLevelSignBlinkPhase = 1;
s32 gLevelSignBlinkTimer = 0;

// An unused "NULL" of a header's inline function.
static inline const char* nullName() {
    return "NULL";
}

// Blends the animated entity into animation `anim`.
static inline void blendTo(GolAnimatedEntity* e, u16 anim) {
    e->blendAnim = anim;
    e->flags &= ~(ENTITY_BLENDING | ENTITY_LOOPING | ENTITY_FINISHED | ENTITY_NEXT_LOOPING);
    e->flags |= ENTITY_QUEUED;
    e->flags |= ENTITY_NEXT_LOOPING;
}

// The goalMet word of level `level`.
static inline s32 levelSetting(u8 level) {
    return gGameSettings->goalMet[level];
}

// Whether a sign's level is not open yet.
static inline s32 isLocked(u8 level) {
    return gGameSubContext->levelUnlocked[level] == 0;
}

// Whether the current level's three coins are all found, and were not when it was picked.
static inline s32 beatenLevel(GameSubContext* sub) {
    return (s8)sub->countCoins((u8)sub->levelIndex) >= 3 && (s8)sub->countCoins((u8)sub->levelIndex) > sub->coinsBefore;
}

// A UI element by name.
static inline UiElement* element(const char* name) {
    return (UiElement*)gObjectNameTable->find(name);
}

// The level code in a sign's properties.
static inline char* levelCode(UiElement* e) {
    return ((ObjectRecord_Props4*)e->props)->level;
}

void LevelSign::releaseRight() {
}

void LevelSign::releaseLeft() {
}

void LevelSign::releaseDown() {
}

void LevelSign::releaseUp() {
}

void LevelSign::pressCLeft() {
}

void LevelSign::pressCUp() {
}

void LevelSign::pressCDown() {
}

void LevelSign::pressCRight() {
}

s8 LevelSign::getNextLevel() {
    return gNextLevelIndex;
}

s32 LevelSign::func_80139D74() {
    return D_8012795C;
}

void LevelSign::setNextLevelName(const char* name) {
    strcpy(gNextLevelName, name);
}

char* LevelSign::getNextLevelName() {
    return gNextLevelName;
}

void LevelSign::clearPromptTimers() {
    gLockedLevelTimer = 0;
    gCoinsNeededTimer = 0;
}

// Hidden: everything back to rest, the model on animation 0x4D.
void LevelSign::reset() {
    UiElement::reset();
    shown = 0;
    turning = 0;
    gLevelSignTurning = 0;
    modelShown = 0;
    GolAnimatedEntity* e = obj->obj->animEntity;
    gLevelSignTurnEnded = 0;
    gLevelSignBlink = 0;
    e->flags |= ENTITY_PLAYING;
    gLockedLevelTimer = 0;
    gCoinsNeededTimer = 0;
    e->setAnim((u8)((AnimWorldObject*)obj)->data->indexOf(OBB_AS_IDLE));
}

void LevelSign::func_80139C90() {
}

// The level's name on "OVMM".
void LevelSign::drawName(const char* name) {
    char buf[104];
    strcpy(buf, name);
    TextRenderer* text = gTextRenderer;
    text->align = 1;
    text->color = 5;
    text->scale = 1.7f;
    if (shown || turning) {
        ((UiElement*)gObjectNameTable->find("OVMM"))->drawTextLines(name, 1.6f);
    }
}

void LevelSign::func_80139BF4() {
}

// Places "SBHP" 4 above `pos`.
void LevelSign::placeSbhp(Vec3f* pos) {
    GameObject* e = gObjectNameTable->find("SBHP");
    Vec3f p = *pos;
    p.y += 4.0;
    p.z = 1.0f;
    e->moveTo(&p, 1);
}

// Advances the four arrows.
void LevelSign::updateArrows(s32 dt) {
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

void LevelSign::func_80139A7C() {
}

void LevelSign::setTextScale() {
    gTextRenderer->scale = 1.3f;
}

void LevelSign::release() {
    UiElement::release();
}

LevelSign::LevelSign() {
}

LevelSign::~LevelSign() {
}

void LevelSign::focusOut() {
    shown = 0;
}

// Draws the arrow to link 6 and the one to link 7: open ("RRAR") or closed ("RGAR", with the
// points the level needs and, for 3 s after a refused turn, "GET n more").
void LevelSign::drawArrows() {
    Vec3f pos = {0.0f, 0.0f, 1.0f};
    char text[32];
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
        Name8_Copy(code, levelCode(next));
        s32 show = TRUE;
        LevelInfo* level = levels->find(code);
        u32 index = levels->findIndex(code);
        u8 i = index;
        s32 open = sub->levelUnlocked[i] != 0;
        s32 known = levels->isAllowedAtDifficulty(i) != 0;
        if ((i == 12 || i == 19) && levelSetting(index - 1) == 0 && sub->maxSubs == -1) {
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
                    t->color = 5;
                    t->align = 1;
                    t->draw("NEED", e, 0.5f, 0.8f, 1.5f);
                    t->draw(text, e, 0.5f, -0.8f, 1.5f);
                    if (gLockedLevelTimer != 0) {
                        Vec3f boxPos;
                        Vec3f markPos;
                        next = element("TBOX");
                        next->appear();
                        memset(&boxPos, 0, sizeof(boxPos));
                        boxPos.x = 0.0f;
                        boxPos.y = -1.0f;
                        boxPos.z = -5.0f;
                        next->moveTo(&boxPos, 1);
                        next->render();
                        next->disappear();
                        t->align = 0;
                        t->color = 3;
                        t->scale = 2.5f;
                        t->draw("GET", this, -2.0f, 1.7f, 8.0f);
                        sprintf(text, "%d", need - sub->unlockTotal);
                        t->align = 2;
                        t->scale = 2.7f;
                        t->draw(text, this, 1.0f, -1.25f, 8.0f);
                        t->align = 1;
                        next = element("MBOX");
                        next->appear();
                        memset(&markPos, 0, sizeof(markPos));
                        markPos.x = 1.5f;
                        markPos.y = -1.0f;
                        markPos.z = 10.0f;
                        next->moveTo(&markPos, 1);
                        next->render();
                        next->disappear();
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

// Draws the level's medal (LevelRecord::bestGrade: 0 none, 1 bronze, 2 silver, 3 gold) and "+n".
void LevelSign::drawMedal() {
    GameObject* medal = NULL;
    Vec3f pos = {0.0f, -8.0f, 1.0f};
    char code[8];
    GameSubContext* sub = gGameSubContext;
    TextRenderer* t = gTextRenderer;
    Name8_Copy(code, levelCode(this));
    s32 points = 0;
    LevelRecord* rec = &sub->levelRecords[(u8)gLevelTable->findIndex(code)];
    t->color = 1;
    t->scale = 1.3f;
    GameObject* box = gObjectNameTable->find("DUMY");
    switch ((s32)rec->bestGrade) {
        case 0:
            points = 0;
            medal = gObjectNameTable->find("UABL");
            break;
        case 1:
            points = 1;
            t->color = 6;
            medal = gObjectNameTable->find("UABZ");
            t->draw("BRONZE", box, 0.5f, -8.5f, 1.5f);
            break;
        case 2:
            points = 2;
            t->color = 1;
            medal = gObjectNameTable->find("UASR");
            t->draw("SILVER", box, 0.5f, -8.2f, 1.5f);
            break;
        case 3:
            points = 3;
            t->color = 5;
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

// Draws the level's counts ("TOTAL", the points, "n of m") and "LEVEL COMPLETE!".
void LevelSign::drawCounts(LevelSlotFlags* save, LevelRecord* rec, LevelInfo* level, s32 index) {
    char buf[32];
    s32 got;
    TextRenderer* t = gTextRenderer;
    GameSubContext* sub = gGameSubContext;
    GameObject* box = gObjectNameTable->find("DUMY");
    gRoute->initFromSave(save, index);
    if (save->saved == 0) {
        got = gLevelTable->levels[index]->startSubscribers;
    } else {
        got = save->countSubscribed();
    }
    s32 total = gLevelTable->levels[index]->houseCount;
    t->align = 1;
    t->scale = 1.3f;
    t->color = 1;
    sprintf(buf, "TOTAL");
    t->drawShadowed(buf, box, 9.2f, 7.75f, 5.0f);
    sprintf(buf, "%d", sub->unlockTotal);
    t->color = 3;
    t->drawShadowed(buf, box, 10.5f, 5.95f, 5.0f);
    t->align = 1;
    if (total == 0) {
        got = 0;
    }
    t->align = 2;
    t->color = 3;
    t->scale = 1.5f;
    sprintf(buf, "%d", got);
    t->drawShadowed(buf, box, -8.0f, -5.5f, 5.0f);
    t->align = 0;
    t->scale = 1.3f;
    sprintf(buf, "of %d", total);
    t->drawShadowed(buf, box, -10.0f, -7.5f, 5.0f);
    if (got >= total && gLockedLevelTimer == 0 && gCoinsNeededTimer == 0 && gLevelSignTurning == 0 && gLevelSignTurnEnded == 0) {
        t->align = 1;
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

// Draws "SCORE" and "TOTAL" with the record's score and the level table's total.
void LevelSign::drawScore(LevelRecord* rec) {
    char buf[32];
    TextRenderer* t = gTextRenderer;
    s32 score = rec->entries[0].score;
    s32 total = gLevelTable->getTotalBestScore();
    GameObject* box = gObjectNameTable->find("DUMY");
    t->align = 1;
    t->color = 1;
    t->scale = 1.3f;
    strcpy(buf, "SCORE");
    t->drawShadowed(buf, box, -11.0f, -8.5f, 1.5f);
    strcpy(buf, "TOTAL");
    t->drawShadowed(buf, box, -11.0f, -10.0f, 1.5f);
    t->align = 0;
    t->color = 2;
    sprintf(buf, "%d", score);
    t->drawShadowed(buf, box, -7.0f, -8.5f, 1.5f);
    sprintf(buf, "%d", total);
    t->drawShadowed(buf, box, -7.0f, -10.0f, 1.5f);
}

// Draws the sign while it is shown or turning: the arrows, the name, the info panel, the counts
// or the medal, and the button prompts.
s32 LevelSign::render() {
    Vec3f pos;
    char code[8];
    UiElement* e;
    LevelTable* levels = gLevelTable;
    s32 visible = FALSE;
    if ((shown && gLevelSignTurning == 0) || turning) {
        visible = TRUE;
    }
    if (!visible) {
        return 0;
    }
    pos.x = 0.0f;
    pos.y = -0.7f;
    pos.z = -9.0f;
    moveTo(&pos, 1);
    if (modelShown) {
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
    drawName(level->title);
    GameSubContext* sub = gGameSubContext;
    u32 index = levels->findIndex(code);
    LevelRecord* rec = &sub->levelRecords[index];
    LevelSlotFlags* save = &rec->slots;
    if (shown) {
        gObjectNameTable->find("INFO");
        t->color = 1;
        t->scale = 0.6f;
        e = getLink(UI_LINK_DOWN);
        if (e != NULL) {
            drawInfoPanel(e, index);
        }
    }
    t->scale = 0.8f;
    if (sub->levelUnlocked[(u8)index] != 0 && (shown == 1 || turning)) {
        if (level->kind == 0) {
            drawCounts(save, rec, level, index);
        } else if (level->kind != 7) {
            gTextRenderer->scale = 1.3f;
            if (index != 0) {
                drawMedal();
            }
        }
    }
    e = (UiElement*)gObjectNameTable->find("DUMY");
    Vec3f zero;
    memset(&zero, 0, sizeof(zero));
    e->moveTo(&zero, 1);
    t->scale = 1.7f;
    t->color = 1;
    char button[7] = "\x02:MENU";
    t->drawShadowed(button, e, 8.7f, -8.5f, 1.5f);
    button[2] = 'G';
    button[3] = 'O';
    button[4] = '\0';
    button[0] = 1;
    t->drawShadowed(button, e, 10.0f, -6.5f, 1.5f);
    return 0;
}

// The info panel: the medal of a finished level, else "DAMT", the coins found ("CN1".."CN3")
// and, for 3 s after a refused turn, "GET n" more coins.
void LevelSign::drawInfoPanel(UiElement* info, s32 index) {
    GameObject* e = NULL;
    Vec3f pos;
    char code[8];
    GameSubContext* sub = gGameSubContext;
    GameSubContext* ctx = sub;
    Name8_Copy(code, levelCode(info));
    u32 i = gLevelTable->findIndex(code);
    s32 done = 0;
    u8 idx = index;
    LevelRecord* rec = &sub->levelRecords[i];
    pos.x = 0.0f;
    pos.y = -9.0f;
    pos.z = 1.0f;
    if (sub->levelUnlocked[idx] != 0) {
        done = sub->levelUnlocked[(u8)i] != 0;
    }
    if (done) {
        switch ((s32)rec->bestGrade) {
            case 0:
                e = gObjectNameTable->find("DABL");
                break;
            case 1:
                e = gObjectNameTable->find("DABZ");
                break;
            case 2:
                e = gObjectNameTable->find("DASR");
                break;
            case 3:
                e = gObjectNameTable->find("DAGD");
                break;
        }
        e->moveTo(&pos, 1);
        e->appear();
        e->render();
        e->disappear();
    } else {
        e = gObjectNameTable->find("DAMT");
        e->moveTo(&pos, 1);
        e->appear();
        e->render();
        e->disappear();
        TextRenderer* t = gTextRenderer;
        char coin[2];
        t->color = 1;
        t->scale = 1.0f;
        coin[0] = 7;
        coin[1] = '\0';
        if (sub->isCoinFoundAt(0, index)) {
            e = gObjectNameTable->find("CN1");
            e->moveTo(&pos, 1);
            e->appear();
            e->render();
            e->disappear();
        }
        if (sub->isCoinFoundAt(1, index)) {
            e = gObjectNameTable->find("CN2");
            e->moveTo(&pos, 1);
            e->appear();
            e->render();
            e->disappear();
        }
        if (sub->isCoinFoundAt(2, index)) {
            e = gObjectNameTable->find("CN3");
            e->moveTo(&pos, 1);
            e->appear();
            e->render();
            e->disappear();
        }
        if (gCoinsNeededTimer != 0) {
            Vec3f boxPos;
            char text[32];
            e = gObjectNameTable->find("TBOX");
            e->appear();
            memset(&boxPos, 0, sizeof(boxPos));
            boxPos.x = 0.0f;
            boxPos.y = -1.0f;
            boxPos.z = -5.0f;
            e->moveTo(&boxPos, 1);
            e->render();
            e->disappear();
            t->align = 0;
            t->color = 3;
            t->scale = 2.5f;
            t->draw("GET", this, -2.0f, 1.7f, 8.0f);
            sprintf(text, "%d", 3 - (s8)ctx->countCoins((u8)index));
            t->draw(text, this, -2.0f, -1.0f, 8.0f);
            sprintf(text, "%c", 7);
            t->color = 1;
            t->draw(text, this, 1.0f, -1.0f, 8.0f);
        }
    }
}

// Advances the model and the arrows, the prompt timers and the turn animations.
void LevelSign::advance(s32 dt) {
    obj->update(dt);
    if (shown) {
        gRandIndex = (gRandIndex + 1) & (RAND_TABLE_SIZE - 1);
        GameSubContext* sub = gGameSubContext;
        updateArrows(dt);
        if (strcmp(sub->levelSignName, getProps()->names[UI_LINK_NAME]) == 0) {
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
        if (gCoinsNeededTimer != 0) {
            gCoinsNeededTimer -= dt;
            if (gCoinsNeededTimer < 0) {
                gCoinsNeededTimer = 0;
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
            obj->obj->animEntity->setAnim((u8)((AnimWorldObject*)obj)->data->indexOf(OBB_AS_LTIN));
            u8 anim = ((AnimWorldObject*)obj)->data->indexOf(OBB_AS_IDLE);
            blendTo(obj->obj->animEntity, anim);
            modelShown = 1;
        } else if (kind == 1) {
            obj->obj->animEntity->setAnim((u8)((AnimWorldObject*)obj)->data->indexOf(OBB_AS_RTIN));
            u8 anim = ((AnimWorldObject*)obj)->data->indexOf(OBB_AS_IDLE);
            blendTo(obj->obj->animEntity, anim);
            modelShown = 1;
        } else if (kind == 2) {
            obj->obj->animEntity->setAnim((u8)((AnimWorldObject*)obj)->data->indexOf(OBB_AS_UPIN));
            u8 anim = ((AnimWorldObject*)obj)->data->indexOf(OBB_AS_IDLE);
            blendTo(obj->obj->animEntity, anim);
            modelShown = 1;
        } else if (kind == 3) {
            obj->obj->animEntity->setAnim((u8)((AnimWorldObject*)obj)->data->indexOf(OBB_AS_DNIN));
            u8 anim = ((AnimWorldObject*)obj)->data->indexOf(OBB_AS_IDLE);
            blendTo(obj->obj->animEntity, anim);
            modelShown = 1;
        }
        gLevelSignTurnEnded = 0;
    }
}

// Gains the focus: becomes the hub's shown sign, starts the idle animation, event 0x7A.
void LevelSign::focusIn() {
    gLockedLevelTimer = 0;
    gCoinsNeededTimer = 0;
    gUiManager->keptFocus = this;
    GameSubContext* sub = gGameSubContext;
    shown = 1;
    if (gLevelSignTurnEnded == 0 && gLevelSignTurning == 0) {
        modelShown = 1;
        GolAnimatedEntity* e = obj->obj->animEntity;
        e->setAnim((u8)((AnimWorldObject*)obj)->data->indexOf(OBB_AS_IDLE));
    }
    UiCommandRegistry* events = gUiCommandRegistry;
    events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_FOCUS, 0);
    if (strcmp(sub->levelSignName, getProps()->names[UI_LINK_NAME]) == 0) {
        if (gLevelSignBlink == 0) {
            if (beatenLevel(sub)) {
                gLevelSignBlink = 1;
            }
        }
    }
}

// Pressed: starts the level if it is open (or allLevelsOpen is set).
void LevelSign::select() {
    char code[8];
    ObjectRecord_Props4* p = (ObjectRecord_Props4*)props;
    GameSubContext* sub = gGameSubContext;
    LevelTable* levels = gLevelTable;
    Name8_Copy(code, p->level);
    s32 go = TRUE;
    u32 i = levels->findIndex(code);
    strcpy(sub->levelName, p->level);
    u8 l = i;
    s32 locked = FALSE;
    if (sub->levelUnlocked[l] == 0 || levels->isAllowedAtDifficulty((u8)i) == 0) {
        locked = TRUE;
    }
    if (locked) {
        go = FALSE;
    }
    if (levels->isLevelOpen((u8)i) == 0) {
        go = FALSE;
    }
    if (sub->allLevelsOpen) {
        go = TRUE;
    }
    if (go) {
        playSound(0x106);
        strcpy(sub->levelSignName, getLink(UI_LINK_NAME)->getProps()->names[UI_LINK_NAME]);
        sub->tutorialPicked = 0;
        if (strcmp(p->level, "STTutor") == 0) {
            gGameSubContext->tutorialPicked = 1;
        }
        gRouteMap->applyLevelPlacement();
        gHeadlineDb->loadPage();
        sub->currentSong = SONG_NEWS;
        gMusicPlayer->play(SONG_NEWS, 0);
        findNextLocked();
    }
}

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
    while (1) {
        if (e == NULL || !searching) {
            break;
        }
        ObjectRecord_Props4* p = (ObjectRecord_Props4*)e->props;
        Name8_Copy(code, levelCode(e));
        LevelTable* levels = gLevelTable;
        u32 i = levels->findIndex(code);
        if (isLocked(i)) {
            gNextLevelIndex = i;
            setNextLevelName(p->names[0]);
            searching = FALSE;
            D_8012795C = 0;
        }
        e = e->getLink(UI_LINK_RIGHT);
    }
}

// Action 3: turns to link 7 if that level can be entered, else flashes "RGAR" and shows the
// points still needed for 3 s.
s32 LevelSign::pressRight() {
    char code[8];
    GameSubContext* sub = gGameSubContext;
    gCoinsNeededTimer = 0;
    UiElement* next = getLink(UI_LINK_RIGHT);
    if (next != NULL) {
        if (gLevelSignTurning != 0 || gLevelSignTurnEnded != 0) {
            return 0;
        }
        Name8_Copy(code, levelCode(next));
        s32 go = TRUE;
        s32 hidden = FALSE;
        LevelTable* levels = gLevelTable;
        u32 index = levels->findIndex(code);
        u8 i = index;
        if (levels->isAllowedAtDifficulty(i) == 0) {
            hidden = gGameSubContext->allLevelsOpen < 1;
        }
        if (hidden) {
            go = FALSE;
        }
        if (sub->levelUnlocked[(u8)index] == 0) {
            go = FALSE;
        }
        if (levels->isLevelOpen(i) == 0) {
            go = FALSE;
        }
        if (sub->allLevelsOpen) {
            go = TRUE;
        }
        if (!go) {
            next = element("RGAR");
            next->select();
            playSound(0xFB);
            gLockedLevelTimer = 3000;
            return 0;
        }
        turning = 1;
        gLevelSignTurning = 1;
        gLevelSignTurn = 1;
        obj->obj->animEntity->setAnim((u8)((AnimWorldObject*)obj)->data->indexOf(OBB_AS_RTOUT));
        obj->obj->animEntity->flags &= ~ENTITY_LOOPING;
        next = element("RRAR");
        next->select();
        playSound(0xFD);
        return 1;
    }
    playSound(0xFB);
    return 0;
}

// Action 1: turns to link 6.
s32 LevelSign::pressLeft() {
    gLockedLevelTimer = 0;
    gCoinsNeededTimer = 0;
    UiElement* e = getLink(UI_LINK_LEFT);
    if (e != NULL) {
        if (gLevelSignTurning != 0 || gLevelSignTurnEnded != 0) {
            e = element("LGAR");
            e->select();
            return 0;
        }
        turning = 1;
        gLevelSignTurn = 0;
        gLevelSignTurning = 1;
        obj->obj->animEntity->setAnim((u8)((AnimWorldObject*)obj)->data->indexOf(OBB_AS_LTOUT));
        obj->obj->animEntity->flags &= ~ENTITY_LOOPING;
        e = element("LRAR");
        e->select();
        playSound(0xFD);
        return 1;
    }
    playSound(0xFB);
    return 0;
}

// Action 5: turns to link 4.
s32 LevelSign::pressUp() {
    playSound(S_CURSMOVE);
    if (getLink(UI_LINK_UP) != NULL) {
        if (gLevelSignTurning == 0 && gLevelSignTurnEnded == 0) {
            turning = 1;
            gLevelSignTurning = 1;
            obj->obj->animEntity->setAnim((u8)((AnimWorldObject*)obj)->data->indexOf(OBB_AS_UPOUT));
            obj->obj->animEntity->flags &= ~ENTITY_LOOPING;
            gLevelSignTurn = 2;
            playSound(0xFD);
            return 1;
        }
    }
    return 0;
}

// Action 7: turns to link 5 if that level can be entered, else shows the coins still needed.
s32 LevelSign::pressDown() {
    char code[8];
    s32 go = TRUE;
    GameSubContext* sub = gGameSubContext;
    gLockedLevelTimer = 0;
    gCoinsNeededTimer = 0;
    playSound(S_CURSMOVE);
    UiElement* next = getLink(UI_LINK_DOWN);
    if (next != NULL) {
        if (gLevelSignTurning != 0 || gLevelSignTurnEnded != 0) {
            return 0;
        }
        Name8_Copy(code, levelCode(next));
        s32 hidden = FALSE;
        LevelTable* levels = gLevelTable;
        u32 index = levels->findIndex(code);
        u8 i = index;
        if (levels->isAllowedAtDifficulty(i) == 0) {
            hidden = gGameSubContext->allLevelsOpen == 0;
        }
        if (hidden) {
            go = FALSE;
        }
        s32 closed = FALSE;
        if (sub->levelUnlocked[(u8)index] == 0) {
            closed = sub->allLevelsOpen == 0;
        }
        if (closed) {
            go = FALSE;
        }
        if (!go) {
            playSound(0xFB);
            gCoinsNeededTimer = 3000;
            return 0;
        }
        turning = 1;
        gLevelSignTurning = 1;
        obj->obj->animEntity->setAnim((u8)((AnimWorldObject*)obj)->data->indexOf(OBB_AS_DNOUT));
        obj->obj->animEntity->flags &= ~ENTITY_LOOPING;
        gLevelSignTurn = 3;
        playSound(0xFD);
        return 1;
    }
    return 0;
}
