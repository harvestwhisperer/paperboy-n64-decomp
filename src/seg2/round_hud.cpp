#include "common.h"
#include "types/game.h"
#include "types/ui_manager.h"
#include "types/ui_element.h"
#include "types/level_table.h"
#include "types/object_name_table.h"
#include "types/input_router.h"
#include "types/round_hud.h"
#include "types/screen_table.h"
#include "types/route.h"
#include "types/world_object_factory.h"
#include "types/track_obj.h"
#include "types/ui_round_results.h"
#include "types/ui_scroll_list.h"
#include "types/ui_level_intro.h"
#include "types/ui_title_screen.h"
#include "src/main/game_context.h"
#include "src/seg2/object_name_table.h"
#include "src/seg2/level_table.h"
#include "src/seg2/game_settings.h"
#include "src/seg2/input_router.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/round_hud.h"
#include "src/seg2/route_map.h"
#include "src/seg2/screen_table.h"
#include "src/seg2/object_desc.h"
#include "src/seg2/player.h"
#include "src/seg3/ui_scroll_list.h"
#include "types/menu_name_entry.h"
#include "types/menu_text_scroller.h"
#include "types/world_object_factory.h"
#include "types/object_record.h"
#include "types/odb_file.h"
#include "types/sound_menu_slider.h"
#include "types/ui_vertical_slider.h"
#include "types/level_sign.h"
#include "types/ui_model_item.h"
#include "types/ui_option_item.h"
#include "types/unk_800B5968.h"
#include "types/controller_pak_menu.h"
#include "types/ui_caption.h"
#include "types/ui_command_item.h"
#include "types/camera_rig.h"
#include "types/world_object.h"
#include "types/app.h"
#include "types/camera/n64_camera.h"
#include "types/gol_transform_base.h"
#include "types/n64_material_set.h"
#include "types/game_session.h"
#include "types/text_renderer.h"
#include "types/render/gol_render_device.h"
#include "src/seg2/camera_rig.h"
#include "src/seg2/game_session.h"
#include "src/seg2/text_renderer.h"
#include "src/seg2/round_clock.h"
#include "src/seg2/tutorial.h"
#include "src/seg2/session_runner.h"
#include "src/seg2/game_state.h"
#include "src/seg2/chase_camera.h"
#include "src/seg2/object_record_list.h"
#include "src/seg2/directory_stack.h"
#include "src/seg2/ui_commands.h"
#include "src/seg2/obb_loader.h"
#include "src/main/music_player.h"
#include "src/main/name_utils.h"
#include "types/round_clock.h"
#include "types/tutorial.h"
#include "types/session_runner.h"
#include "types/game_state.h"
#include "types/chase_camera.h"
#include "types/object_record_list.h"
#include "types/object_desc_db.h"
#include "types/gol_stream.h"
#include "types/gol_texture.h"
#include "types/gol_material.h"
#include "types/player.h"
#include "types/scripted_object.h"
#include "types/sound_front_end.h"
#include "types/gol_animated_entity.h"
#include "types/gol_model_entity.h"
#include "types/n64_model.h"
#include "ultra_gu.h"
#include "ids/tokens/obb.h"

INCLUDE_RODATA("src/seg2/round_hud", D_800B6190);

// Defined first: their strings head the TU's .rodata.
static inline void findHudElements(RoundHud* hud) {
    ObjectNameTable* names = gObjectNameTable;
    hud->dumy = names->find("DUMY");
    hud->puf = names->find("PUF");
    hud->ihlt = names->find("IHLT");
    hud->ibos = names->find("IBOS");
    hud->sub = names->find("SUB");
    hud->scor = names->find("SCOR");
    hud->time = names->find("TIME");
}

static inline TextRenderer* textRenderer() {
    return gTextRenderer;
}

// "CAMERA CONTROL MODE" on the score element while the pause menu is in camera mode.
static inline void drawCameraCaption(RoundHud* hud) {
    if (gGameSession->unk90 == 1) {
        textRenderer()->draw("CAMERA CONTROL MODE", hud->scor, 0.0f, 0.0f, 1.5f);
    }
}

#ifdef NON_MATCHING
// differs: $f0/$f2 swapped in the y of the first "SUB" draw
// Draws the HUD: the trick texts while the trick timer runs, the time, the crash hint, the
// score note, the countdown, the bonus icons, the score, the power-up, the papers, the camera
// mode caption, the mini map (not on the boss levels 11, 18, 27), the map screen; the tutorial
// on the title level.
void RoundHud::draw() {
    UiManager* ui = gUiManager;
    TextRenderer* font = gTextRenderer;
    RoundClock* clock = gRoundClock;
    ObjectNameTable* names = gObjectNameTable;
    char text[0x10];

    ui->setHudCamera();
    s32 tricks = ui->timer > 0;
    if (tricks == TRUE) {
        font->unkC = 0;
        f32 decay = 0.9f;
        font->scale = decay;
        font->drawFormatted(ui->unk80, scor, 7.0f, 2.5f, 1.1f, 0);
        char* points = ui->unkAA;
        if (strlen(points) != 0) {
            text[0] = '+';
            text[1] = '\0';
            strcat(text, points);
            font->unkC = tricks;
            font->unk14 = 5;
            font->scale = 1.5f;
            font->draw(text, time, unk24 + 4.0f, unk28 + -0.5f, 1.5f);
            unk24 *= decay;
            unk28 *= decay;
        }
        font->unk14 = 2;
        font->unkC = 0;
        font->scale = 1.0f;
        if (gLevelTable->levels[gGameSubContext->levelIndex]->kind == 1) {
            font->draw(ui->unk9E, sub, unk2C, unk30 - 2.0f, 1.5f);
        } else {
            font->draw(ui->unk9E, scor, unk2C + 2.0f, unk30 + 2.0f, 1.5f);
        }
        unk2C *= decay;
        unk30 *= decay;
    }
    font->scale = 1.0f;
    func_800DC160();
    drawTime(font, clock, names);
    drawCrashQuip(font, names);
    drawScoreNote(font, names, ui);
    drawCountdown(font, names, ui);
    font->scale = 1.0f;
    drawBonusIcons(names, ui);
    drawScore(font, names);
    drawPowerUp(names);
    drawPapers(font, names);
    drawCameraCaption(this);
    u32 level = gGameSubContext->levelIndex;
    if (level != 11 && level != 18 && level != 27) {
        drawMiniMap();
    }
    drawMapScreen();
    gUiManager->setHudCamera();
    if (gGameSubContext->levelIndex == 0) {
        gTutorial->draw();
    }
}
#else
INCLUDE_ASM("src/seg2/round_hud", draw__8RoundHud);
#endif

// Plays the time warnings once a second in the last ten seconds (0xF1, under five 0xF2, at 0
// 0xF3) with the music's tempo flag 2 set; clears it otherwise.
void RoundHud::updateTimeWarning() {
    s32 left = gRoundClock->shown;
    if (sLastClockSecond != left) {
        sLastClockSecond = left;
        if (gRoundClock->unk30 != 0 && left < 11) {
            MusicPlayer_SetTempoFlag(gMusicPlayer, 2);
            if (left < 5) {
                if (left != 0) {
                    time->playSound(0xF2);
                } else {
                    time->playSound(0xF3);
                }
            } else {
                time->playSound(0xF1);
            }
            return;
        }
        MusicPlayer_ClearTempoFlag(gMusicPlayer, 2);
    }
}

// Draws the time left ("%d:%02d" or "%2d") on "TIME": growing in the last ten seconds, colour
// 4 under eleven seconds, else 5, shrinking in while the clock starts.
void RoundHud::drawTime(TextRenderer* font, RoundClock* clock, ObjectNameTable* names) {
    char text[0x20];
    s32 fade = 0;
    s32 left = clock->shown;
    s32 seconds = left;
    if (clock->running == 0) {
        fade = clock->elapsed - clock->limit * 1000;
        fade >>= 4;
        fade = 0x100 - fade;
        if (fade <= 0) {
            fade = 1;
        }
    }
    font->scale = 2.5f;
    if (clock->unk30 != 0 && seconds >= 0) {
        s32 minutes = seconds / 60;
        seconds = seconds % 60;
        if (minutes != 0) {
            sprintf(text, "%d:%02d\0", minutes, seconds);
        } else {
            sprintf(text, "%2d\0", seconds);
        }
        f32 scale = 1.9f;
        if (gGameSubContext->levelIndex != 0 && left < 11) {
            scale = (11 - seconds) * 0.3f + 1.9f;
        }
        font->scale = scale;
        if (left < 5) {
            font->unk14 = 4;
        } else if (left < 11) {
            font->unk14 = 4;
        } else {
            font->unk14 = 5;
        }
        font->unkC = 1;
        if (fade != 0) {
            font->scale = scale * (fade * (1.0f / 255.0f));
            font->draw(text, time, 0.0f, 1.0f - scale, 1.5f);
        } else {
            font->draw(text, time, 0.0f, 1.0f - scale, 1.5f);
        }
    }
}

INCLUDE_RODATA("src/seg2/round_hud", D_800B6244);

// Draws the round's score on "SCOR" and, with no subscriber left and no grade, a hint of two
// lines from gCrashQuips (changing every two seconds of the clock).
void RoundHud::drawCrashQuip(TextRenderer* font, ObjectNameTable* names) {
    char text[0x20];
    s32 score = gLevelTable->unk68;
    font->scale = 1.7f;
    s32 subscribers = gGameSubContext->unkFE;
    font->unkC = 1;
    sprintf(text, "%d", score);
    font->unk14 = 2;
    font->draw(text, scor, 0.0f, 2.3f, 1.5f);
    font->scale = 1.5f;
    font->unk14 = 5;
    if (subscribers <= 0 && gLevelTable->calcGrade() == 0) {
        hintIndex = (gRoundClock->shown & 7) * 2;
        font->draw(gCrashQuips[hintIndex], scor, 0.0f, -4.0f, 1.5f);
        font->draw(gCrashQuips[hintIndex + 1], scor, 0.0f, -6.0f, 1.5f);
    }
}

INCLUDE_RODATA("src/seg2/round_hud", D_800B6330);

static inline void awardPoints(Player* player, s32 points) {
    LevelTable* levels = gLevelTable;
    levels->unk68 += points;
    levels->unk74 += points;
    player->tricks.func_80107500(NULL, points, 0);
}

#ifdef NON_MATCHING
// differs: $s6/$s7 (the level's kind and info) swapped
// Draws the score part of the HUD: a medal reached ("BRONZE!" 1000, "SILVER!" 1500, "GOLD!"
// 2500 points) is announced and scored; on the boss levels the "IBOS" icon pulses and its bar
// shows the boss's remaining; elsewhere the subscriber count ("%d", "/%d" to the next medal)
// on "SUB"; the level's grade ("BRONZE!", "SILVER!!", "GOLD!!!") on "TIME"; and a star for each
// coin found.
void RoundHud::drawScore(TextRenderer* font, ObjectNameTable* names) {
    char count[0x20];
    char goal[0x10];
    u32 level = gGameSubContext->levelIndex;
    font->unkC = 0;
    font->scale = 1.5f;
    font->unk14 = 3;
    u32 grade = gLevelTable->calcGrade();
    LevelInfo* info = gLevelTable->levels[level];
    s32 kind = info->kind;
    if (kind != 3 && medal < grade) {
        Player* player = gPlayer;
        medal = grade;
        switch (grade) {
        case 1:
            player->showText("BRONZE!");
            awardPoints(player, 1000);
            break;
        case 2:
            player->showText("SILVER!");
            awardPoints(player, 1500);
            break;
        case 3:
            player->showText("GOLD!");
            awardPoints(player, 2500);
            break;
        }
    }
    if (level == 11 || level == 18 || level == 27) {
        unk10 *= 0.96f;
        f32 scale = ihlt->getScale();
        ibos->setScale(unk10 * scale + scale);
        ibos->appear();
        ibos->render();
        ibos->disappear();
        ibos->setScale(scale);
        s32 last = unk14;
        s32 remaining = gLevelTable->calcRemaining();
        unk14 = remaining;
        if (remaining != last) {
            unk10 = remaining - last;
            if (unk10 > 10.0f) {
                unk10 = 10.0f;
            }
            if (unk10 < -10.0f) {
                unk10 = -10.0f;
            }
            unk10 *= 0.05f;
            setBar(gLevelTable->calcRemaining(), 100, "IBOS");
        }
    } else {
        s32 next = 3;
        s32 colour = 3;
        f32 base = 1.6f;
        f32 scale;
        if (unk0 >= 0) {
            scale = unk0 * 0.2f + base;
        } else {
            scale = base;
        }
        font->scale = scale;
        s32 target = unk20;
        switch ((u32)kind) {
        case 1:
        case 2:
        case 4:
            switch (medal) {
            case 3:
                next = 5;
                target = info->grade1;
                colour = 5;
                break;
            case 2:
                next = 1;
                target = info->grade1;
                colour = 5;
                break;
            case 1:
                next = 6;
                target = info->grade2;
                colour = 1;
                break;
            case 0:
                next = 3;
                colour = 6;
                target = info->grade3;
                break;
            }
            break;
        }
        s32 shown;
        if (unk20 != 0) {
            shown = unk20 - gLevelTable->calcRemaining();
            sprintf(count, "%d", shown);
            sprintf(goal, "/%d", target);
        } else {
            shown = gLevelTable->calcRemaining();
            sprintf(count, "%d\0", shown);
            goal[0] = '\0';
        }
        if (level == 0) {
            font->scale = 1.6f;
            font->draw(count, sub, -1.5f, -0.5f, 1.5f);
        } else {
            font->unk14 = colour;
            font->scale = base;
            if (goal[0] != '\0') {
                font->scale = 1.6f;
                if (shown < 10) {
                    font->draw(goal, sub, 1.8f, -0.5f, 1.5f);
                } else {
                    font->draw(goal, sub, 2.7f, -0.5f, 1.5f);
                }
            }
            font->scale = scale;
            if (unk0 >= -14) {
                font->unk14 = 2;
            } else {
                font->unk14 = next;
            }
            font->draw(count, sub, 0.5f, -0.5f, 1.5f);
        }
    }
    switch (gLevelTable->unk64) {
    case 1:
        font->unkC = 1;
        font->unk14 = 6;
        font->scale = 3.0f;
        font->draw("BRONZE!", time, 1.0f, -13.0f, 1.5f);
        break;
    case 2:
        font->unk14 = 1;
        font->unkC = 1;
        font->scale = 3.0f;
        font->draw("SILVER!!", time, 1.0f, -13.0f, 1.5f);
        break;
    case 3:
        font->unkC = 1;
        font->unk14 = 5;
        font->scale = 3.0f;
        font->draw("GOLD!!!", time, 1.0f, -13.0f, 1.5f);
        break;
    case 0:
        break;
    }
    font->unk14 = 1;
    goal[0] = 7;
    goal[1] = '\0';
    font->scale = 1.6f;
    GameSubContext* game = gGameSubContext;
    GameSubContext* last = game;
    f32 low = -2.0f;
    if (game->testLevelFlagAt(0, (s8)game->levelIndex)) {
        font->draw(goal, sub, low, low, 1.5f);
    }
    if (game->testLevelFlagAt(1, (s8)game->levelIndex)) {
        font->draw(goal, sub, -0.5f, low, 1.5f);
    }
    if (last->testLevelFlagAt(2, (s8)last->levelIndex)) {
        f32 size = 1.5f;
        font->draw(goal, sub, -1.25f, -3.5f, size);
    }
}
#else
INCLUDE_ASM("src/seg2/round_hud", drawScore__8RoundHudP12TextRendererP15ObjectNameTable);
#endif

// Draws the papers left (the player's variable 0x37) and the "PAPR" icon; under six they blink.
void RoundHud::drawPapers(TextRenderer* font, ObjectNameTable* names) {
    char text[0x20];
    u8 papers = gPlayer->getVar(OBB_VAR_PAPERS);
    if (papers == 0) {
        return;
    }
    font->unkC = 0;
    font->scale = 2.0f;
    text[0] = 8;
    text[1] = '\0';
    font->scale = 1.5f;
    sprintf(text, "%d", papers);
    if (papers >= 6 || (sLowPaperBlink & 8)) {
        font->draw(text, dumy, 11.0f, -8.0f, 1.5f);
    }
    font->unkC = 0;
    Vec3f pos = { 9.5f, -8.5f, 0.0f };
    GameObject* icon = names->find("PAPR");
    icon->appear();
    icon->moveTo(&pos, 1);
    icon->setScale(1.2f);
    if (papers >= 6 || (sLowPaperBlink++ & 8)) {
        icon->render();
    }
    icon->disappear();
    font->unkC = 1;
}

// The blink of the "IHLT" icon: the fewer subscribers, the faster.
static inline s32 blinkOn(s32 subscribers) {
    u32 tick = gRoundClock->clock / 15;
    u32 period = subscribers + 30;
    return tick % period <= period >> 1;
}

// Draws the power-up (the player's variable 0x3A: "PU3".."PU9") with its frame "PUF", sliding
// in when it changes, and the "IHLT" icon, pulsing when the subscriber count changes (blinking
// faster as it drops).
void RoundHud::drawPowerUp(ObjectNameTable* names) {
    Vec3f pos;
    u8 kind = gPlayer->getVar(OBB_VAR_POWERUP);
    if (kind != 0) {
        if (kind != powerUp) {
            unk4 = 60;
            powerUp = kind;
            unk34 = -5.0f;
            unk38 = -8.0f;
            switch (kind) {
            case 3:
                puIcon = names->find("PU3");
                break;
            case 4:
                puIcon = names->find("PU4");
                break;
            case 5:
                puIcon = names->find("PU5");
                break;
            case 6:
                puIcon = names->find("PU6");
                break;
            case 7:
                puIcon = names->find("PU7");
                break;
            case 8:
                puIcon = names->find("PU8");
                break;
            case 9:
                puIcon = names->find("PU9");
                break;
            }
        } else if (unk4 != 0) {
            unk4--;
        }
        pos = puf->pos;
        pos.x += unk34;
        pos.y += unk38 - 2.0f;
        puf->moveTo(&pos, 1);
        puf->appear();
        puf->render();
        puf->disappear();
        pos.x -= unk34;
        pos.y -= unk38 - 2.0f;
        puf->moveTo(&pos, 1);
        pos = puIcon->pos;
        pos.x += unk34;
        pos.y += unk38 - 2.0f;
        puIcon->moveTo(&pos, 1);
        puIcon->appear();
        puIcon->render();
        puIcon->disappear();
        pos.x -= unk34;
        pos.y -= unk38 - 2.0f;
        puIcon->moveTo(&pos, 1);
        unk34 *= 0.9f;
        unk38 *= 0.9f;
    } else {
        powerUp = 0;
    }
    s32 subscribers = gGameSubContext->unkFE;
    s32 shown = TRUE;
    if ((u32)(subscribers - 1) < 24) {
        shown = blinkOn(subscribers);
    }
    if (shown) {
        s32 last = unk18;
        s8 now = subscribers;
        unk18 = now;
        if (now != last) {
            unkC = now - last;
            if (unkC > 10.0f) {
                unkC = 10.0f;
            }
            if (unkC < -10.0f) {
                unkC = -10.0f;
            }
            unkC *= 0.05f;
        }
        unkC *= 0.96f;
        f32 scale = ihlt->getScale();
        ihlt->setScale(unkC * scale + scale);
        ihlt->appear();
        ihlt->render();
        ihlt->disappear();
        ihlt->setScale(scale);
    }
}

// Draws the level's hazard icon ("LIAL" aliens, "LIAN" animals, "LIBR" brains, "LIDY", "LIFL",
// "LIFI" fireflies, "LIZO" zombies, "LIFR" frogs, "MBOX"); the "IHLT" flash counts down.
void RoundHud::drawBonusIcons(ObjectNameTable* names, UiManager* ui) {
    GameObject* icon = NULL;
    GameSubContext* sub = gGameSubContext;
    switch (gLevelTable->getHudType((u8)sub->levelIndex)) {
    case 1:
        icon = names->find("LIAL");
        break;
    case 10:
        icon = names->find("LIAN");
        break;
    case 2:
        icon = names->find("LIBR");
        break;
    case 3:
        icon = names->find("LIDY");
        break;
    case 4:
        icon = names->find("LIFL");
        break;
    case 5:
        icon = names->find("LIFI");
        break;
    case 6:
        icon = names->find("LIZO");
        break;
    case 7:
        icon = names->find("LIFR");
        break;
    case 9:
        icon = names->find("MBOX");
        break;
    }
    if (icon != NULL) {
        icon->appear();
        if (unk0 >= -14) {
            unk0--;
        }
        icon->render();
        icon->disappear();
    }
}

// Fills the bar texture of element `name` to `value` percent: the first 64 palette entries
// after entry 0 become green up to the value, yellow at it, red after it.
void RoundHud::setBar(u32 value, u32 max, const char* name) {
    ColorRGBA colors[0x100];
    ColorRGBA full;
    ColorRGBA empty;
    ColorRGBA edge;
    u8* addr;
    s32 pitch;
    GolTexture* tex = gObjectNameTable->find(name)->obj->obj->materials->getMaterial(0)->texture;
    GolPaletteBase* palette = tex->getPalette();
    tex->lock(&addr, &pitch, 3);
    palette->getEntries((u8*)colors, 0, 0x100);
    full.r = 0;
    full.g = 0xFF;
    full.b = 0;
    full.a = 0xFF;
    empty.r = 0xFF;
    empty.g = 0;
    empty.b = 0;
    empty.a = 0xFF;
    edge.r = 0xFF;
    edge.g = 0xFF;
    edge.b = 0;
    edge.a = 0xFF;
    u32 filled = (value << 6) / 100;
    for (u32 i = 0; i < 64; i++) {
        if (i < filled) {
            colors[i + 1] = full;
        } else if (i == filled) {
            colors[i + 1] = edge;
        } else {
            colors[i + 1] = empty;
        }
    }
    palette->setEntries(colors, 0, 0x100);
    tex->unlock();
}

void RoundHud::flashHighlight() {
    unk0 = 15;
}

// Resets the bar element `name`'s material (the material set's getMaterial(0)).
void RoundHud::resetBar(const char* name) {
    gObjectNameTable->find(name)->obj->obj->materials->getMaterial(0);
}

// During the round's intro: "READY", "SET", "GO" by the intro's step; the "IHLT" bar full.
void RoundHud::drawCountdown(TextRenderer* font, ObjectNameTable* names, UiManager* ui) {
    if (ui->unk74 == 0) {
        return;
    }
    setBar(100, 100, "IHLT");
    font->unkC = 1;
    font->scale = 3.0f;
    switch (ui->unk78) {
    case 1:
        break;
    case 2:
        font->unk14 = 5;
        font->draw("READY", scor, 2.0f, -5.0f, 1.5f);
        break;
    case 3:
        font->unk14 = 5;
        font->draw("SET", scor, 2.0f, -5.0f, 1.5f);
        break;
    case 4:
        font->unk14 = 3;
        font->draw("GO", scor, 2.0f, -5.0f, 1.5f);
        break;
    }
}

void RoundHud::func_800DC160() {
}

// Writes `n` as tally marks: n % 10 '+', then n / 10 '*'.
void RoundHud::formatTally(u8 n, char* out) {
    if (n != 0) {
        u8 tens = n / 10;
        u8 ones = n % 10;
        s32 i;
        for (i = 0; i < ones; i++) {
            *out++ = '+';
        }
        for (i = 0; i < tens; i++) {
            *out++ = '*';
        }
        *out = '\0';
    }
}

void RoundHud::func_800DC1EC() {
}

void RoundHud::release() {
}

// Draws the route map's mini map while it is shown.
void RoundHud::drawMiniMap() {
    RouteMap* map = gRouteMap;
    if (*(s32*)map->pad64 != 0) {
        ::drawMiniMap(map);
    }
}

void RoundHud::drawMapScreen() {
    if (gUiManager->unkC4 != 0) {
        gRouteMap->drawMap();
    }
}

// While the score note shows (UiManager::unkC8): its two lines on "SCOR".
void RoundHud::drawScoreNote(TextRenderer* font, ObjectNameTable* names, UiManager* ui) {
    if (gUiManager->unkC8 != 0) {
        font->unkC = 2;
        font->scale = 0.8f;
        font->draw(ui->unkCC, scor, 4.0f, 2.5f, 1.5f);
        font->unkC = 0;
        font->scale = 1.0f;
        font->draw(ui->unkD6, scor, 6.0f, 2.0f, 1.5f);
    }
}

void RoundHud::offsetPowerUpIcon() {
    unk34 = -5.0f;
    unk38 = -8.0f;
}

// Places the "SUB" text by the level's kind.
void RoundHud::offsetSubText() {
    if (gLevelTable->levels[gGameSubContext->levelIndex]->kind == 1) {
        unk2C = 12.0f;
        unk30 = -12.0f;
    } else {
        unk2C = -1.0f;
        unk30 = -12.0f;
    }
}

void RoundHud::offsetScoreText() {
    unk24 = -1.0f;
    unk28 = -12.0f;
}

// While the pause menu is in camera mode: "CAMERA CONTROL MODE" on the score element.
void RoundHud::drawCameraMode() {
    if (gGameSession->unk90 == 1) {
        gTextRenderer->draw("CAMERA CONTROL MODE", scor, 0.0f, 0.0f, 1.5f);
    }
}

void RoundHud::findElements() {
    findHudElements(this);
}

void RoundHud::initHouseCount() {
    unk20 = gLevelTable->calcRemaining();
}

void RoundHud::pulseIbos() {
    unk10 = 1.0f;
}

void RoundHud::pulseIhlt() {
    unkC = 1.0f;
}


RoundHud::~RoundHud() {
    gRoundHud = NULL;
}

RoundHud::RoundHud() {
    gRoundHud = this;
    unk0 = 0;
    unk4 = 0;
    powerUp = 0;
    unkC = 0;
    unk10 = 0;
    unk14 = 0;
    unk18 = 0;
    medal = 0;
    unk20 = 0;
    unk24 = 0;
    unk28 = 0;
    unk2C = 0;
    unk30 = 0;
    unk34 = 0;
    unk38 = 0;
    puIcon = NULL;
    puf = NULL;
    ihlt = NULL;
    ibos = NULL;
    sub = NULL;
    scor = NULL;
    time = NULL;
    dumy = NULL;
}
