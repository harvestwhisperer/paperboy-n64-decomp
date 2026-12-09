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

// The map screen's offsets (RouteMap 0x648/0x64C, words in its padding).
static inline f32 mapOffsetX(RouteMap* m) {
    return *(f32*)((u8*)m + 0x648);
}

static inline f32 mapOffsetY(RouteMap* m) {
    return *(f32*)((u8*)m + 0x64C);
}

// Counts the houses delivered to; the map's blinking stops.
static inline void countHouses(UiRoundResults* r) {
    r->houses = 0;
    for (s32 i = 0; i < gRouteMap->count; i++) {
        s32 delivered = r->map->unk70[i];
        if (delivered != 0) {
            r->houses++;
        }
    }
    r->map->unk44 = 0;
    r->map->unk48 = 0;
}

// Whether a subscriber's house (slot flag 0x40000000 of the level's record).
static inline u32 isSubscriber(LevelSlotFlags_Slot* slot) {
    return *(u32*)slot & 0x40000000;
}

// Counts the subscribers' houses hit.
static inline void countHits(UiRoundResults* r) {
    s32 i;
    r->hits = 0;
    LevelSlotFlags_Slot* slot = r->stats->slots.slots;
    for (i = 0; i < gRouteMap->count; i++) {
        if (isSubscriber(slot) && (u32)r->map->unk480[i] < 2) {
            r->hits++;
        }
        slot++;
    }
}

// Counts the subscribers' houses and plays the result sound (0x101 with a delivery streak,
// else 0x102).
static inline void countSubscribers(UiRoundResults* r) {
    r->subscribers = 0;
    LevelSlotFlags_Slot* slot = r->stats->slots.slots;
    for (s32 i = 0; i < gRouteMap->count; i++) {
        if (isSubscriber(slot)) {
            r->subscribers++;
        }
        slot++;
    }
    r->unk1C0 = 1;
    if ((s8)r->sub->unkF4 > 0) {
        r->playSound(0x101);
    } else {
        r->playSound(0x102);
    }
}

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BBB0);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BBB8);

#ifdef NON_MATCHING
// differs: draft: the projection loop differs (0x1EC vs 0x1FC); the sub-context copy at 0x198 is not made
// Draws the "PAPR" marker on each subscriber's house that was hit, projected from the route map
// through the game camera into the map screen's frame.
void UiRoundResults::drawSubscriberHits(s32 arg) {
    Vec3f axis = { 0.0f, 0.0f, 1.0f };
    Vec3f screen;
    s32 i;
    f32 offsetX = mapOffsetX(map);
    f32 offsetY = mapOffsetY(map);
    N64Camera* camera = gCameraRig->unk8;
    f32 angle = *(f32*)&sub->unk188;
    u32 n = gRouteMap->count;
    LevelSlotFlags_Slot* slot = stats->slots.slots;

    gTextRenderer->scale = 3.0f;
    for (i = 0; i < (s32)n; i++, slot++) {
        if (isSubscriber(slot) && (u32)map->unk480[i] < 2) {
            f32 pos[3];
            pos[0] = map->houses[i].x + offsetX;
            pos[1] = map->houses[i].y + offsetY;
            pos[2] = map->houses[i].z;
            camera->worldToScreen(pos, &screen.x);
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
#else
INCLUDE_ASM("src/seg3/ui_round_results", drawSubscriberHits__14UiRoundResultsl);
#endif

// `ratings` is copied from the compiler's table of its strings (sRatingTexts: D_8012BBD0, D_8012BBDC,
// D_8012BBE4, D_8012BBF0, D_8012BBF8).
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

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BC60);

#ifdef NON_MATCHING
// differs: draft: the subscriber test loop differs; gSecretCodes is a local static of this function in the ROM (its strings follow drawRating)
// On hard, for a route level whose subscribers were all hit or a kind-7 level finished, draws
// "SECRET CODE: %s" with the level's code (gSecretCodes).
void UiRoundResults::drawSecretCode() {
    char text[0x40];
    TextRenderer* tr = gTextRenderer;
    u32 index = sub->levelIndex;
    LevelInfo* level = gLevelTable->levels[index];
    s32 earned = TRUE;

    if (level->kind == 0) {
        LevelSlotFlags_Slot* slot = stats->slots.slots;
        for (s32 i = 0; i < (s32)gRouteMap->count; i++, slot++) {
            if (isSubscriber(slot) && map->unk480[i] != 2) {
                earned = FALSE;
                break;
            }
        }
    } else if (level->kind == 7 && gGameSettings->unk20[(u8)index] == 0) {
        earned = FALSE;
    }
    if (earned && gGameSettings->difficulty == 2 && (level->kind == 0 || level->kind == 7)) {
        f32 y;
        tr->unk14 = 5;
        tr->unkC = 1;
        tr->scale = 1.2f;
        sprintf(text, "SECRET CODE: %s", gSecretCodes[index]);
        if (level->kind == 0) {
            y = 2.1f;
        } else if (level->kind == 7) {
            y = -6.5f;
        } else {
            return;
        }
        tr->drawShadowed(text, this, 0.0f, y, 3.0f);
    }
}
#else
INCLUDE_ASM("src/seg3/ui_round_results", drawSecretCode__14UiRoundResults);
#endif

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BD04);

#ifdef NON_MATCHING
// differs: draft: register allocation and scheduling differ throughout (0x3E4 vs 0x400)
// Step 4: "NEW LEVEL!" with what opened (a neighbourhood, or the boss levels 11, 18 and 27,
// blinking), the points that earned it ("You've earned %d", the "MBOX" model), and "You collected
// all 3 coins" / "New Bonus Level Open" when the level's coins opened a bonus level.
void UiRoundResults::drawUnlocks() {
    char text[0x40];
    s8 next = gNextLevelIndex;
    if (next == -1) {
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
        LevelInfo* level = gLevelTable->levels[next];
        tr->unk14 = 1;
        tr->drawShadowed("You've earned ", this, -2.0f, 4.0f, 1.5f);
        tr->unk14 = 3;
        sprintf(text, "%d", sub->unk94 - level->startSubscribers);
        tr->drawShadowed(text, this, 7.0f, 4.0f, 1.5f);
        GameObject* box = names->find("MBOX");
        Vec3f pos = { 10.0f, 4.0f, 0.0f };
        box->moveTo(&pos, 1);
        box->appear();
        box->render();
        box->disappear();
        const char* second;
        if (next != 11 && next != 18 && next != 27) {
            tr->unk14 = 5;
            tr->scale = 1.2f;
            tr->drawShadowed("New", this, 0.0f, -1.0f, 1.5f);
            second = "neighborhood open";
        } else {
            tr->scale = 2.0f;
            s32 colour = 5;
            if (unk190 % 500 >= 250) {
                colour = 1;
            }
            tr->unk14 = colour;
            tr->drawShadowed("New Boss", this, 0.0f, -0.5f, 1.5f);
            second = "Level Open";
        }
        tr->drawShadowed(second, this, 0.0f, -2.5f, 1.5f);
        y = -5.5f;
    }
    s32 coins = FALSE;
    if ((s8)sub->countLevelFlags((u8)sub->levelIndex) >= 3) {
        coins = *(u8*)&sub->pad15C < (s8)sub->countLevelFlags((u8)sub->levelIndex);
    }
    if (coins) {
        tr->unkC = 1;
        tr->unk14 = 3;
        tr->scale = 1.1f;
        tr->drawShadowed("You collected all 3 coins", this, 0.0f, y, 1.5f);
        tr->drawShadowed("New Bonus Level Open", this, 0.0f, y - 1.5f, 1.5f);
    }
}
#else
INCLUDE_ASM("src/seg3/ui_round_results", drawUnlocks__14UiRoundResults);
#endif

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BD2C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BD38);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BD3C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BD50);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BD5C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BD68);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BD84);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BD9C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BDA0);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BDA4);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BDA8);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BDAC);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BDB0);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BDB4);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BDB8);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BDBC);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BDC0);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BDC4);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BDC8);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BDCC);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BDD0);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BDD4);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BDD8);

#ifdef NON_MATCHING
// differs: draft: 0x128 vs 0x130
// A finished timed level: "You finished with %d" "second(s) remaining".
void UiRoundResults::drawTimeRemaining() {
    char text[0x80];
    TextRenderer* tr = gTextRenderer;
    tr->scale = 1.2f;
    tr->unkC = 1;
    tr->unk14 = 1;
    s32 left = gGameSubContext->unkF8;
    if (gGameSettings->unk20[(u8)gGameSubContext->levelIndex] != 0) {
        GameObject* at = names->find("DUMY");
        sprintf(text, "You finished with %d", left);
        tr->drawShadowed(text, at, 0.0f, 4.0f, 1.5f);
        if (left == 1) {
            sprintf(text, "second remaining");
        } else {
            sprintf(text, "seconds remaining");
        }
        tr->drawShadowed(text, at, 0.0f, 2.5f, 1.5f);
    }
}
#else
INCLUDE_ASM("src/seg3/ui_round_results", drawTimeRemaining__14UiRoundResults);
#endif

#ifdef NON_MATCHING
// differs: draft: the name switch and the second line differ (0x1AC vs 0x1C4)
// The things collected on the levels 6, 10 and 15 (fireflies, brains, frogs): "You got all of the %s" or "You got %d of %d".
void UiRoundResults::drawCollected() {
    char text[0x80];
    char what[0x80];
    TextRenderer* tr = gTextRenderer;
    tr->scale = 1.2f;
    tr->unkC = 1;
    tr->unk14 = 1;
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
    s32 got = total - stats->unk2C;
    f32 y = 4.0f - 1.5f;
    if (got == total) {
        sprintf(text, "You got all of");
        tr->drawShadowed(text, at, 0.0f, 4.0f, 1.5f);
        sprintf(text, "the %s", what);
    } else {
        sprintf(text, "You got %d of %d", got, total);
        tr->drawShadowed(text, at, 0.0f, 4.0f, 1.5f);
        sprintf(text, "%s", what);
    }
    tr->drawShadowed(text, at, 0.0f, y, 1.5f);
}
#else
INCLUDE_ASM("src/seg3/ui_round_results", drawCollected__14UiRoundResults);
#endif

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BE78);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BE7C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BE80);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BE84);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BE88);

#ifdef NON_MATCHING
// differs: draft: the name switch and the second line differ (0x1AC vs 0x1E8)
// The targets of the levels 17, 22 and 26 (animals, zombies, aliens): "You hit all of the %s" or "You hit %d of %d".
void UiRoundResults::drawHitTally() {
    char text[0x80];
    char what[0x80];
    TextRenderer* tr = gTextRenderer;
    tr->scale = 1.2f;
    tr->unkC = 1;
    tr->unk14 = 1;
    GameObject* at = names->find("DUMY");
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
    s32 total = stats->unk30;
    s32 got = total - stats->unk2C;
    f32 y = 4.0f - 1.5f;
    if (got == total) {
        sprintf(text, "You hit all");
        tr->drawShadowed(text, at, 0.0f, 4.0f, 1.5f);
        sprintf(text, "of the %s", what);
    } else {
        sprintf(text, "You hit %d of %d", got, total);
        tr->drawShadowed(text, at, 0.0f, 4.0f, 1.5f);
        sprintf(text, "%s", what);
    }
    tr->drawShadowed(text, at, 0.0f, y, 1.5f);
}
#else
INCLUDE_ASM("src/seg3/ui_round_results", drawHitTally__14UiRoundResults);
#endif

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BEE0);

#ifdef NON_MATCHING
// differs: draft: the ends of the arms share one call in the ROM; register allocation (0x5E4 vs 0x5EC)
// The boss levels (11, 18, 27): won (blinking, the lines pulsing in size) or lost.
void UiRoundResults::drawBossOutcome() {
    GameSettings* settings = gGameSettings;
    TextRenderer* tr = gTextRenderer;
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
            tr->drawShadowed("You ROCK!!!", this, 1.0f, -2.75f, 1.5f);
        } else {
            tr->drawShadowed("The aliens won.", this, 1.0f, 3.25f, 1.5f);
            tr->drawShadowed("The earth is", this, 1.0f, 1.25f, 1.5f);
            tr->drawShadowed("Destroyed.", this, 1.0f, -0.75f, 1.5f);
            tr->drawShadowed("Try Again.", this, 1.0f, -4.75f, 1.5f);
        }
        break;
    }
}
#else
INCLUDE_ASM("src/seg3/ui_round_results", drawBossOutcome__14UiRoundResults);
#endif

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BF8C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BF98);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BFA8);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BFB4);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BFC0);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BFD4);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BFE4);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BFF4);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C000);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C010);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C020);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C02C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C038);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C03C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C040);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C044);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C048);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C04C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C050);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C054);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C058);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C05C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C060);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C064);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C068);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C06C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C070);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C074);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C078);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C07C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C080);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C084);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C088);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C08C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C090);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C094);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C098);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C09C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C0A0);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C0A4);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C0A8);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C0AC);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C0B0);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C0B4);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C0B8);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C0BC);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C0C0);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C0C4);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C0C8);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C0CC);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C0D0);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C0D4);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C0D8);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C0DC);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C0E4);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C0EC);

INCLUDE_RODATA("src/seg3/ui_round_results", sMedalNames);

#ifdef NON_MATCHING
// differs: draft: 0x4A8 vs 0x4B0, registers differ throughout
// The level's medal ("Almost there," / "Not bad!" / "Good Job!" / "Congratulations", "%s
// medal"), "+%d" with the "MBOX" model for a better medal than before, or what was had already.
void UiRoundResults::drawMedalResult() {
    const char* medals[4] = { "No", "Bronze", "Silver", "Gold" };
    char text[0x80];
    TextRenderer* tr = gTextRenderer;
    tr->scale = 1.2f;
    tr->unkC = 1;
    tr->unk14 = 1;
    u8 medal = stats->unk0;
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
    f32 y = -0.5f - 1.5f;
    tr->drawShadowed(text, at, 0.0f, -0.5f, 1.5f);
    if (medal == 0) {
        tr->unk14 = 1;
        sprintf(text, "you didn't get a medal,");
        tr->drawShadowed(text, at, 0.0f, y, 1.5f);
        y -= 1.5f;
        sprintf(text, "Better luck next time");
    } else {
        sprintf(text, "%s medal", medals[medal]);
        y -= 0.5f;
        tr->scale = 1.5f;
    }
    tr->drawShadowed(text, at, 0.0f, y, 1.5f);
    tr->unk14 = 1;
    RoundSummary* last = &gGameSettings->unk90;
    y -= 2.5f;
    if (medal != 0 && last->unk3 < medal) {
        sprintf(text, "+%d", medal);
        tr->scale = 2.5f;
        tr->drawShadowed(text, at, -1.0f, y, 1.5f);
        GameObject* box = names->find("MBOX");
        Vec3f pos = { 3.0f, -5.5f, 0.0f };
        box->moveTo(&pos, 1);
        f32 scale = box->getScale();
        box->setScale(1.5f);
        box->appear();
        y -= 1.5f;
        box->render();
        box->disappear();
        box->setScale(scale);
    }
    if (!(last->unk3 < medal)) {
        const char* again;
        switch (last->unk3) {
        case 1:
            tr->unk14 = 6;
            tr->scale = 1.0f;
            sprintf(text, "You already had a bronze medal");
            tr->drawShadowed(text, at, 0.5f, y, 1.5f);
            again = "Try again for gold";
            tr->unk14 = 5;
            break;
        case 2:
            tr->unk14 = 1;
            tr->scale = 1.0f;
            sprintf(text, "You already had a silver medal");
            tr->drawShadowed(text, at, 0.5f, y, 1.5f);
            again = "Try again for gold";
            tr->unk14 = 5;
            break;
        case 3:
            tr->unk14 = 5;
            tr->scale = 1.0f;
            sprintf(text, "You already had a gold medal");
            tr->drawShadowed(text, at, 0.5f, y, 1.5f);
            again = "play again for fun";
            break;
        default:
            return;
        }
        sprintf(text, again);
        tr->drawShadowed(text, at, 0.0f, y - 1.5f, 1.5f);
    }
}
#else
INCLUDE_ASM("src/seg3/ui_round_results", drawMedalResult__14UiRoundResults);
#endif

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C178);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C184);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C1A4);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C1B8);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C1D8);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C1F8);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C20C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C210);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C214);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C218);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C21C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C220);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C224);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C228);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C22C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C230);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C234);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C238);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C23C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C244);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C24C);

#ifdef NON_MATCHING
// differs: the medal switch and the kind switch lay out differently
// The results of a level of kind `kind` (1 points, 2 collected, 3 time left, 4 targets hit, 7 a
// boss) with the medal model ("SBBE"/"SBSR"/"SBGD" for the record's medal) and "BONUS"/"FINAL".
void UiRoundResults::drawLevelResults(s32 kind) {
    char text[0x80];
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
    case 1: {
        TextRenderer* tr = gTextRenderer;
        tr->scale = 1.2f;
        tr->unkC = 1;
        tr->unk14 = 1;
        s32 points = stats->unk2C;
        GameObject* at = names->find("DUMY");
        sprintf(text, "You got %d points", points);
        tr->drawShadowed(text, at, 0.0f, 4.0f, 1.5f);
        drawMedalResult();
        break;
    }
    case 7:
        drawBossOutcome();
        break;
    }
    dev->enableZBuffer();
    TextRenderer* tr = gTextRenderer;
    tr->unk14 = 5;
    tr->unkC = 1;
    tr->scale = 2.0f;
    if (kind != 7) {
        tr->drawShadowed("BONUS", names->find("DUMY"), -2.3f, 7.5f, 3.0f);
    } else {
        tr->drawShadowed("FINAL", names->find("DUMY"), -2.3f, 7.5f, 3.0f);
    }
}
#else
INCLUDE_ASM("src/seg3/ui_round_results", drawLevelResults__14UiRoundResultsl);
#endif

#ifdef NON_MATCHING
// differs: draft: the ROM inlines drawStep here (0x174 vs 0x1E0)
// Draws: a route level's map and steps, another level's results (kind 8: nothing), then the
// "A:GO" prompt (the A button's glyph for "A").
s32 UiRoundResults::render() {
    gRouteMap->unk58 = 0;
    gRouteMap->unk54 = 0;
    s32 kind = gLevelTable->levels[gGameSubContext->levelIndex]->kind;
    if (kind != 8) {
        if (kind == 0) {
            drawStep();
        } else {
            switch (gResultsStep) {
            case 3:
                drawLevelResults(kind);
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
    char go[] = "A:GO";
    tr->unk14 = 1;
    go[0] = 1;
    tr->drawShadowed(go, at, 10.0f, -9.0f, 1.5f);
    return 0;
}
#else
INCLUDE_ASM("src/seg3/ui_round_results", render__14UiRoundResults);
#endif

// Step timer: after five seconds the next step; at step 4 a new record or a bonus level plays
// sound 0x104, else step 3 again.
#ifdef NON_MATCHING
void UiRoundResults::tickStepTimer(s32 steps) {  // differs: registers: this/the flags in s1-s3 permuted; gNextLevelIndex read twice
    if (timer > 5000) {
        gResultsStep++;
        if (gResultsStep != 4) {
            timer = 0;
            return;
        }
        s8 bonus = gNextLevelIndex;
        s32 newBonus = bonus != -1;
        if (gGameSubContext->unk24[(u8)bonus] == 0) {
            newBonus = FALSE;
        }
        s32 record = FALSE;
        s32 better = FALSE;
        if ((s8)sub->countLevelFlags((u8)sub->levelIndex) >= 3) {
            better = *(u8*)&sub->pad15C < (s8)sub->countLevelFlags((u8)sub->levelIndex);
        }
        if (better) {
            record = TRUE;
        }
        if (newBonus || record) {
            playSound(0x104);
        }
        if (newBonus) {
            timer = 0;
        } else if (record) {
            timer = 0;
        } else {
            gResultsStep = 3;
            timer = 0;
        }
        return;
    }
    timer += steps;
}
#else
INCLUDE_ASM("src/seg3/ui_round_results", tickStepTimer__14UiRoundResultsl);
#endif

// Runs the step: 3 counts the houses once, then waits; 4 marks the results shown; 5 returns
// to the screen manager.
#ifdef NON_MATCHING
void UiRoundResults::runStep(s32 steps) {  // differs: a0/a1/v1 permuted in the inlined hit count
    switch ((u32)gResultsStep) {
        case 3:
            if (!counted) {
                unk1B0 = 1;
                countHouses(this);
                map->loadHouseStates(0);
                unk1B4 = 1;
                countHits(this);
                countMissedHouses();
                map->loadHouseStates(0);
                map->loadSubscriberStates();
                counted = 1;
                countSubscribers(this);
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
#else
INCLUDE_ASM("src/seg3/ui_round_results", runStep__14UiRoundResultsl);
#endif

#ifdef NON_MATCHING
// differs: draft: the ROM inlines animateMedal (0xFC vs 0x17C)
// Advances: on the title level back to the level select; on a route level the steps and the
// map; else the medal model, back to the level select after step 5. A blink flag turns every
// 500 ms.
void UiRoundResults::advance(s32 steps) {
    u32 level = gGameSubContext->levelIndex;
    if (level == 0) {
        if (gResultsStep != 0) {
            gUiManager->showLevelSelect();
        }
    } else if (gLevelTable->levels[level]->kind == 0) {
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
#else
INCLUDE_ASM("src/seg3/ui_round_results", advance__14UiRoundResultsl);
#endif

// Gains the focus: takes the round's state and the level's record, starts at step 3.
#ifdef NON_MATCHING
void UiRoundResults::focusIn() {  // differs: the globals are loaded in another order
    RouteMap* m = gRouteMap;
    GameSubContext* s = gGameSubContext;
    map = m;
    focused = 1;
    sub = s;
    events = gUiCommandRegistry;
    names = gObjectNameTable;
    stats = &s->unk98[s->levelIndex];
    m->countLostSubscribers();
    map->countNewSubscribers();
    gResultsStep = 3;
    unk18C = 1;
    unk190 = 0;
    unk194 = 0;
    unk198 = 0;
    countHouses(this);
    events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_FOCUS, 0);
    map->unk44 = 0;
}
#else
INCLUDE_ASM("src/seg3/ui_round_results", focusIn__14UiRoundResults);
#endif

// Leaves step 3 for step 4 with a new record or a bonus level (sound 0x104), else for 5.
#ifdef NON_MATCHING
void UiRoundResults::advanceStep() {  // differs: registers and the gNextLevelIndex test laid out differently
    switch (gResultsStep) {
        case 3: {
            s32 record = FALSE;
            s32 better = FALSE;
            if ((s8)sub->countLevelFlags((u8)sub->levelIndex) >= 3) {
                better = *(u8*)&sub->pad15C < (s8)sub->countLevelFlags((u8)sub->levelIndex);
            }
            if (better) {
                record = TRUE;
            }
            s32 newBonus = TRUE;
            s8 bonus = gNextLevelIndex;
            if (bonus == -1) {
                newBonus = FALSE;
                record = FALSE;
            }
            if (gGameSubContext->unk24[(u8)bonus] == 0) {
                newBonus = FALSE;
            }
            if (newBonus || record) {
                playSound(0x104);
                gResultsStep = 4;
                break;
            }
        }
        case 4:
            gResultsStep = 5;
            break;
    }
}
#else
INCLUDE_ASM("src/seg3/ui_round_results", advanceStep__14UiRoundResults);
#endif

void UiRoundResults::focusOut() {
    focused = 0;
}

INCLUDE_RODATA("src/seg3/ui_round_results", _vt.14UiRoundResults);

UiRoundResults::~UiRoundResults() {
}

UiRoundResults::UiRoundResults() {
}

void UiRoundResults::release() {
    UiElement::release();
}

#ifdef NON_MATCHING
// differs: matches; "SBBE"/"SBSR"/"SBGD" are drawLevelResults's literals (parked)
// Animates the model of the record's medal ("SBBE", "SBSR", "SBGD").
void UiRoundResults::animateMedal(s32 steps) {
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
#else
INCLUDE_ASM("src/seg3/ui_round_results", animateMedal__14UiRoundResultsl);
#endif

// Counts the houses marked but not delivered to; the map blinks them.
void UiRoundResults::countMissedHouses() {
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

#ifdef NON_MATCHING
void UiRoundResults::countMapHits() {  // differs: a0/a1/v1 permuted in the hit count
    map->loadHouseStates(0);
    unk1B4 = 1;
    countHits(this);
    countMissedHouses();
}
#else
INCLUDE_ASM("src/seg3/ui_round_results", countMapHits__14UiRoundResults);
#endif

void UiRoundResults::startHouseCount() {
    unk1B0 = 1;
    countHouses(this);
}

void UiRoundResults::updateHouseCount() {
    countHouses(this);
}

// Draws the route map.
void UiRoundResults::drawMap() {
    GolRenderDevice* dev = (GolRenderDevice*)gGameContextPtr->unk48->unk78;
    dev->disableZBuffer(0);
    map->drawScreen();
    dev->enableZBuffer();
}

#ifdef NON_MATCHING
// differs: matches; "DUMY" and "You got %d points" are literals of earlier parked functions
// "You got %d points".
void UiRoundResults::drawPoints() {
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
#else
INCLUDE_ASM("src/seg3/ui_round_results", drawPoints__14UiRoundResults);
#endif

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C520);

void UiRoundResults::func_8013EFB4() {
}

// Draws the map and the step's results.
void UiRoundResults::drawStep() {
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

void UiRoundResults::updateHitCount() {
    countHits(this);
}

void UiRoundResults::updateSubscriberCount() {
    countSubscribers(this);
}

void UiRoundResults::reset() {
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

void UiRoundResults::vfunc74() {
}

void UiRoundResults::vfunc73() {
}

void UiRoundResults::vfunc72() {
}

void UiRoundResults::vfunc71() {
}

void UiRoundResults::releaseUp() {
}

s32 UiRoundResults::pressUp() {
    return 1;
}

void UiRoundResults::releaseDown() {
}

s32 UiRoundResults::pressDown() {
    return 1;
}

void UiRoundResults::releaseLeft() {
}

void UiRoundResults::releaseRight() {
}

s32 UiRoundResults::pressLeft() {
    return 1;
}

s32 UiRoundResults::pressRight() {
    return 1;
}

void UiRoundResults::select() {
}
