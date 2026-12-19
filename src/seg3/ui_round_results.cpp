#pragma implementation "ui_round_results.h"
#include "common.h"
#include "types/ui_round_results.h"
#include "types/app.h"
#include "types/game.h"
#include "types/ui_manager.h"
#include "types/ui_command_registry.h"
#include "types/render/gol_render_device.h"
#include "src/main/game_context.h"
#include "src/seg2/object_name_table.h"
#include "src/seg2/ui_commands.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/route_map.h"
#include "src/seg3/ui_round_results.h"
#include "types/level_table.h"
#include "types/game_settings.h"
#include "types/text_renderer.h"
#include "types/camera_rig.h"
#include "types/camera/n64_camera.h"
#include "src/main/math.h"
#include "src/seg2/level_table.h"
#include "src/seg2/game_settings.h"
#include "src/seg2/text_renderer.h"
#include "src/seg2/camera_rig.h"
#include "ultra_gu.h"

// The step shown: 3 the houses, 4 the other results, 5 done.
s32 gResultsStep = 3;

// An unused "NULL" of a header's inline function.
INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BBB0);

// Whether a subscriber's house (slot flag 0x40000000 of the level's record).
static inline u32 isSubscriber(LevelSlotFlags_Slot* slot) {
    return *(u32*)slot & 0x40000000;
}

// The level the round opened, -1: none.
static inline s32 nextLevelIndex() {
    return gNextLevelIndex;
}

// The text drawer.
static inline TextRenderer* textRenderer() {
    return gTextRenderer;
}

// Whether the game is on hard.
static inline s32 isHard(GameSettings* settings) {
    return settings->difficulty == 2;
}

// Whether the round collected the level's last coins (three, more than it had before).
static inline s32 gotAllCoins(UiRoundResults* r) {
    return (s8)r->sub->countLevelFlags((u8)r->sub->levelIndex) >= 3 &&
           (s8)r->sub->countLevelFlags((u8)r->sub->levelIndex) > *(u8*)&r->sub->pad15C;
}

inline void UiRoundResults::select() {
}

inline s32 UiRoundResults::pressRight() {
    return 1;
}

inline s32 UiRoundResults::pressLeft() {
    return 1;
}

inline void UiRoundResults::releaseRight() {
}

inline void UiRoundResults::releaseLeft() {
}

inline s32 UiRoundResults::pressDown() {
    return 1;
}

inline void UiRoundResults::releaseDown() {
}

inline s32 UiRoundResults::pressUp() {
    return 1;
}

inline void UiRoundResults::releaseUp() {
}

inline void UiRoundResults::vfunc71() {
}

inline void UiRoundResults::vfunc72() {
}

inline void UiRoundResults::vfunc73() {
}

inline void UiRoundResults::vfunc74() {
}

inline void UiRoundResults::reset() {
    UiElement::reset();
    focused = 0;
    gResultsStep = 3;
    timer = 0;
    unk19C = 0;
    houses = 0;
    hits = 0;
    unk1AC = 0;
    unk1B0 = 0;
    unk1B4 = 0;
    unk1B8 = 0;
    counted = 0;
    unk1C0 = 0;
    map = NULL;
    events = NULL;
    stats = NULL;
    sub = NULL;
    names = NULL;
}

inline void UiRoundResults::updateSubscriberCount() {
    subscribers = 0;
    LevelSlotFlags_Slot* slot = stats->slots.slots;
    for (s32 i = 0; i < gRouteMap->count; i++) {
        if (isSubscriber(slot)) {
            subscribers++;
        }
        slot++;
    }
    unk1C0 = 1;
    if ((s8)sub->unkF4 > 0) {
        playSound(0x101);
    } else {
        playSound(0x102);
    }
}

inline void UiRoundResults::updateHitCount() {
    hits = 0;
    LevelSlotFlags_Slot* slots = stats->slots.slots;
    for (s32 i = 0; i < gRouteMap->count; i++) {
        if (isSubscriber(&slots[i]) && (u32)map->unk480[i] < 2) {
            hits++;
        }
    }
}

// Draws the map and the step's results.
inline void UiRoundResults::drawStep() {
    drawMap();
    switch (gResultsStep) {
        case 3:
            if (counted) {
                drawSubscriberHits(1);
                drawRating();
            }
            break;
        case 4:
            if (unk1C0) {
                map->unk48 = 0;
                map->unk44 = 0;
                drawUnlocks();
            }
            break;
    }
}

inline void UiRoundResults::func_8013EFB4() {
}

// Draws the "PAPR" marker on each subscriber's house that was hit, projected from the route map
// through the game camera into the map screen's frame.
void UiRoundResults::drawSubscriberHits(s32 arg) {
    Vec3f screen;
    Vec3f axis = { 0.0f, 0.0f, 1.0f };
    LevelRecord* record = stats;
    LevelSlotFlags_Slot* slots = record->slots.slots;
    TextRenderer* tr = gTextRenderer;
    // The map screen's offset (two floats in RouteMap's padding).
    Vec2f offset = *(Vec2f*)((u8*)map + 0x648);
    Vec3f unused = *(Vec3f*)sub->pad198; // copied, never read
    N64Camera* camera = gCameraRig->unk8;
    s32 n = gRouteMap->count;
    f32 angle = *(f32*)&sub->unk188;

    tr->scale = 3.0f;
    for (s32 i = 0; i < n; i++) {
        if (isSubscriber(&slots[i]) && (u32)map->unk480[i] < 2) {
            Vec3f pos;
            pos.x = map->houses[i].x + offset.x;
            pos.y = map->houses[i].y + offset.y;
            pos.z = map->houses[i].z;
            camera->worldToScreen(&pos.x, &screen.x);
            map->toMapFrame(&screen, &screen);
            vec3_rotate_axis_angle(&screen, &screen, &axis, angle);
            GameObject* marker = names->find("PAPR");
            marker->moveTo(&screen, 1);
            marker->appear();
            marker->render();
            marker->disappear();
        }
    }
}

// Draws the rating (all hit: "PERFECT!", else by the houses missed), "YOU GOT %d OF %d", the
// "MBOX" bonus for the houses missed, and the secret code.
void UiRoundResults::drawRating() {
    char text[0x100];
    const char* ratings[5] = { "TRY AGAIN!", "NICE!", "GOOD JOB!", "GREAT!", "PERFECT!" };
    TextRenderer* tr = gTextRenderer;
    const char* rating;

    tr->unk14 = 5;
    tr->scale = 2.0f;
    tr->unkC = 1;
    if (hits == houses) {
        rating = ratings[4];
    } else {
        s32 missed = unk198;
        if (missed < 0) {
            missed = 0;
        }
        rating = ratings[missed];
    }
    sprintf(text, rating);
    tr->drawShadowed(text, this, -2.3f, 7.5f, 3.0f);
    tr->unk14 = 3;
    sprintf(text, "YOU GOT %d OF %d", hits, houses);
    tr->scale = 1.5f;
    tr->drawShadowed(text, this, 0.0f, 4.0f, 1.5f);
    if (unk198 > 0 && gRouteMap->unk50 != 0) {
        tr->unk14 = 5;
        tr->scale = 2.0f;
        sprintf(text, "+%d", unk198);
        tr->drawShadowed(text, this, 7.0f, 8.1f, 3.0f);
        GameObject* box = names->find("MBOX");
        Vec3f pos = { 10.0f, 8.25f, 3.0f };
        f32 scale = box->getScale();
        box->setScale(1.5f);
        box->moveTo(&pos, 1);
        box->appear();
        box->render();
        box->disappear();
        box->setScale(scale);
    }
    drawSecretCode();
}

// On hard, draws "SECRET CODE: %s" with the level's code after a route level where every house
// subscribes and was delivered to (RouteMap::unk480 not 2), or a kind-7 level that was won.
void UiRoundResults::drawSecretCode() {
    static const char* sSecretCodes[28] = {
        "", "JUMBLE", "", "THUNK", "", "RANDOM", "", "SCREAM", "", "BACKWARD", "", "ALLJUMP", "SIDES", "",
        "RUSH", "", "FRONTS", "", "GOFAST", "WAKING", "", "MOON", "", "UNTIMED", "", "OBVIOUS", "", "NOBUNDLE",
    };
    char text[0x40];
    TextRenderer* tr = gTextRenderer;
    u32 index = sub->levelIndex;
    LevelRecord* record = stats;
    GameSettings* settings = gGameSettings;
    LevelInfo* level = gLevelTable->levels[index];
    s32 earned = TRUE;

    if (level->kind == 0) {
        LevelSlotFlags_Slot* slots = record->slots.slots;
        s32 n = gRouteMap->count;
        for (s32 i = 0; i < n; i++) {
            if (!isSubscriber(&slots[i]) || map->unk480[i] == 2) {
                earned = FALSE;
                break;
            }
        }
    } else if (level->kind == 7 && settings->unk20[(u8)index] == 0) {
        earned = FALSE;
    }
    if (earned && isHard(settings) && (level->kind == 0 || level->kind == 7)) {
        tr->unk14 = 5;
        tr->unkC = 1;
        tr->scale = 1.2f;
        sprintf(text, "SECRET CODE: %s", sSecretCodes[index]);
        if (level->kind == 0) {
            tr->drawShadowed(text, this, 0.0f, 2.1f, 3.0f);
        } else if (level->kind == 7) {
            tr->drawShadowed(text, this, 0.0f, -6.5f, 3.0f);
        }
    }
}

// Step 4: "NEW LEVEL!" with what opened (a neighbourhood, or the boss levels 11, 18 and 27,
// blinking), the points that earned it ("You've earned %d", the "MBOX" model), and "You collected
// all 3 coins" / "New Bonus Level Open" when the level's coins opened a bonus level.
void UiRoundResults::drawUnlocks() {
    char text[0x64];
    s8 next = nextLevelIndex();
    s32 level = next;
    if (level == -1) {
        return;
    }
    TextRenderer* tr = gTextRenderer;
    tr->unk14 = 5;
    tr->scale = 2.0f;
    tr->unkC = 1;
    tr->drawShadowed("NEW LEVEL!", names->find("DUMY"), -2.3f, 7.5f, 3.0f);
    f32 y = 4.0f;
    if (gGameSubContext->unk24[(u8)next] != 0) {
        tr->unkC = 1;
        tr->unk14 = 5;
        tr->scale = 1.4f;
        LevelInfo* info = gLevelTable->levels[level];
        tr->unk14 = 1;
        tr->drawShadowed("You've earned ", this, -2.0f, y, 1.5f);
        tr->unk14 = 3;
        sprintf(text, "%d", sub->unk94 - info->startSubscribers);
        tr->drawShadowed(text, this, 7.0f, y, 1.5f);
        GameObject* box = names->find("MBOX");
        Vec3f pos = { 10.0f, 4.0f, 0.0f };
        box->moveTo(&pos, 1);
        box->appear();
        box->render();
        box->disappear();
        if (level != 11 && level != 18 && level != 27) {
            tr->unk14 = 5;
            tr->scale = 1.2f;
            tr->drawShadowed("New", this, 0.0f, -1.0f, 1.5f);
            tr->drawShadowed("neighborhood open", this, 0.0f, -2.5f, 1.5f);
        } else {
            tr->scale = 2.0f;
            if (unk190 % 500 < 250) {
                tr->unk14 = 5;
            } else {
                tr->unk14 = 1;
            }
            tr->drawShadowed("New Boss", this, 0.0f, -0.5f, 1.5f);
            tr->drawShadowed("Level Open", this, 0.0f, -2.5f, 1.5f);
        }
        y = -5.5f;
    }
    if (gotAllCoins(this)) {
        tr->unkC = 1;
        tr->unk14 = 3;
        tr->scale = 1.1f;
        tr->drawShadowed("You collected all 3 coins", this, 0.0f, y, 1.5f);
        y -= 1.5f;
        tr->drawShadowed("New Bonus Level Open", this, 0.0f, y, 1.5f);
    }
}

// A finished timed level: "You finished with %d" "second(s) remaining".
void UiRoundResults::drawTimeRemaining() {
    char text[0x80];
    f32 y = 4.0f;
    TextRenderer* tr = gTextRenderer;
    tr->scale = 1.2f;
    tr->unkC = 1;
    tr->unk14 = 1;
    s32 left = gGameSubContext->unkF8;
    if (gGameSettings->unk20[(u8)gGameSubContext->levelIndex] != 0) {
        GameObject* at = names->find("DUMY");
        sprintf(text, "You finished with %d", left);
        tr->drawShadowed(text, at, 0.0f, y, 1.5f);
        y -= 1.5f;
        if (left == 1) {
            sprintf(text, "second remaining");
        } else {
            sprintf(text, "seconds remaining");
        }
        tr->drawShadowed(text, at, 0.0f, y, 1.5f);
    }
}

// The things collected on the levels 6, 10 and 15 (fireflies, brains, frogs): "You got all of the %s" or "You got %d of %d".
void UiRoundResults::drawCollected() {
    char text[0x80];
    char what[0x80];
    TextRenderer* tr = gTextRenderer;
    tr->scale = 1.2f;
    tr->unkC = 1;
    tr->unk14 = 1;
    f32 y = 4.0f;
    GameObject* at = names->find("DUMY");
    switch (gGameSubContext->levelIndex) {
    case 6:
        sprintf(what, "FIREFLIES");
        break;
    case 10:
        sprintf(what, "BRAINS");
        break;
    case 15:
        sprintf(what, "FROGS");
        break;
    }
    s32 total = stats->unk30;
    s32 goal = total;
    s32 got = total - stats->unk2C;
    if (got == total) {
        sprintf(text, "You got all of");
        tr->drawShadowed(text, at, 0.0f, y, 1.5f);
        y -= 1.5f;
        sprintf(text, "the %s", what);
        tr->drawShadowed(text, at, 0.0f, y, 1.5f);
    } else {
        sprintf(text, "You got %d of %d", got, goal);
        tr->drawShadowed(text, at, 0.0f, y, 1.5f);
        y -= 1.5f;
        sprintf(text, "%s", what);
        tr->drawShadowed(text, at, 0.0f, y, 1.5f);
    }
}

// The targets of the levels 17, 22 and 26 (animals, zombies, aliens): "You hit all of the %s" or "You hit %d of %d".
void UiRoundResults::drawHitTally() {
    char text[0x80];
    char what[0x80];
    f32 y = 4.0f;
    TextRenderer* tr = gTextRenderer;
    tr->scale = 1.2f;
    tr->unkC = 1;
    tr->unk14 = 1;
    switch (gGameSubContext->levelIndex) {
    case 17:
        sprintf(what, "ANIMALS");
        break;
    case 22:
        sprintf(what, "ZOMBIES");
        break;
    case 26:
        sprintf(what, "ALIENS");
        break;
    }
    s32 left = stats->unk2C;
    s32 total = stats->unk30;
    s32 goal = total;
    GameObject* at = names->find("DUMY");
    s32 got = total - left;
    if (got == total) {
        sprintf(text, "You hit all", what);
        tr->drawShadowed(text, at, 0.0f, y, 1.5f);
        y -= 1.5f;
        sprintf(text, "of the %s", what);
        tr->drawShadowed(text, at, 0.0f, y, 1.5f);
    } else {
        sprintf(text, "You hit %d of %d", got, goal);
        tr->drawShadowed(text, at, 0.0f, y, 1.5f);
        y -= 1.5f;
        sprintf(text, "%s", what);
        tr->drawShadowed(text, at, 0.0f, y, 1.5f);
    }
}

// "You got %d points".
inline void UiRoundResults::drawPoints() {
    char text[0x80];
    TextRenderer* tr = gTextRenderer;
    tr->scale = 1.2f;
    tr->unkC = 1;
    tr->unk14 = 1;
    s32 points = stats->unk2C;
    GameObject* at = names->find("DUMY");
    sprintf(text, "You got %d points", points);
    tr->drawShadowed(text, at, 0.0f, 4.0f, 1.5f);
}

// Draws the route map.
inline void UiRoundResults::drawMap() {
    GolRenderDevice* dev = (GolRenderDevice*)gGameContextPtr->unk48->unk78;
    dev->disableZBuffer(0);
    map->drawScreen();
    dev->enableZBuffer();
}

inline void UiRoundResults::updateHouseCount() {
    houses = 0;
    for (s32 i = 0; i < gRouteMap->count; i++) {
        s32 delivered = map->unk70[i];
        if (delivered != 0) {
            houses++;
        }
    }
    map->unk44 = 0;
    map->unk48 = 0;
}

inline void UiRoundResults::startHouseCount() {
    unk1B0 = 1;
    updateHouseCount();
}

inline void UiRoundResults::countMapHits() {
    map->loadHouseStates(0);
    unk1B4 = 1;
    updateHitCount();
    countMissedHouses();
}

// Counts the houses marked but not delivered to; the map blinks them.
inline void UiRoundResults::countMissedHouses() {
    RouteMap* m = map;
    unk198 = 0;
    u32 n = m->count;
    for (u32 i = 0; i < n; i++) {
        if (m->unkE8[i] != 0 && m->unk70[i] == 0) {
            unk198++;
        }
    }
    if (unk198 != 0) {
        map->unk48 = 1;
    }
}

// The boss levels (11, 18, 27): won (blinking, the lines pulsing in size) or lost.
void UiRoundResults::drawBossOutcome() {
    TextRenderer* tr = gTextRenderer;
    GameSettings* settings = gGameSettings;
    u8 level = sub->levelIndex;
    u32 won = settings->unk20[level];
    tr->unk14 = 1;
    tr->scale = 1.4f;
    tr->unkC = 1;
    s32 frame = gGameContextPtr->unk48->unk8C;
    f32 pulse0 = __cosf(frame * 0.1f) * 0.4f + 1.1f;
    f32 pulse1 = __cosf((frame + 1) * 0.1f) * 0.4f + 1.1f;
    f32 pulse2 = __cosf((frame + 2) * 0.1f) * 0.4f + 1.1f;
    f32 pulse3 = __cosf((frame + 3) * 0.1f) * 0.4f + 1.1f;
    switch (level) {
    case 11:
        if (won) {
            tr->unk14 = (frame & 0x10) ? 5 : 1;
            tr->scale = pulse0;
            tr->drawShadowed("Congratulations!", this, 1.0f, 3.25f, 1.5f);
            tr->scale = pulse1;
            tr->drawShadowed("You Beat the monster!", this, 1.0f, 1.25f, 1.5f);
            tr->scale = 1.4f;
            if (settings->difficulty == 0) {
                tr->unk14 = 1;
                tr->drawShadowed("You Win! Now Play", this, 1.0f, -1.25f, 1.5f);
                tr->drawShadowed("Medium or Hard For", this, 1.0f, -3.25f, 1.5f);
                tr->drawShadowed("more exciting levels!", this, 1.0f, -5.25f, 1.5f);
            }
        } else {
            tr->drawShadowed("You have not yet", this, 1.0f, 3.25f, 1.5f);
            tr->drawShadowed("mastered this level.", this, 1.0f, 1.25f, 1.5f);
            tr->drawShadowed("Try Again", this, 1.0f, -1.25f, 1.5f);
        }
        break;
    case 18:
        if (won) {
            tr->unk14 = (frame & 0x10) ? 5 : 1;
            tr->scale = pulse0 + 0.3f;
            tr->drawShadowed("Great Going!", this, 1.0f, 3.25f, 1.5f);
            tr->scale = pulse1 + 0.3f;
            tr->drawShadowed("You Chumped", this, 1.0f, 1.25f, 1.5f);
            tr->scale = pulse1 + 0.3f;
            tr->drawShadowed("the Chimp!", this, 1.0f, -0.75f, 1.5f);
        } else {
            tr->drawShadowed("Nice try, champ!", this, 1.0f, 1.25f, 1.5f);
            tr->drawShadowed("Try Again", this, 1.0f, -1.25f, 1.5f);
        }
        break;
    case 27:
        tr->scale = 1.5f;
        if (won) {
            tr->unk14 = (frame & 0x10) ? 5 : 1;
            tr->scale = pulse0 + 0.4f;
            tr->drawShadowed("Great Going!", this, 1.0f, 3.25f, 1.5f);
            tr->scale = pulse1 + 0.4f;
            tr->drawShadowed("You Beat the", this, 1.0f, 1.25f, 1.5f);
            tr->scale = pulse2 + 0.4f;
            tr->drawShadowed("Big Bad Boss!", this, 1.0f, -0.75f, 1.5f);
            tr->scale = pulse3 + 1.0f;
            tr->drawShadowed("You ROCK!!!", this, 1.0f, -4.75f, 1.5f);
        } else {
            tr->drawShadowed("The aliens won.", this, 1.0f, 3.25f, 1.5f);
            tr->drawShadowed("The earth is", this, 1.0f, 1.25f, 1.5f);
            tr->drawShadowed("Destroyed.", this, 1.0f, -0.75f, 1.5f);
            tr->drawShadowed("Try Again.", this, 1.0f, -2.75f, 1.5f);
        }
        break;
    }
}

// The level's medal ("Almost there," / "Not bad!" / "Good Job!" / "Congratulations", "%s
// medal"), "+%d" with the "MBOX" model for a better medal than before, or what was had already.
void UiRoundResults::drawMedalResult() {
    f32 y = -0.5f;
    TextRenderer* tr = gTextRenderer;
    tr->scale = 1.2f;
    tr->unkC = 1;
    tr->unk14 = 1;
    const char* medals[4] = { "No", "Bronze", "Silver", "Gold" };
    char text[0x80];
    u32 medal = *(u32*)&stats->unk0;
    sprintf(text, medals[medal]);
    switch (medal) {
    case 0:
        tr->unk14 = 2;
        sprintf(text, "Almost there,");
        break;
    case 1:
        tr->unk14 = 6;
        sprintf(text, "Not bad!");
        break;
    case 2:
        tr->unk14 = 1;
        sprintf(text, "Good Job!");
        break;
    case 3:
        tr->unk14 = 5;
        sprintf(text, "Congratulations");
        break;
    }
    GameObject* at = names->find("DUMY");
    tr->drawShadowed(text, at, 0.0f, y, 1.5f);
    y -= 1.5f;
    if (medal == 0) {
        tr->unk14 = 1;
        sprintf(text, "you didn't get a medal,");
        tr->drawShadowed(text, at, 0.0f, y, 1.5f);
        y -= 1.5f;
        sprintf(text, "Better luck next time");
        tr->drawShadowed(text, at, 0.0f, y, 1.5f);
    } else {
        sprintf(text, "%s medal", medals[medal]);
        y -= 0.5f;
        tr->scale = 1.5f;
        tr->drawShadowed(text, at, 0.0f, y, 1.5f);
    }
    tr->unk14 = 1;
    RoundSummary* last = &gGameSettings->unk90;
    y -= 2.5f;
    if ((u8)medal != 0 && last->unk3 < medal) {
        sprintf(text, "+%d", (u8)medal);
        tr->scale = 2.5f;
        tr->drawShadowed(text, at, -1.0f, y, 1.5f);
        GameObject* box = names->find("MBOX");
        Vec3f pos = { 3.0f, -5.5f, 0.0f };
        box->moveTo(&pos, 1);
        f32 scale = box->getScale();
        box->setScale(1.5f);
        box->appear();
        box->render();
        box->disappear();
        box->setScale(scale);
        y -= 1.5f;
    }
    u32 best = last->unk3;
    if (best >= medal) {
        u8 had = last->unk3;
        if (had >= medal) {
            if (had == 1) {
                tr->unk14 = 6;
                tr->scale = 1.0f;
                sprintf(text, "You already had a bronze medal");
                tr->drawShadowed(text, at, 0.5f, y, 1.5f);
                y -= 1.5f;
                tr->unk14 = 5;
                sprintf(text, "Try again for gold");
                tr->drawShadowed(text, at, 0.0f, y, 1.5f);
            } else if (had == 2) {
                tr->unk14 = 1;
                tr->scale = 1.0f;
                sprintf(text, "You already had a silver medal");
                tr->drawShadowed(text, at, 0.5f, y, 1.5f);
                y -= 1.5f;
                tr->unk14 = 5;
                sprintf(text, "Try again for gold");
                tr->drawShadowed(text, at, 0.0f, y, 1.5f);
            } else if (had == 3) {
                tr->unk14 = 5;
                tr->scale = 1.0f;
                sprintf(text, "You already had a gold medal");
                tr->drawShadowed(text, at, 0.5f, y, 1.5f);
                y -= 1.5f;
                sprintf(text, "play again for fun");
                tr->drawShadowed(text, at, 0.0f, y, 1.5f);
            }
        }
    }
}

// Animates the model of the record's medal ("SBBE", "SBSR", "SBGD").
inline void UiRoundResults::animateMedal(s32 steps) {
    GameObject* model = NULL;
    switch ((u8)stats->unk0) {
    case 1:
        model = names->find("SBBE");
        break;
    case 2:
        model = names->find("SBSR");
        break;
    case 3:
        model = names->find("SBGD");
        break;
    }
    if (model != NULL) {
        model->advance(steps);
    }
}

// The results of a level of kind `kind` (1 points, 2 collected, 3 time left, 4 targets hit, 7 a
// boss) with the medal model ("SBBE"/"SBSR"/"SBGD" for the record's medal) and "BONUS"/"FINAL".
void UiRoundResults::drawLevelResults(s32 kind) {
    GameObject* model = NULL;
    switch ((u8)stats->unk0) {
    case 1:
        model = names->find("SBBE");
        break;
    case 2:
        model = names->find("SBSR");
        break;
    case 3:
        model = names->find("SBGD");
        break;
    }
    if (model != NULL) {
        model->setScale(2.5f);
        model->appear();
        model->render();
        model->disappear();
    }
    GolRenderDevice* dev = (GolRenderDevice*)gGameContextPtr->unk48->unk78;
    dev->disableZBuffer(0);
    switch (kind) {
    case 3:
        drawTimeRemaining();
        drawMedalResult();
        break;
    case 2:
        drawCollected();
        drawMedalResult();
        break;
    case 4:
        drawHitTally();
        drawMedalResult();
        break;
    case 1:
        drawPoints();
        drawMedalResult();
        break;
    case 7:
        drawBossOutcome();
        break;
    }
    dev->enableZBuffer();
    TextRenderer* tr = textRenderer();
    tr->unk14 = 5;
    tr->unkC = 1;
    tr->scale = 2.0f;
    if (kind != 7) {
        tr->drawShadowed("BONUS", names->find("DUMY"), -2.3f, 7.5f, 3.0f);
    } else {
        tr->drawShadowed("FINAL", names->find("DUMY"), -2.3f, 7.5f, 3.0f);
    }
}

// Draws: a route level's map and steps, another level's results (kind 8: nothing), then the
// "A:GO" prompt (the A button's glyph for "A").
s32 UiRoundResults::render() {
    u32 index = gGameSubContext->levelIndex;
    LevelInfo* level = gLevelTable->levels[index];
    gRouteMap->unk58 = 0;
    gRouteMap->unk54 = 0;
    if (level->kind != 8) {
        if (level->kind == 0) {
            drawStep();
        } else {
            switch (gResultsStep) {
            case 3:
                drawLevelResults(level->kind);
                drawSecretCode();
                break;
            case 4:
                drawUnlocks();
                break;
            }
        }
    }
    TextRenderer* tr = gTextRenderer;
    GameObject* at = gObjectNameTable->find("DUMY");
    Vec3f origin;
    memset(&origin, 0, sizeof(origin));
    at->moveTo(&origin, 1);
    tr->scale = 1.7f;
    tr->unk14 = 1;
    char go[] = "A:GO";
    go[0] = 1;
    tr->drawShadowed(go, at, 10.0f, -9.0f, 1.5f);
    return 0;
}

// Step timer: after five seconds the next step; at step 4 a new record or a bonus level plays
// sound 0x104, else step 3 again.
void UiRoundResults::tickStepTimer(s32 steps) {
    if (timer > 5000) {
        gResultsStep++;
        if (gResultsStep == 4) {
            s32 next = gNextLevelIndex;
            s32 newBonus = next != -1;
            if (gGameSubContext->unk24[(u8)next] == 0) {
                newBonus = FALSE;
            }
            s32 record = FALSE;
            if (gotAllCoins(this)) {
                record = TRUE;
            }
            if (newBonus || record) {
                playSound(0x104);
            }
            if (!newBonus && !record) {
                gResultsStep = 3;
            }
        }
        timer = 0;
    } else {
        timer += steps;
    }
}

// Runs the step: 3 counts the houses once, then waits; 4 marks the results shown; 5 returns
// to the screen manager.
void UiRoundResults::runStep(s32 steps) {
    switch ((u32)gResultsStep) {
        case 3:
            if (!counted) {
                startHouseCount();
                countMapHits();
                map->loadHouseStates(0);
                map->loadSubscriberStates();
                counted = 1;
                updateSubscriberCount();
            } else {
                tickStepTimer(steps);
            }
            break;
        case 4:
            if (!unk1C0) {
                unk1C0 = 1;
            }
            break;
        case 5:
            gUiManager->showLevelSelect();
            break;
    }
}

// Advances: on the title level back to the level select; on a route level the steps and the
// map; else the medal model, back to the level select after step 5. A blink flag turns every
// 500 ms.
void UiRoundResults::advance(s32 steps) {
    u32 index = gGameSubContext->levelIndex;
    LevelInfo* level = gLevelTable->levels[index];
    if (index == 0) {
        if (gResultsStep != 0) {
            gUiManager->showLevelSelect();
        }
    } else if (level->kind == 0) {
        runStep(steps);
        gRouteMap->update(steps);
    } else {
        if ((u32)gResultsStep >= 5) {
            gUiManager->showLevelSelect();
        }
        animateMedal(steps);
    }
    if (unk190 > 500) {
        unk190 = 0;
        unk18C = unk18C == 0;
    } else {
        unk190 += steps;
    }
}

// Gains the focus: takes the round's state and the level's record, starts at step 3.
void UiRoundResults::focusIn() {
    focused = 1;
    map = gRouteMap;
    events = gUiCommandRegistry;
    sub = gGameSubContext;
    stats = &sub->unk98[sub->levelIndex];
    names = gObjectNameTable;
    map->countLostSubscribers();
    map->countNewSubscribers();
    gResultsStep = 3;
    unk18C = 1;
    unk190 = 0;
    unk194 = 0;
    unk198 = 0;
    updateHouseCount();
    events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_FOCUS, 0);
    map->unk44 = 0;
}

// Leaves step 3 for step 4 with a new record or a bonus level (sound 0x104), else for 5.
void UiRoundResults::advanceStep() {
    switch (gResultsStep) {
        case 3: {
            s32 record = FALSE;
            if (gotAllCoins(this)) {
                record = TRUE;
            }
            s32 newBonus = TRUE;
            s32 next = gNextLevelIndex;
            s8 index = next;
            if (next == -1) {
                newBonus = FALSE;
                record = FALSE;
            }
            if (gGameSubContext->unk24[(u8)index] == 0) {
                newBonus = FALSE;
            }
            if (!newBonus && !record) {
                gResultsStep = 5;
                break;
            }
            playSound(0x104);
            gResultsStep = 4;
            break;
        }
        case 4:
            gResultsStep = 5;
            break;
    }
}

void UiRoundResults::focusOut() {
    focused = 0;
}

inline void UiRoundResults::release() {
    UiElement::release();
}

inline UiRoundResults::UiRoundResults() {
}

inline UiRoundResults::~UiRoundResults() {
}
