#include "common.h"
#include "types/ui_level_intro.h"
#include "types/game.h"
#include "types/level_table.h"
#include "types/world_object.h"
#include "types/track_obj.h"
#include "types/object_name_table.h"
#include "types/ui_command_registry.h"
#include "types/gol_animated_entity.h"
#include "types/text_renderer.h"
#include "types/app.h"
#include "types/render/gol_render_device.h"
#include "src/main/game_context.h"
#include "src/main/name_utils.h"
#include "src/seg2/object_name_table.h"
#include "src/seg2/level_table.h"
#include "src/seg2/ui_commands.h"
#include "src/seg2/route_map.h"
#include "src/seg2/text_renderer.h"
#include "src/seg3/ui_level_intro.h"

// An unused "NULL" of a header's inline function.
static inline const char* nullName() {
    return "NULL";
}

// The next draw marks the intro started.
s32 gLevelIntroStartRequest = 0;

// Each level's goal text.
const char* gLevelGoalTexts[28] = {
    "",
    "",
    "RACE TIME!%C\t FINISH WITH TIME%C\t ON THE CLOCK.",
    "",
    "RACE TIME! REACH%C\t ALL CHECKPOINTS WITH%C\t TIME ON THE CLOCK.",
    "",
    "Collect fireflies!",
    "",
    "Do stunts!",
    "",
    "Collect Brains!",
    "The evil Dr. Tesla%C\t created a monster!%C\t Papers don't hurt it,%C\t but there must be%C\t a way to destroy it!",
    "",
    "DO STUNTS!",
    "",
    "Collect Frogs!",
    "",
    "Hit Animals!",
    "Dr. Tesla's brain%C\t is in the big gorilla.%C\t Papers aren't enough%C\t to blow him up!",
    "",
    "Race around the%C\t docks 3 times and%C\t then up the Volcano!",
    "",
    "AHHHH!!! ZOMBIES!!!%C\t whack them!",
    "",
    "CHASE THE BOMBER'S%C\t CAR! RUN INTO TNT!%C\t AVOID BOMBS!",
    "",
    "HIT ALIENS!",
    "The Aliens have%C\t kidnapped %P!%C\t Defeat all the aliens!%C\t Thwart their evil!%C\t Save the world!",
};

// The level table, read anew at each use.
static inline LevelTable* levelTable() {
    return gLevelTable;
}

// Writes `str` on `e` in colour 5, one word per line.
static inline void drawCaption(TextRenderer* text, UiElement* e, const char* str) {
    text->color = 5;
    text->scale = 1.8f;
    e->drawTextLines(str, 1.6f);
}

// The round state, read anew at each use.
static inline GameSubContext* getSub() {
    return gGameSubContext;
}

void UiLevelIntro::releaseRight() {
}

void UiLevelIntro::releaseLeft() {
}

void UiLevelIntro::releaseDown() {
}

void UiLevelIntro::releaseUp() {
}

s32 UiLevelIntro::isStarted() {
    return started;
}

void UiLevelIntro::reset() {
    UiElement::reset();
    gLevelIntroStartRequest = 0;
    RouteMap* map = gRouteMap;
    focused = 0;
    this->mapAngle = 0.0f;
    mapOffset.x = 0;
    mapOffset.y = 0;
    this->miniMapOffset.x = 0;
    this->miniMapOffset.y = 0;
    this->miniMapOffset.z = 0;
    started = 0;
    map->playerIconOn = 1;
    map->blinkPlayerIcon = 0;
}

void UiLevelIntro::release() {
    UiElement::release();
}

UiLevelIntro::UiLevelIntro() {
    unk188 = 0;
    unk18C = 1000;
}

UiLevelIntro::~UiLevelIntro() {
}

// Gains the focus: keeps some of the round's state and shows the route map.
void UiLevelIntro::focusIn() {
    RouteMap* map = gRouteMap;
    focused = 1;
    this->mapScreenEye = getSub()->mapScreenEye;
    this->mapEye = getSub()->mapEye;
    mapOffset = map->mapOffset;
    this->mapAngle = getSub()->mapAngle;
    this->miniMapOffset = getSub()->miniMapOffset;
    UiCommandRegistry* events = gUiCommandRegistry;
    events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_FOCUS, 0);
    map->blinkSubscribers = 1;
    map->countShownHouses();
}

void UiLevelIntro::focusOut() {
    focused = 0;
    UiCommandRegistry* events = gUiCommandRegistry;
    events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_UNFOCUS, 0);
}

// Action 0: hides the route map; the next draw marks the intro started.
void UiLevelIntro::select() {
    UiCommandRegistry* events = gUiCommandRegistry;
    events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_UNFOCUS, 0);
    RouteMap* map = gRouteMap;
    map->blinkSubscribers = 0;
    map->blinkPlayerIcon = 0;
    gLevelIntroStartRequest = 1;
}

s32 UiLevelIntro::pressUp() {
    return 1;
}

s32 UiLevelIntro::pressDown() {
    return 1;
}

void UiLevelIntro::pressCRight() {
}

void UiLevelIntro::pressCLeft() {
}

void UiLevelIntro::pressCUp() {
}

void UiLevelIntro::pressCDown() {
}

s32 UiLevelIntro::pressRight() {
    return 1;
}

s32 UiLevelIntro::pressLeft() {
    return 1;
}

void UiLevelIntro::func_8013B6AC() {
}

void UiLevelIntro::advance(s32 steps) {
}

// Draws the intro: the goal text, the targets, the houses still to hit, "%VABT:GO" and the
// character's caption from the level table.
s32 UiLevelIntro::render() {
    LevelTable* table = levelTable();
    RouteMap* map = gRouteMap;
    gObjectNameTable->find("BY")->obj->obj->animEntity->speed = 0.0f;
    LevelInfo* level = table->levels[gGameSubContext->levelIndex];
    if (level->kind == 0) {
        GolRenderDevice* dev = gGameContextPtr->app->renderDevice;
        dev->disableZBuffer(0);
        map->drawScreen();
        dev->enableZBuffer();
    }
    TextRenderer* text = gTextRenderer;
    text->color = 1;
    text->scale = 1.7f;
    text->drawFormatted("%VABT:GO", this, 10.0f, -9.0f, 1.0f, 0);
    text->scale = 1.2f;
    UiElement* caption = (UiElement*)gObjectNameTable->find("NEOV");
    char name[8];
    Name8_Copy(name, gGameSubContext->levelName);
    level = table->find(name);
    drawCaption(text, caption, level->title);
    drawGoalAndTargets();
    drawHousesToHit(level);
    do {
        if (gLevelIntroStartRequest != 0) {
            started = 1;
        }
    } while (0);
    return 0;
}

// The route map's houses still to hit ("HIT %d", by the "MBOX" object), or "LEVEL COMPLETE!
// PLAY FOR HIGH SCORES!" once all are; only for levels of kind 0.
void UiLevelIntro::drawHousesToHit(LevelInfo* level) {
    TextRenderer* text = gTextRenderer;
    TextRenderer* t2 = text;
    if (level->kind == 0) {
        RouteMap* map = gRouteMap;
        u8 hit = map->shownCount;
        if (hit != map->count) {
            char buf[0x68];
            sprintf(buf, "%d", hit);
            text->color = 5;
            text->scale = 2.0f;
            text->drawShadowed("HIT", this, -9.0f, -6.0f, 1.5f);
            text->drawShadowed(buf, this, -10.0f, -8.5f, 1.5f);
            Vec3f pos = { -9.0f, -8.8f, 0.0f };
            Vec3f* p = &pos;
            if (hit >= 10) {
                p->x += 1.0f;
            }
            GameObject* box = gObjectNameTable->find("MBOX");
            box->moveTo(p, 1);
            box->appear();
            box->render();
            box->disappear();
        } else {
            t2->color = 5;
            t2->scale = 2.0f;
            t2->drawShadowed("LEVEL", this, 1.0f, 3.0f, 1.5f);
            t2->drawShadowed("COMPLETE!", this, 1.0f, 1.0f, 1.5f);
            t2->drawShadowed("PLAY", this, 1.0f, -1.0f, 1.5f);
            t2->drawShadowed("FOR HIGH", this, 1.0f, -3.0f, 1.5f);
            t2->drawShadowed("SCORES!", this, 1.0f, -5.0f, 1.5f);
        }
    }
}

// The level's goal text, and its gold/silver/bronze targets in the level's unit.
void UiLevelIntro::drawGoalAndTargets() {
    u32 index = gGameSubContext->levelIndex;
    LevelTable* table = gLevelTable;
    LevelInfo* level = table->levels[index];
    TextRenderer* text = gTextRenderer;
    char buf[0x28];
    char unit[0x18];
    text->scale = 1.5f;
    text->color = 1;
    text->drawFormatted(gLevelGoalTexts[index], this, 0.0f, 3.0f, 1.8f, 1);
    switch (index) {
        case 2:
            strcpy(unit, "SECONDS");
            break;
        case 4:
            strcpy(unit, "SECONDS");
            break;
        case 6:
            strcpy(unit, "FIREFLIES");
            break;
        case 8:
            strcpy(unit, "POINTS");
            break;
        case 10:
            strcpy(unit, "BRAINS");
            break;
        case 13:
            strcpy(unit, "POINTS");
            break;
        case 15:
            strcpy(unit, "FROGS");
            break;
        case 17:
            strcpy(unit, "ANIMALS");
            break;
        case 20:
            strcpy(unit, "SECONDS");
            break;
        case 22:
            strcpy(unit, "ZOMBIES");
            break;
        case 24:
            strcpy(unit, "SECONDS");
            break;
        case 26:
            strcpy(unit, "ALIENS");
            break;
        default:
            unit[0] = '\0';
            break;
    }
    if (strlen(unit) != 0) {
        text->color = 5;
        sprintf(buf, "GOLD:");
        text->align = 2;
        text->draw(buf, this, -3.0f, -3.75f, 1.5f);
        sprintf(buf, "%d", level->grade1);
        text->align = 2;
        text->draw(buf, this, 2.0f, -3.75f, 1.5f);
        sprintf(buf, "%s", unit);
        text->align = 0;
        text->draw(buf, this, 3.0f, -3.75f, 1.5f);
        text->color = 1;
        sprintf(buf, "SILVER:");
        text->align = 2;
        text->draw(buf, this, -3.0f, -5.25f, 1.5f);
        sprintf(buf, "%d", level->grade2);
        text->align = 2;
        text->draw(buf, this, 2.0f, -5.25f, 1.5f);
        sprintf(buf, "%s", unit);
        text->align = 0;
        text->draw(buf, this, 3.0f, -5.25f, 1.5f);
        text->color = 6;
        sprintf(buf, "BRONZE:");
        text->align = 2;
        text->draw(buf, this, -3.0f, -6.75f, 1.5f);
        sprintf(buf, "%d", level->grade3);
        text->align = 2;
        text->draw(buf, this, 2.0f, -6.75f, 1.5f);
        sprintf(buf, "%s", unit);
        text->align = 0;
        text->draw(buf, this, 3.0f, -6.75f, 1.5f);
    }
}
