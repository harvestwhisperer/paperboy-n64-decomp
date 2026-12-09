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

// The goal texts of gLevelGoalTexts (its words point into this block).
INCLUDE_RODATA("src/seg3/ui_level_intro", sLevelGoalStrings);

// Draws the intro: the goal text, the targets, the houses still to hit, "%VABT:GO" and the
// character's caption from the level table.
static inline LevelTable* levelTable() {
    return gLevelTable;
}

// Writes `str` on `e` in colour 5, one word per line.
static inline void drawCaption(TextRenderer* text, UiElement* e, const char* str) {
    text->unk14 = 5;
    text->scale = 1.8f;
    e->drawTextLines(str, 1.6f);
}

#ifdef NON_MATCHING
s32 UiLevelIntro::render() {  // differs: s3/s4 swapped (this, the constant 1)
    LevelTable* table = levelTable();
    RouteMap* map = gRouteMap;
    gObjectNameTable->find("BY")->obj->obj->animEntity->speed = 0.0f;
    LevelInfo* level = table->levels[gGameSubContext->levelIndex];
    if (level->kind == 0) {
        GolRenderDevice* dev = (GolRenderDevice*)gGameContextPtr->unk48->unk78;
        dev->disableZBuffer(0);
        map->drawScreen();
        dev->enableZBuffer();
    }
    TextRenderer* text = gTextRenderer;
    text->unk14 = 1;
    text->scale = 1.7f;
    text->drawFormatted("%VABT:GO", this, 10.0f, -9.0f, 1.0f, 0);
    text->scale = 1.2f;
    UiElement* caption = (UiElement*)gObjectNameTable->find("NEOV");
    char name[8];
    Name8_Copy(name, gGameSubContext->unk17C);
    level = table->find(name);
    drawCaption(text, caption, level->title);
    drawGoalAndTargets();
    drawHousesToHit(level);
    if (gLevelIntroStartRequest != 0) {
        started = 1;
    }
    return 0;
}
#else
INCLUDE_ASM("src/seg3/ui_level_intro", render__12UiLevelIntro);
#endif

// The route map's houses still to hit ("HIT %d", by the "MBOX" object), or "LEVEL COMPLETE!
// PLAY FOR HIGH SCORES!" once all are; only for levels of kind 0.
#ifdef NON_MATCHING
void UiLevelIntro::drawHousesToHit(LevelInfo* level) {  // differs: the ROM keeps a second copy of `text` (one more saved register)
    TextRenderer* text = gTextRenderer;
    if (level->kind == 0) {
        RouteMap* map = gRouteMap;
        u8 hit = map->shownCount;
        if (hit != map->count) {
            char buf[0x68];
            sprintf(buf, "%d", hit);
            text->unk14 = 5;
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
            text->unk14 = 5;
            text->scale = 2.0f;
            text->drawShadowed("LEVEL", this, 1.0f, 3.0f, 1.5f);
            text->drawShadowed("COMPLETE!", this, 1.0f, 1.0f, 1.5f);
            text->drawShadowed("PLAY", this, 1.0f, -1.0f, 1.5f);
            text->drawShadowed("FOR HIGH", this, 1.0f, -3.0f, 1.5f);
            text->drawShadowed("SCORES!", this, 1.0f, -5.0f, 1.5f);
        }
    }
}
#else
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B47C);
INCLUDE_ASM("src/seg3/ui_level_intro", drawHousesToHit__12UiLevelIntroP9LevelInfo);
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B484);
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B490);
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B498);
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B4A0);
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B4AC);
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B4B4);
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B4C0);
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B4C8);
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B4CC);
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B4D0);
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B4D4);
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B4D8);
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B4DC);
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B4E0);
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B4E4);
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B4E8);
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B4EC);
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B4F0);
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B4F4);
#endif

// The level's goal text, and its gold/silver/bronze targets in the level's unit.
#ifdef NON_MATCHING
void UiLevelIntro::drawGoalAndTargets() {  // differs: matches; shares "%d" with drawHousesToHit (asm)
    u32 index = gGameSubContext->levelIndex;
    LevelTable* table = gLevelTable;
    LevelInfo* level = table->levels[index];
    TextRenderer* text = gTextRenderer;
    char buf[0x28];
    char unit[0x18];
    text->scale = 1.5f;
    text->unk14 = 1;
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
        text->unk14 = 5;
        sprintf(buf, "GOLD:");
        text->unkC = 2;
        text->draw(buf, this, -3.0f, -3.75f, 1.5f);
        sprintf(buf, "%d", level->grade1);
        text->unkC = 2;
        text->draw(buf, this, 2.0f, -3.75f, 1.5f);
        sprintf(buf, "%s", unit);
        text->unkC = 0;
        text->draw(buf, this, 3.0f, -3.75f, 1.5f);
        text->unk14 = 1;
        sprintf(buf, "SILVER:");
        text->unkC = 2;
        text->draw(buf, this, -3.0f, -5.25f, 1.5f);
        sprintf(buf, "%d", level->grade2);
        text->unkC = 2;
        text->draw(buf, this, 2.0f, -5.25f, 1.5f);
        sprintf(buf, "%s", unit);
        text->unkC = 0;
        text->draw(buf, this, 3.0f, -5.25f, 1.5f);
        text->unk14 = 6;
        sprintf(buf, "BRONZE:");
        text->unkC = 2;
        text->draw(buf, this, -3.0f, -6.75f, 1.5f);
        sprintf(buf, "%d", level->grade3);
        text->unkC = 2;
        text->draw(buf, this, 2.0f, -6.75f, 1.5f);
        sprintf(buf, "%s", unit);
        text->unkC = 0;
        text->draw(buf, this, 3.0f, -6.75f, 1.5f);
    }
}

#else
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B4F8);
INCLUDE_ASM("src/seg3/ui_level_intro", drawGoalAndTargets__12UiLevelIntro);
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B524);
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B52C);
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B534);
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B53C);
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B544);
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B548);
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B550);
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B558);
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B55C);
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B560);
INCLUDE_RODATA("src/seg3/ui_level_intro", jtbl_8012B568);
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B5CC);
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B5D0);
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B5D4);
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B5D8);
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B5DC);
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B5E0);
INCLUDE_RODATA("src/seg3/ui_level_intro", D_8012B5E4);
#endif

void UiLevelIntro::advance(s32 steps) {
}

void UiLevelIntro::func_8013B6AC() {
}

s32 UiLevelIntro::pressLeft() {
    return 1;
}

s32 UiLevelIntro::pressRight() {
    return 1;
}

void UiLevelIntro::vfunc73() {
}

void UiLevelIntro::vfunc72() {
}

void UiLevelIntro::vfunc71() {
}

void UiLevelIntro::vfunc74() {
}

s32 UiLevelIntro::pressDown() {
    return 1;
}

s32 UiLevelIntro::pressUp() {
    return 1;
}

// Action 0: hides the route map; the next draw marks the intro started.
void UiLevelIntro::select() {
    UiCommandRegistry* events = gUiCommandRegistry;
    events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_UNFOCUS, 0);
    RouteMap* map = gRouteMap;
    map->unk44 = 0;
    map->unk54 = 0;
    gLevelIntroStartRequest = 1;
}

void UiLevelIntro::focusOut() {
    focused = 0;
    UiCommandRegistry* events = gUiCommandRegistry;
    events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_UNFOCUS, 0);
}

// The round state, read anew at each use.
static inline GameSubContext* getSub() {
    return gGameSubContext;
}

// Gains the focus: keeps some of the round's state and shows the route map.
void UiLevelIntro::focusIn() {
    RouteMap* map = gRouteMap;
    focused = 1;
    unk1B8 = *(GameSubContext_Sub*)getSub()->pad198;
    unk194 = getSub()->unk18C;
    unk1A4 = *(UiLevelIntro_Pair*)&map->pad647[1];
    unk1A0 = *(f32*)&getSub()->unk188;
    unk1AC = getSub()->unk1A4;
    UiCommandRegistry* events = gUiCommandRegistry;
    events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_FOCUS, 0);
    map->unk44 = 1;
    map->countShownHouses();
}

INCLUDE_RODATA("src/seg3/ui_level_intro", _vt.12UiLevelIntro);

UiLevelIntro::~UiLevelIntro() {
}

UiLevelIntro::UiLevelIntro() {
    unk188 = 0;
    unk18C = 1000;
}

void UiLevelIntro::release() {
    UiElement::release();
}

void UiLevelIntro::reset() {
    UiElement::reset();
    gLevelIntroStartRequest = 0;
    RouteMap* map = gRouteMap;
    focused = 0;
    unk1A0 = 0.0f;
    unk1A4.unk0 = 0;
    unk1A4.unk4 = 0;
    unk1AC.unk0 = 0;
    unk1AC.unk4 = 0;
    unk1AC.unk8 = 0;
    started = 0;
    map->unk58 = 1;
    map->unk54 = 0;
}

s32 UiLevelIntro::isStarted() {
    return started;
}

void UiLevelIntro::releaseUp() {
}

void UiLevelIntro::releaseDown() {
}

void UiLevelIntro::releaseLeft() {
}

void UiLevelIntro::releaseRight() {
}
