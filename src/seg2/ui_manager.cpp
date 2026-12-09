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
#include "src/seg2/route_map.h"
#include "src/seg2/screen_table.h"
#include "src/seg2/object_desc.h"
#include "src/seg2/player.h"
#include "src/seg3/ui_scroll_list.h"
#include "types/menu_name_entry.h"
#include "types/menu_text_scroller.h"
#include "types/world_object_factory.h"
#include "types/object_record.h"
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

INCLUDE_RODATA("src/seg2/ui_manager", D_800B6190);

INCLUDE_RODATA("src/seg2/ui_manager", D_800B6198);

INCLUDE_RODATA("src/seg2/ui_manager", D_800B61A0);

INCLUDE_RODATA("src/seg2/ui_manager", D_800B61A4);

INCLUDE_RODATA("src/seg2/ui_manager", D_800B61AC);

INCLUDE_RODATA("src/seg2/ui_manager", D_800B61B4);

INCLUDE_RODATA("src/seg2/ui_manager", D_800B61B8);

INCLUDE_RODATA("src/seg2/ui_manager", D_800B61C0);

INCLUDE_RODATA("src/seg2/ui_manager", D_800B61C8);

#ifdef NON_MATCHING
// differs: draft: register allocation throughout; the trick texts' arguments differ (0x37C vs 0x374)
// Draws the HUD: the trick texts while the trick timer runs, the time, the crash hint, the
// score note, the countdown, the bonus icons, the score, the power-up, the papers, the camera
// mode caption, the mini map (not on the boss levels 11, 18, 27), the map screen; the tutorial
// on the title level.
void RoundHud::draw() {
    UiManager* ui = gUiManager;
    TextRenderer* font = gTextRenderer;
    RoundClock* clock = gRoundClock;
    ObjectNameTable* names = gObjectNameTable;
    char text[0x40];

    ui->setHudCamera();
    s32 tricks = ui->timer > 0;
    if (ui->timer > 0) {
        font->unkC = 0;
        font->scale = 0.9f;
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
            unk24 *= 0.9f;
            unk28 *= 0.9f;
        }
        font->unk14 = 2;
        font->unkC = 0;
        font->scale = 1.0f;
        if (gLevelTable->levels[gGameSubContext->levelIndex]->kind == tricks) {
            font->draw(ui->unk9E, sub, unk2C, unk30 + 1.0f, 1.5f);
        } else {
            font->draw(ui->unk9E, scor, unk2C + 2.0f, unk30, 1.5f);
        }
        unk2C *= 0.9f;
        unk30 *= 0.9f;
    }
    font->scale = 1.0f;
    func_800DC160();
    drawTime(font, (Unk_800C3A18*)clock);
    drawCrashQuip(font, names);
    drawScoreNote(font, names, ui);
    drawCountdown(font, names, ui);
    font->scale = 1.0f;
    drawBonusIcons(names, ui);
    drawScore(font, names);
    drawPowerUp(names);
    drawPapers(font, names);
    if (gGameSession->unk90 == 1) {
        gTextRenderer->draw("CAMERA CONTROL MODE", scor, 0.0f, 0.0f, 1.5f);
    }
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
INCLUDE_ASM("src/seg2/ui_manager", draw__8RoundHud);
#endif

#ifdef NON_MATCHING
// differs: draft: the sound choice is laid out differently (0xB0 vs 0xCC)
// Plays the time warnings once a second in the last ten seconds (0xF1, under five 0xF2, at 0
// 0xF3) with the music's tempo flag 2 set; clears it otherwise.
void RoundHud::updateTimeWarning() {
    s32 left = gRoundClock->shown;
    if (sLastClockSecond != left) {
        sLastClockSecond = left;
        if (gRoundClock->unk30 != 0 && left < 11) {
            MusicPlayer_SetTempoFlag(gMusicPlayer, 2);
            s32 sound = 0xF1;
            if (left < 5) {
                sound = 0xF2;
                if (left == 0) {
                    sound = 0xF3;
                }
            }
            time->playSound(sound);
            return;
        }
        MusicPlayer_ClearTempoFlag(gMusicPlayer, 2);
    }
}
#else
INCLUDE_ASM("src/seg2/ui_manager", updateTimeWarning__8RoundHud);
#endif

#ifdef NON_MATCHING
// differs: draft: the scale and colour logic differ (0x1C4 vs 0x1F8)
// Draws the time left ("%d:%02d" or "%2d") on "TIME": growing in the last ten seconds, colour
// 4 under eleven seconds, else 5, shrinking in while the clock starts.
void RoundHud::drawTime(TextRenderer* font, Unk_800C3A18* round) {
    RoundClock* clock = (RoundClock*)round;
    char text[0x20];
    s32 fade = 0;
    s32 left = clock->shown;
    if (clock->running == 0) {
        fade = 0x100 - ((s32)(clock->elapsed - clock->limit * 1000) >> 4);
        if (fade <= 0) {
            fade = 1;
        }
    }
    font->scale = 2.5f;
    if (clock->unk30 != 0 && left >= 0) {
        s32 minutes = clock->shown / 60;
        s32 seconds = clock->shown % 60;
        if (minutes != 0) {
            sprintf(text, "%d:%02d", minutes, seconds);
        } else {
            sprintf(text, "%2d", seconds);
        }
        f32 scale = 1.9f;
        if (gGameSubContext->levelIndex != 0 && left < 11) {
            scale = (11 - seconds) * 0.3f + 1.9f;
        }
        font->scale = scale;
        s32 colour;
        if (left < 5) {
            colour = 4;
        } else {
            colour = 4;
            if (left >= 11) {
                colour = 5;
            }
        }
        font->unk14 = colour;
        font->unkC = 1;
        if (fade != 0) {
            font->scale = scale * (fade * (1.0f / 255.0f));
        }
        font->draw(text, time, 0.0f, 0.0f, 1.5f);
    }
}
#else
INCLUDE_ASM("src/seg2/ui_manager", drawTime__8RoundHudP12TextRendererP12Unk_800C3A18);
#endif

INCLUDE_RODATA("src/seg2/ui_manager", D_800B6240);

INCLUDE_RODATA("src/seg2/ui_manager", D_800B6318);

#ifdef NON_MATCHING
// differs: the subscriber count is loaded before the score in ours
// Draws the round's score on "SCOR" and, with no subscriber left and no grade, a hint of two
// lines from gCrashQuips (changing every two seconds of the clock).
void RoundHud::drawCrashQuip(TextRenderer* font, ObjectNameTable* names) {
    char text[0x20];
    font->scale = 1.7f;
    s32 subscribers = gGameSubContext->unkFE;
    font->unkC = 1;
    sprintf(text, "%d", gLevelTable->unk68);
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
#else
INCLUDE_ASM("src/seg2/ui_manager", drawCrashQuip__8RoundHudP12TextRendererP15ObjectNameTable);
#endif

INCLUDE_RODATA("src/seg2/ui_manager", D_800B6330);

#ifdef NON_MATCHING
// differs: draft: the medal and grade switches differ (0x660 vs 0x6B4)
// Draws the score part of the HUD: a medal reached ("BRONZE!" 1000, "SILVER!" 1500, "GOLD!"
// 2500 points) is announced and scored; on the boss levels the "IBOS" icon pulses and its bar
// shows the boss's remaining; elsewhere the subscriber count ("%d", "/%d" to the next medal)
// on "SUB"; the level's grade ("BRONZE!", "SILVER!!", "GOLD!!!") on "TIME"; and a star for each
// coin found.
void RoundHud::drawScore(TextRenderer* font, ObjectNameTable* names) {
    char count[0x20];
    char goal[0x20];
    u32 level = gGameSubContext->levelIndex;
    font->unkC = 0;
    font->scale = 1.5f;
    font->unk14 = 3;
    LevelInfo* info = gLevelTable->levels[level];
    s32 kind = info->kind;
    u32 grade = gLevelTable->calcGrade();
    if (kind != 3 && medal < grade) {
        Player* player = gPlayer;
        medal = grade;
        s32 bonus = 0;
        switch (grade) {
        case 1:
            player->showText("BRONZE!");
            bonus = 1000;
            break;
        case 2:
            player->showText("SILVER!");
            bonus = 1500;
            break;
        case 3:
            player->showText("GOLD!");
            bonus = 2500;
            break;
        }
        if (bonus != 0) {
            gLevelTable->unk68 += bonus;
            gLevelTable->unk74 += bonus;
            player->tricks.func_80107500(NULL, bonus, 0);
        }
    }
    s32 next = 3;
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
        s32 colour = 3;
        f32 scale;
        if (unk0 >= 0) {
            scale = unk0 * 0.2f + 1.6f;
        } else {
            scale = 1.6f;
        }
        font->scale = scale;
        s32 target = unk20;
        switch (kind) {
        case 0:
            break;
        default:
        case 4:
            switch (medal) {
            case 1:
                next = 6;
                target = info->grade2;
                colour = 1;
                break;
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
            sprintf(count, "%d", shown);
            goal[0] = '\0';
        }
        f32 x;
        if (level != 0) {
            font->unk14 = colour;
            font->scale = 1.6f;
            if (goal[0] != '\0') {
                f32 gx = 2.7f;
                font->scale = 1.6f;
                if (shown < 10) {
                    gx = 1.8f;
                }
                font->draw(goal, sub, gx, -0.5f, 1.5f);
            }
            font->scale = scale;
            if (unk0 < -14) {
                font->unk14 = next;
            } else {
                font->unk14 = 2;
            }
            x = 0.5f;
        } else {
            x = -1.5f;
            font->scale = 1.6f;
        }
        font->draw(count, sub, x, -0.5f, 1.5f);
    }
    const char* gradeText = NULL;
    switch (gLevelTable->unk64) {
    case 1:
        font->unkC = 1;
        font->unk14 = 6;
        font->scale = 3.0f;
        gradeText = "BRONZE!";
        break;
    case 2:
        font->unk14 = 1;
        font->unkC = 1;
        font->scale = 3.0f;
        gradeText = "SILVER!!";
        break;
    case 3:
        font->unkC = 1;
        font->unk14 = 5;
        font->scale = 3.0f;
        gradeText = "GOLD!!!";
        break;
    default:
        font->unk14 = 1;
        break;
    }
    if (gradeText != NULL) {
        font->draw(gradeText, time, 1.0f, -3.0f, 1.5f);
        font->unk14 = 1;
    }
    char star[2];
    star[0] = 7;
    GameSubContext* sub2 = gGameSubContext;
    star[1] = '\0';
    font->scale = 1.6f;
    if (sub2->testLevelFlagAt(0, (u8)sub2->levelIndex) != 0) {
        font->draw(star, this->sub, -2.0f, -2.0f, 1.5f);
    }
    if (sub2->testLevelFlagAt(1, (u8)sub2->levelIndex) != 0) {
        font->draw(star, this->sub, -0.5f, -2.0f, 1.5f);
    }
    if (sub2->testLevelFlagAt(2, (u8)sub2->levelIndex) != 0) {
        font->draw(star, this->sub, -1.25f, -3.5f, 1.5f);
    }
}
#else
INCLUDE_ASM("src/seg2/ui_manager", drawScore__8RoundHudP12TextRendererP15ObjectNameTable);
#endif

INCLUDE_RODATA("src/seg2/ui_manager", D_800B63DC);

#ifdef NON_MATCHING
// differs: the icon position and the blink counter are scheduled differently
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
    if (papers >= 6 || (++sLowPaperBlink & 8)) {
        icon->render();
    }
    icon->disappear();
    font->unkC = 1;
}
#else
INCLUDE_ASM("src/seg2/ui_manager", drawPapers__8RoundHudP12TextRendererP15ObjectNameTable);
#endif

#ifdef NON_MATCHING
// differs: draft: register allocation throughout (0x458 vs 0x450)
// Draws the power-up (the player's variable 0x3A: "PU3".."PU9") with its frame "PUF", sliding
// in when it changes, and the "IHLT" icon, pulsing when the subscriber count changes (blinking
// faster as it drops).
void RoundHud::drawPowerUp(ObjectNameTable* names) {
    Vec3f pos;
    u8 kind = gPlayer->getVar(OBB_VAR_POWERUP);
    if (kind == 0) {
        powerUp = 0;
    } else {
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
    }
    u8 subscribers = gGameSubContext->unkFE;
    s32 shown = TRUE;
    if ((u32)(subscribers - 1) < 24) {
        u32 period = subscribers + 30;
        shown = period >> 1 >= (gRoundClock->clock / 15) % period;
    }
    if (shown) {
        s32 last = unk18;
        unk18 = subscribers;
        if (subscribers != last) {
            unkC = subscribers - last;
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
#else
INCLUDE_ASM("src/seg2/ui_manager", drawPowerUp__8RoundHudP15ObjectNameTable);
#endif

#ifdef NON_MATCHING
// differs: two lui in the other order
// Draws the level's hazard icon ("LIAL" aliens, "LIAN" animals, "LIBR" brains, "LIDY", "LIFL",
// "LIFI" fireflies, "LIZO" zombies, "LIFR" frogs, "MBOX"); the "IHLT" flash counts down.
void RoundHud::drawBonusIcons(ObjectNameTable* names, UiManager* ui) {
    GameObject* icon = NULL;
    switch (gLevelTable->getHudType((u8)gGameSubContext->levelIndex)) {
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
#else
INCLUDE_ASM("src/seg2/ui_manager", drawBonusIcons__8RoundHudP15ObjectNameTableP9UiManager);
#endif

#ifdef NON_MATCHING
// differs: draft: the palette fill loop differs (0x1C0 vs 0x1B4)
// Fills the bar texture of element `name` to `value` percent: the first 64 palette entries
// after entry 0 become green up to the value, yellow at it, red after it.
void RoundHud::setBar(s8 value, s8 max, const char* name) {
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
#else
INCLUDE_ASM("src/seg2/ui_manager", setBar__8RoundHudScScPCc);
#endif

void RoundHud::flashHighlight() {
    unk0 = 15;
}

// Resets the bar element `name`'s material (the material set's getMaterial(0)).
void RoundHud::resetBar(const char* name) {
    gObjectNameTable->find(name)->obj->obj->materials->getMaterial(0);
}

#ifdef NON_MATCHING
// differs: draft: the three draws are not merged as in the ROM
// During the round's intro: "READY", "SET", "GO" by the intro's step; the "IHLT" bar full.
void RoundHud::drawCountdown(TextRenderer* font, ObjectNameTable* names, UiManager* ui) {
    if (ui->unk74 == 0) {
        return;
    }
    setBar(100, 100, "IHLT");
    font->unkC = 1;
    font->scale = 3.0f;
    switch (ui->unk78) {
    case 2:
        font->unk14 = 5;
        font->draw("READY", scor, 2.0f, -3.0f, 1.5f);
        break;
    case 3:
        font->unk14 = 5;
        font->draw("SET", scor, 2.0f, -3.0f, 1.5f);
        break;
    case 4:
        font->unk14 = 3;
        font->draw("GO", scor, 2.0f, -3.0f, 1.5f);
        break;
    }
}
#else
INCLUDE_ASM("src/seg2/ui_manager", drawCountdown__8RoundHudP12TextRendererP15ObjectNameTableP9UiManager);
#endif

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
#ifdef NON_MATCHING
// differs: the else value is loaded before the test instead of in its own branch
void RoundHud::offsetSubText() {
    f32 x;
    if (gLevelTable->levels[gGameSubContext->levelIndex]->kind == 1) {
        x = 12.0f;
    } else {
        x = -1.0f;
    }
    unk2C = x;
    unk30 = -12.0f;
}
#else
INCLUDE_ASM("src/seg2/ui_manager", offsetSubText__8RoundHud);
#endif

void RoundHud::offsetScoreText() {
    unk24 = -1.0f;
    unk28 = -12.0f;
}

#ifdef NON_MATCHING
// differs: matches; "CAMERA CONTROL MODE" is a literal of draw__8RoundHud (asm), which uses it first
// While the pause menu is in camera mode: "CAMERA CONTROL MODE" on the score element.
void RoundHud::drawCameraMode() {
    if (gGameSession->unk90 == 1) {
        gTextRenderer->draw("CAMERA CONTROL MODE", scor, 0.0f, 0.0f, 1.5f);
    }
}
#else
INCLUDE_ASM("src/seg2/ui_manager", drawCameraMode__8RoundHud);
#endif

#ifdef NON_MATCHING
// differs: matches; its names are the literals at the head of .rodata (a header inline's), which asm keeps there
void RoundHud::findElements() {
    ObjectNameTable* names = gObjectNameTable;
    dumy = names->find("DUMY");
    puf = names->find("PUF");
    ihlt = names->find("IHLT");
    ibos = names->find("IBOS");
    sub = names->find("SUB");
    scor = names->find("SCOR");
    time = names->find("TIME");
}
#else
INCLUDE_ASM("src/seg2/ui_manager", findElements__8RoundHud);
#endif

void RoundHud::initHouseCount() {
    unk20 = gLevelTable->calcRemaining();
}

void RoundHud::pulseIbos() {
    unk10 = 1.0f;
}

void RoundHud::pulseIhlt() {
    unkC = 1.0f;
}

INCLUDE_RODATA("src/seg2/ui_manager", D_800B6530);

INCLUDE_RODATA("src/seg2/ui_manager", D_800B6548);

INCLUDE_RODATA("src/seg2/ui_manager", D_800B6580);

INCLUDE_RODATA("src/seg2/ui_manager", D_800B6588);

INCLUDE_RODATA("src/seg2/ui_manager", D_800B6590);

INCLUDE_RODATA("src/seg2/ui_manager", D_800B661C);

#if defined(VERSION_PAL)
INCLUDE_RODATA("src/seg2/ui_manager", D_pal_800B6890);

#endif
#if defined(VERSION_US)
INCLUDE_RODATA("src/seg2/ui_manager", D_800B67C0);

#endif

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

#ifdef NON_MATCHING
// differs: gCameraRig and gUiManager load in the other order
// vfunc5: draws the shown elements with the HUD camera (without the depth buffer in a level
// state), the round's HUD, "A NEW CONTROLLER PAK%CHAS BEEN DETECTED" and the pulsing "DEMO",
// then restores the game camera.
void UiManager::draw() {
    CameraRig* rig = gCameraRig;
    GolRenderDevice* dev = (GolRenderDevice*)gGameContextPtr->unk48->unk78;
    gUiManager->saveCamera();
    N64Camera* camera = rig->unk8;
    dev->setCamera(rig->unkC);
    dev->applyCamera();
    s32 noDepth = FALSE;
    if (gSessionRunner->child->loadsLevelData()) {
        noDepth = gUiManager->unkB4 == 0;
    }
    if (noDepth) {
        dev->disableZBuffer(0);
    }
    for (u32 i = 0; i < count; i++) {
        GameObject* e = items[i];
        if (e->flags & GAMEOBJ_ACTIVE) {
            e->render();
        }
    }
    dev->disableZBuffer(0);
    s32 hud = FALSE;
    if (gGameSubContext->getState() == 5) {
        hud = gUiManager->unkB4 == 0;
    }
    if (hud) {
        setHudCamera();
        this->hud->draw();
    }
    dev->enableZBuffer();
    dev->disableZBuffer(0);
    GameSubContext* sub = gGameSubContext;
    s32 state = sub->getState();
    if (state == 1 && gPakSaveMenu->unkC1C != 0) {
        names->find("DUMY");
        TextRenderer* font = gTextRenderer;
        font->unk14 = state;
        font->scale = 0.9f;
        font->drawFormatted("A NEW CONTROLLER PAK%CHAS BEEN DETECTED", names->find("DUMY"), 0.0f, -8.25f, 1.0f, state);
    }
    if (sub->getState() == 5 && sub->unk168 != 0) {
        names->find("DUMY");
        TextRenderer* font = gTextRenderer;
        font->unk14 = 4;
        font->scale = __sinf(sDemoPulse * 0.20943952f) * 0.25f + 1.25f;
        font->drawFormatted("DEMO", names->find("DUMY"), 0.0f, -9.0f, 1.0f, 1);
        sDemoPulse++;
        if (sDemoPulse >= 30) {
            sDemoPulse = 0;
        }
    }
    dev->enableZBuffer();
    dev->setCamera(camera);
    dev->applyCamera();
}
#else
INCLUDE_ASM("src/seg2/ui_manager", draw__9UiManager);
#endif

// Puts the HUD camera back where saveCamera found it, with a fixed window, and applies it.
void UiManager::setHudCamera() {
    N64Camera* camera = gCameraRig->unkC;
    GolRenderDevice* dev = (GolRenderDevice*)gGameContextPtr->unk48->unk78;
    CameraWindow window;
    camera->node->setPosition(&camPos.x);
    camera->flags |= 1;
    camera->node->setForwardUp(&camForward.x, &camUp.x);
    camera->flags |= 1;
    camera->farClip = camFar;
    camera->flags |= 2;
    window.left = -2.0f;
    window.top = -1.5f;
    window.right = 2.0f;
    window.bottom = 1.5f;
    camera->setWindow(&window);
    dev->setCamera(camera);
    dev->applyCamera();
}

#ifdef NON_MATCHING
// differs: draft: the factory switch and the part loop differ (0x44C vs 0x46C)
// Builds the UI element of record `desc` by its description's kind (the factories), sets it up
// from the record (place, script "OBF\\<name>.OBB"), then its parts' elements as its children,
// recursively; the record is used up.
UiElement* UiManager::buildElements(ObjectRecord* desc, s32 a2) {
    Vec3f pos;
    Vec3f up;
    Vec3f dir;
    Vec3f dir2;
    unk20 = a2;
    ObjectDesc* od = desc->desc;
    UiElement* e = NULL;
    if (count >= capacity) {
        growItems();
    }
    switch (od->objectClass) {
    case 2:
        e = makeCommandItem(desc);
        break;
    case 3:
        e = makeNameEntry(desc);
        break;
    case 17:
        e = makeModelItem(desc);
        break;
    case 21:
        e = makeSlider(desc);
        break;
    case 5:
        e = makeSoundSlider(desc);
        break;
    case 22:
        e = makeOptionItem(desc);
        break;
    case 8:
        e = makeCaptionList(desc);
        break;
    case 7:
        e = makeLevelSign(desc);
        break;
    case 25:
        e = makeLevelIntro(desc);
        break;
    case 27:
        e = makeResults(desc);
        break;
    case 28:
        e = makeCaption(desc);
        break;
    case 29:
        e = makeTitleFlight(desc);
        break;
    case 30:
        e = makeScrollLines(desc);
        break;
    case 31:
        e = func_800DF504(desc);
        break;
    case 32:
        e = makePakMenu(desc);
        break;
    }
    od->addObject(e);
    e->initFromRecord(desc);
    desc->obj = e;
    desc->getOrientation(&dir, &up);
    desc->getPos(&pos);
    e->turnTo(&dir, &up);
    e->moveTo(&pos, 1);
    if (e->isInstanced()) {
        e->reset();
        char base[8];
        char file[16];
        const char* script = desc->script;
        if (desc->script[0] == '\0') {
            script = od->script;
        }
        Name8_ToBaseName(base, script);
        if (base[0] != '\0') {
            Name8_MakeFileName(file, base, "OBB");
            DirectoryStack* dirs = gDirectoryStack;
            dirs->push("OBF");
            if (GolStream::findFile(file) != 8) {
                e->newScript();
                Obb_Load(e->script, base);
            }
            e->setupScript();
            dirs->pop();
        } else {
            e->setupScript();
        }
    }
    items[count] = e;
    count++;
    e->allocChildren(od->partCount);
    for (u32 i = 0; i < (u8)od->partCount; i++) {
        char* part = od->parts[i];
        ObjectRecord* rec = gObjectRecordList->add(gObjectDescDb->find(part));
        rec->setPos((Vec3f*)(part + 0xC));
        rec->setOrientation((Vec3f*)(part + 0x18), (Vec3f*)(part + 0x24));
        e->setChild(i, buildElements(rec, unk20));
    }
    desc->getPos(&pos);
    desc->getOrientation(&dir2, &up);
    e->turnTo(&dir2, &up);
    e->moveTo(&pos, 1);
    e->func_800F9EE4(desc);
    desc->instanced = 1;
    gObjectRecordList->remove(desc);
    return e;
}
#else
INCLUDE_ASM("src/seg2/ui_manager", buildElements__9UiManagerP12ObjectRecordl);
#endif

// Shows the screen whose first element is named `name` and focuses it.
void UiManager::showScreen(const char* name) {
    UiElement* e;
    gScreenShownTime = gGameSubContext->unk178;
    strcpy(gLastScreenName, name);
    e = (UiElement*)names->find(name);
    focus = e;
    screen = e;
    for (; e != NULL; e = e->getLink(UI_LINK_NEXT)) {
        e->focusOut();
        if (e->props->hidden != 0) {
            e->disappear();
        } else {
            e->appear();
        }
        UiElement* child = e->getLink(UI_LINK_CHILD);
        if (child != NULL) {
            showChain(child);
        }
        if (e->isList()) {
            UiScrollList_Relayout(e);
        }
    }
    screen->focusIn();
    unk40->setMode(0);
    unk70 = 1;
}

#ifdef NON_MATCHING
// differs: draft: the attract tests are laid out differently
// The frame's result code (UiManager::result, cleared); remembers the focused element's name.
// In attract mode (GameSubContext::unk10, or unk18 in state 3) some screens give a code of
// their own: on "OPSC" 0x20 after 0, 2 or 7 s, on "SPNP" 0x23, on "SBTY" 0x26 after 2 s, and
// every 5 s the next demo screen of gDemoScreens is selected (4).
s32 UiManager::updateResult() {
    s32 code = result;
    UiElement* e = focus;
    result = 0;
    if (e != NULL) {
        strcpy(gLastScreenName, e->props->names[0]);
    }
    s32 inLevel = FALSE;
    GameState* state = gGameState;
    GameSubContext* sub = gGameSubContext;
    if (state->loadsLevelData()) {
        inLevel = gUiManager->unkB4 == 0;
    }
    if (inLevel) {
        hud->updateTimeWarning();
    }
    s32 kind = state->state;
    s32 attract = FALSE;
    if (sub->unk10 != 0 || (sub->unk18 != 0 && sub->getState() == 3)) {
        attract = TRUE;
    }
    if (attract) {
        switch (kind) {
        case 4:
            if (stricmp(gLastScreenName, "OPSC") == 0 && gScreenShownTime == 0) {
                return 0x20;
            }
            if (stricmp(gLastScreenName, "OPSC") == 0 && gScreenShownTime == 2) {
                return 0x20;
            }
            if (stricmp(gLastScreenName, "OPSC") == 0 && gScreenShownTime == 7) {
                return 0x20;
            }
            break;
        case 3:
            if (stricmp(gLastScreenName, "SPNP") == 0) {
                return 0x23;
            }
            break;
        case 1:
            stricmp(gLastScreenName, "TOP");
            if (stricmp(gLastScreenName, "SBTY") == 0 && gScreenShownTime == 2) {
                return 0x26;
            }
            if (gScreenShownTime == 5) {
                ((UiElement*)gObjectNameTable->find(gDemoScreens[gDemoScreenIndex]))->select();
                gDemoScreenIndex = (gDemoScreenIndex + 1) % 28;
                if (gDemoScreenIndex == 0) {
                    sub->func_80008C94();
                }
                sub->unk178 = 0;
                return 4;
            }
            break;
        }
    }
    if (kind == 1 && code != 0) {
        gPakSaveMenu->ackPakChange();
    }
    return code;
}
#else
INCLUDE_ASM("src/seg2/ui_manager", updateResult__9UiManager);
#endif

INCLUDE_RODATA("src/seg2/ui_manager", D_800B68C8);

INCLUDE_RODATA("src/seg2/ui_manager", D_800B68D0);

#ifdef NON_MATCHING
// differs: draft: register allocation throughout
// The round's intro: at the start the chase camera snaps behind the player (zoom from the
// settings), the player's animation 0x14 and the level's music start; then every 750 ms a step
// (the "READY"/"SET" sounds 0xEE, "GO" 0xEF: the clock and the player's input start and the
// player is pushed forward at 15 unless the level is a kind-7 one). Every frame "SPNP"'s
// element advances, and in hint mode a hint step (0x10) is shown after six idle seconds.
void UiManager::updateIntro(u32 dt) {
    GameSubContext* sub = gGameSubContext;
    if (sub->unk5F4 == 0 && unkB4 == 0 && unk74 != 0) {
        if (unk7C == -750) {
            ChaseCamera* camera = gChaseCamera;
            camera->setBlendRate(100.0f);
            camera->requestSnap();
            camera->setZoomStep((u8)gGameSettings->getCameraZoom((u8)sub->levelIndex));
            if (sub->unk168 == 0 && sub->unk164 == 0) {
                camera->unk2A0 = -3.1415927f;
                camera->setBlendRate(100.0f);
            }
            gPlayer->obj->obj->setAnim(0x14);
            LevelInfo* level = (LevelInfo*)sub->unk5DC;
            u8 track = level->pickRandomEntry();
            sub->currentSong = track;
            if (sub->unk168 == 0) {
                gMusicPlayer->play(track, 1);
            }
            if (level->kind == 3) {
                MusicPlayer_SetTempoFlag(gMusicPlayer, 1);
            }
        }
        if (unk78 < 4) {
            gPlayer->obj->obj->update(dt);
        }
        if (unk7C > 750) {
            switch (unk78++) {
            case 2:
                gPlayer->obj->obj->animEntity->playAnim(9, 400, 0.0f, 1, 1, 1);
            case 1:
                gObjectNameTable->find("DUMY")->playSound(0xEE);
            case 0:
                unk7C = 0;
                break;
            case 3: {
                gObjectNameTable->find("DUMY")->playSound(0xEF);
                unk7C = 0;
                gChaseCamera->setBlendRate(100.0f);
                GameSubContext* s = gGameSubContext;
                LevelInfo* level = (LevelInfo*)s->unk5DC;
                s->currentSong = (u8)level->pickRandomEntry();
                gRoundClock->setPaused(0);
                gInputRouter->replayPlayerInput();
                if (level->kind != 7) {
                    Vec3f motion;
                    Vec3f dir;
                    Vec3f up;
                    f32 speed;
                    gPlayer->enterBehavior(0x34);
                    gPlayer->getMotion(&motion, &speed);
                    gPlayer->getOrientation(&dir, &up);
                    motion.x = dir.x * 15.0f;
                    motion.y = dir.y * 15.0f;
                    motion.z = dir.z * 15.0f;
                    speed = 15.0f;
                    gPlayer->setMotion(&motion, 15.0f);
                }
                break;
            }
            case 4:
                unk74 = 0;
                break;
            }
        }
        unk7C += dt;
    }
    gObjectNameTable->find("SPNP")->advance(dt);
    if (gGameSettings->unkA8 != 0) {
        s32 off = FALSE;
        if (gGameSettings->unkB0 == 0 || gGameSettings->unkAC == 0) {
            off = TRUE;
        }
        if (!off && gGameSettings->unkBC == 0) {
            sHintIdleTime += dt;
            if (sHintIdleTime >= 6000 && gRoundClock->running != 0) {
                gTutorial->startStep(0x10);
                sHintIdleTime = 0;
            }
        }
    }
}
#else
INCLUDE_ASM("src/seg2/ui_manager", updateIntro__9UiManagerUl);
#endif

// vfunc4: updates the shown elements, the timer, the result screen and the round's intro.
void UiManager::update(s32 dt) {
    u32 i;
    for (i = 0; i < count; i++) {
        GameObject* e = items[i];
        if (e->flags & 1) {
            e->advance(dt);
        }
    }
    if (dt < timer) {
        timer -= dt;
    } else {
        timer = 0;
    }
    s32 round = FALSE;
    if (gGameSubContext->getState() == 4) {
        round = TRUE;
    } else if (gGameSubContext->getState() == 5) {
        round = TRUE;
    }
    if (round) {
        gRouteMap->update(dt);
    }
    if (unk70 == 0) {
        updateIntro(dt);
    }
}

// The result code of the action whose element is `e` (0: none).
s32 UiManager::findResult(UiElement* e) {
    UiManager_Action* a;
    s32 i;
    for (i = 0, a = gFrontEndActions; i < actionCounts[0]; i++, a++) {
        if (e == a->element) {
            return a->result;
        }
    }
    for (i = 0, a = gLevelActions; i < actionCounts[1]; i++, a++) {
        if (e == a->element) {
            return a->result;
        }
    }
    for (i = 0, a = gPreGameActions; i < actionCounts[2]; i++, a++) {
        if (e == a->element) {
            return a->result;
        }
    }
    for (i = 0, a = gCinemaActions; i < actionCounts[3]; i++, a++) {
        if (e == a->element) {
            return a->result;
        }
    }
    for (i = 0, a = gPaperActions; i < actionCounts[4]; i++, a++) {
        if (e == a->element) {
            return a->result;
        }
    }
    for (i = 0, a = gPakCheckActions; i < actionCounts[5]; i++, a++) {
        if (e == a->element) {
            return a->result;
        }
    }
    return 0;
}

#ifdef NON_MATCHING
// differs: draft: the focus moves are shared in the ROM
// Moves the focus to link `slot` of the focused element, if it has one.
static inline s32 focusLink(UiManager* ui, s32 slot) {
    UiElement* next = ui->focus->getLink(slot);
    if (next != NULL) {
        ui->focus->focusOut();
        next->focusIn();
        ui->focus = next;
        return TRUE;
    }
    return FALSE;
}

// Routes a pad action to the focused element: up/down (through a list item's list, link 8)
// and left/right move the focus along links 4..7 when the element allows it, 0 selects (the
// result code; link 2 enters the back screen), 19 goes back (link 10, the "back" command 0x59,
// or the screen it came from), the others are the element's release and extra actions.
void UiManager::handleAction(u32 action) {
    UiCmd_ResetIdleTimer(0);
    switch (action) {
    case 5: {
        s32 moved;
        if (focus->isListItem()) {
            moved = focus->getLink(UI_LINK_LIST)->pressUp();
        } else {
            moved = focus->pressUp();
        }
        if (moved) {
            focusLink(this, UI_LINK_UP);
        }
        break;
    }
    case 6:
        focus->releaseUp();
        break;
    case 7: {
        s32 moved;
        if (focus->isListItem()) {
            moved = focus->getLink(UI_LINK_LIST)->pressDown();
        } else {
            moved = focus->pressDown();
        }
        if (moved) {
            focusLink(this, UI_LINK_DOWN);
        }
        break;
    }
    case 8:
        focus->releaseDown();
        break;
    case 11:
        focus->vfunc71();
        break;
    case 13:
        focus->vfunc72();
        break;
    case 15:
        focus->vfunc73();
        break;
    case 17:
        focus->vfunc74();
        break;
    case 3:
        if (focus->pressRight()) {
            focusLink(this, UI_LINK_RIGHT);
        }
        break;
    case 4:
        focus->releaseRight();
        break;
    case 1:
        if (focus->pressLeft()) {
            focusLink(this, UI_LINK_LEFT);
        }
        break;
    case 2:
        focus->releaseLeft();
        break;
    case 0: {
        focus->select();
        result = findResult(focus);
        UiElement* next = focus->getLink(UI_LINK_SELECT);
        if (next != NULL) {
            enterScreen(next);
            next->playSound(0xFF);
        }
        break;
    }
    case 19: {
        UiElement* back = focus->getLink(UI_LINK_BACK);
        if (back != NULL) {
            enterScreen(back);
            back->playSound(0xFF);
            break;
        }
        UiCommandRegistry* events = gUiCommandRegistry;
        if (events->run(focus->getProps()->names[UI_LINK_NAME], UI_EVENT_BACK, 0) == 0) {
            UiElement* screen = gUiManager->screen;
            if (screen->unk150[0] != '\0') {
                UiManager* ui = gUiManager;
                for (UiElement* e = screen; e != NULL; e = e->getLink(UI_LINK_NEXT)) {
                    e->disappear();
                    UiElement* child = e->getLink(UI_LINK_CHILD);
                    if (child != NULL) {
                        ui->hideChain(child);
                    }
                }
                ui->screen = NULL;
                ui->unk70 = 0;
                ui->unk40->setMode(1);
                gUiManager->showScreen(screen->unk150);
            }
        }
        break;
    }
    }
}
#else
INCLUDE_ASM("src/seg2/ui_manager", handleAction__9UiManagerUl);
#endif

// Leaves the shown screen for `next`, remembering the way back.
void UiManager::enterScreen(UiElement* next) {
    UiElement* e;
    next->setCallerName(screen->props->names[0]);
    prevFocus = focus;
    prevScreen = screen;
    if (next->desc->objectClass == 3) {
        ((MenuNameEntry*)next)->setName("");
    }
    for (e = screen; e != NULL; e = e->getLink(UI_LINK_NEXT)) {
        e->disappear();
        UiElement* child = e->getLink(UI_LINK_CHILD);
        if (child != NULL) {
            hideChain(child);
        }
    }
    e = next;
    focus = e;
    screen = e;
    for (; e != NULL; e = e->getLink(UI_LINK_NEXT)) {
        e->focusOut();
        if (e->props->hidden != 0) {
            e->disappear();
        } else {
            e->appear();
        }
        UiElement* child = e->getLink(UI_LINK_CHILD);
        if (child != NULL) {
            showChain(child);
        }
        if (e->isList()) {
            UiScrollList_Relayout(e);
        }
    }
    screen->focusIn();
}

#ifdef NON_MATCHING
// differs: draft: the matrix product is scheduled differently (0x19C vs 0x188)
// Places element `e` at offset (x, y, z) in the frame of `anchor`'s model (its skeleton root,
// 0.1 nearer) and turns it with it.
void UiManager::placeAtPlayer(UiElement* e, GameObject* anchor, f32 x, f32 y, f32 z) {
    Vec3f pos;
    Mat3f rot;
    Vec3f root;
    memset(&pos, 0, sizeof(pos));
    anchor->obj->obj->getSkeletonPos(&root);
    anchor->obj->obj->getRotation(&rot);
    pos.x = x * rot.m[0][0];
    pos.y = x * rot.m[0][1];
    pos.z = x * rot.m[0][2];
    pos.x += y * rot.m[1][0];
    pos.y += y * rot.m[1][1];
    pos.z += y * rot.m[1][2];
    pos.x += z * rot.m[2][0];
    pos.y += z * rot.m[2][1];
    pos.z += z * rot.m[2][2];
    f32 scale = anchor->obj->obj->model->scale;
    pos.x += root.x * scale;
    pos.y += root.y * scale;
    pos.z = pos.z + root.z * scale + 0.1f;
    e->moveTo(&pos, 0);
    e->obj->obj->entity->setRotation(&rot);
}
#else
INCLUDE_ASM("src/seg2/ui_manager", placeAtPlayer__9UiManagerP9UiElementP10GameObjectfff);
#endif

#ifdef NON_MATCHING
// differs: draft: the ROM inlines more of the level tests (0x33C vs 0x46C)
// Back to the level select ("OPSC") after a round: hides the shown screen and focuses the next
// level's sign: the one whose coins opened a bonus level (sound 0xFC), the level the round
// opened (gNextLevelName, sound 0xFC), the next one in the chain if it is open and its target
// not reached, else the round's own level.
void UiManager::showLevelSelect() {
    GameSubContext* sub = gGameSubContext;
    sub->unk178 = 5;
    LevelTable* levels = gLevelTable;
    UiElement* sign = (UiElement*)gObjectNameTable->find(sub->unk110);
    UiElement* next;
    char name[8];
    for (UiElement* e = screen; e != NULL; e = e->getLink(UI_LINK_NEXT)) {
        e->disappear();
        UiElement* child = e->getLink(UI_LINK_CHILD);
        if (child != NULL) {
            hideChain(child);
        }
    }
    screen = NULL;
    unk70 = 0;
    unk40->setMode(1);
    showScreen("OPSC");
    if (sign->getLink(UI_LINK_DOWN) != NULL) {
        s32 coins = FALSE;
        if ((s8)sub->countLevelFlags((u8)sub->levelIndex) >= 3) {
            coins = *(u8*)&sub->pad15C < (s8)sub->countLevelFlags((u8)sub->levelIndex);
        }
        if (coins) {
            next = sign->getLink(UI_LINK_DOWN);
            next->playSound(0xFC);
            sub->unk5F8 = 0;
            focus->focusOut();
            next->focusIn();
            focus = next;
            return;
        }
    }
    if (sign->getLink(UI_LINK_UP) != NULL) {
        sub->unk5F8 = 0;
        next = sign->getLink(UI_LINK_UP);
    } else {
        UiElement* right = sign->getLink(UI_LINK_RIGHT);
        if (right == NULL) {
            next = (UiElement*)gObjectNameTable->find(sub->unk110);
        } else {
            u8 opened = gNextLevelIndex;
            s32 open = gLevelTable->isAllowedAtDifficulty(opened) != 0;
            if (gGameSubContext->unk24[opened] == 0) {
                open = FALSE;
            }
            if (!gLevelTable->isLevelOpen(opened)) {
                open = FALSE;
            }
            if (open && D_8012795C == 0) {
                next = (UiElement*)gObjectNameTable->find(gNextLevelName);
                next->playSound(0xFC);
                sub->unk5F8 = 0;
                focus->focusOut();
                next->focusIn();
                focus = next;
                return;
            }
            Name8_Copy(name, ((ObjectRecord_Props4*)right->props)->level);
            u8 index = levels->findIndex(name);
            LevelInfo* info = levels->find(name);
            s32 playable = gLevelTable->isAllowedAtDifficulty(index) != 0;
            if (gGameSubContext->unk24[index] == 0) {
                playable = FALSE;
            }
            if (!gLevelTable->isLevelOpen(index)) {
                playable = FALSE;
            }
            if (playable && !levels->isTargetReached(index) && info->kind != 7) {
                sub->unk5F8 = 0;
                focus->focusOut();
                right->focusIn();
                focus = right;
                return;
            }
            next = (UiElement*)gObjectNameTable->find(sub->unk110);
        }
    }
    focus->focusOut();
    next->focusIn();
    focus = next;
}
#else
INCLUDE_ASM("src/seg2/ui_manager", showLevelSelect__9UiManager);
#endif

// Shows a trick's score text, for 3/2/1 s by difficulty (NULL: none).
void UiManager::setTrickScore(const char* text) {
    if (text == NULL) {
        unkAA[0] = '\0';
        return;
    }
    strcpy(unkAA, text);
    switch (gGameSettings->difficulty) {
    case 0:
        timer = 3000;
        break;
    case 1:
        timer = 2000;
        break;
    case 2:
        timer = 1000;
        break;
    }
    gRoundHud->offsetScoreText();
}

void UiManager::setTrickPoints(const char* text) {
    if (text == NULL) {
        unk9E[0] = '\0';
        return;
    }
    gRoundHud->offsetSubText();
    strcpy(unk9E, text);
    timer = 3000;
}

void UiManager::setTrickName(const char* text) {
    if (text == NULL) {
        unk80[0] = '\0';
        return;
    }
    strcpy(unk80, text);
    timer = 3000;
}

// Whether level `level` can be played (unlocked, reached and available).
static inline LevelTable* levelTable() {
    return gLevelTable;
}

s32 UiManager::isLevelPlayable(u8 level) {
    LevelTable* levels = levelTable();
    GameSubContext* sub = gGameSubContext;
    s32 ok = levels->isAllowedAtDifficulty(level) != 0;
    if (sub->unk24[level] == 0) {
        ok = FALSE;
    }
    if (!levels->isLevelOpen(level)) {
        ok = FALSE;
    }
    return ok;
}

// Goes back to the level select, focusing the element the manager kept (unk5C).
void UiManager::returnToLevelSelect() {
    UiElement* e;
    UiElement* keep = gUiManager->unk5C;
    for (e = screen; e != NULL; e = e->getLink(UI_LINK_NEXT)) {
        e->disappear();
        UiElement* child = e->getLink(UI_LINK_CHILD);
        if (child != NULL) {
            hideChain(child);
        }
    }
    screen = NULL;
    unk70 = 0;
    unk40->setMode(1);
    showScreen(D_800B6590);
    focus->focusOut();
    keep->focusIn();
    focus = keep;
}

#ifdef NON_MATCHING
// differs: matches; its "TIME" is updateIntro's literal, which asm keeps
// TIME's block type is not known: a word at 0x54 (types 3, 5 and 6 have one; read as 3).
s32 UiManager::getTimeValue() {
    return ((ObjectRecord_Props3*)gObjectNameTable->find("TIME")->props)->rowSpacing;
}
#else
INCLUDE_ASM("src/seg2/ui_manager", getTimeValue__9UiManager);
#endif

#ifdef NON_MATCHING
// differs: matches; its "TIME" is updateIntro's literal, which asm keeps
// TIME's block type is not known: a word at 0x54 (types 3, 5 and 6 have one; read as 3).
void UiManager::setTimeValue(s32 value) {
    ((ObjectRecord_Props3*)gObjectNameTable->find("TIME")->props)->rowSpacing = value;
}
#else
INCLUDE_ASM("src/seg2/ui_manager", setTimeValue__9UiManagerl);
#endif

// vfunc6.
void UiManager::startObjects() {
    u32 i = 0;
    while (i < count) {
        GameObject* e = items[i];
        i++;
        e->startObject();
    }
    if (gGameSubContext->getState() == 5) {
        hud->findElements();
    }
}

u32 UiManager::getHouseCount(const char* level) {
    return gRoute->getCount();
}

UiElement* UiManager::getChild(UiElement* e) {
    return e->getLink(UI_LINK_CHILD);
}

UiElement* UiManager::getList(UiElement* e) {
    return e->getLink(UI_LINK_LIST);
}

void UiManager::enterScreenByName(const char* name) {
    enterScreen((UiElement*)gObjectNameTable->find(name));
}

// Moves the focus to `e`.
void UiManager::moveFocus(UiElement* e) {
    focus->focusOut();
    e->focusIn();
    focus = e;
}

// Hides the shown screen.
void UiManager::hideScreen() {
    UiElement* e;
    for (e = screen; e != NULL; e = e->getLink(UI_LINK_NEXT)) {
        e->disappear();
        UiElement* child = e->getLink(UI_LINK_CHILD);
        if (child != NULL) {
            hideChain(child);
        }
    }
    screen = NULL;
    unk70 = 0;
    unk40->setMode(1);
}

// Shows screen `id` of screen_table's table.
void UiManager::showScreenById(s32 id) {
    showScreen(gScreenTable->getScreenName(id));
}

// Deletes the elements and the HUD.
void UiManager::destroyElements() {
    u32 i;
    for (i = 0; i < count; i++) {
        GameObject* e = items[i];
        e->desc->removeObject(e);
        e->release();
        delete e;
    }
    delete[] items;
    clearItems();
    hud->release();
    delete hud;
}

// Chooses the action table D_80128024.
void UiManager::usePaperActions() {
    UiManager_Action* a = gPaperActions;
    s32 n = 0;
    UiManager_Action* entry = a;
    while (TRUE) {
        s32 result = a->result;
        a++;
        if (result == UI_ACTIONS_END) {
            break;
        }
        n++;
        entry->element = (UiElement*)names->find(entry->name);
        entry++;
    }
    actionCounts[4] = n;
    actionCounts[0] = 0;
    actionCounts[1] = 0;
    actionCounts[2] = 0;
    actionCounts[3] = 0;
    actionCounts[5] = 0;
    result = 0;
}

// Chooses the action table D_80128020.
void UiManager::usePreGameActions() {
    UiManager_Action* a = gPreGameActions;
    s32 n = 0;
    UiManager_Action* entry = a;
    while (TRUE) {
        s32 result = a->result;
        a++;
        if (result == UI_ACTIONS_END) {
            break;
        }
        n++;
        entry->element = (UiElement*)names->find(entry->name);
        entry++;
    }
    actionCounts[2] = n;
    actionCounts[0] = 0;
    actionCounts[1] = 0;
    actionCounts[3] = 0;
    actionCounts[4] = 0;
    actionCounts[5] = 0;
    result = 0;
}

// Chooses the action table D_80128028.
void UiManager::usePakCheckActions() {
    UiManager_Action* a = gPakCheckActions;
    s32 n = 0;
    UiManager_Action* entry = a;
    while (TRUE) {
        s32 result = a->result;
        a++;
        if (result == UI_ACTIONS_END) {
            break;
        }
        n++;
        entry->element = (UiElement*)names->find(entry->name);
        entry++;
    }
    actionCounts[5] = n;
    actionCounts[0] = 0;
    actionCounts[1] = 0;
    actionCounts[2] = 0;
    actionCounts[4] = 0;
    result = 0;
}

// Chooses the action table D_8012801C.
void UiManager::useCinemaActions() {
    UiManager_Action* a = gCinemaActions;
    s32 n = 0;
    UiManager_Action* entry = a;
    while (TRUE) {
        s32 result = a->result;
        a++;
        if (result == UI_ACTIONS_END) {
            break;
        }
        n++;
        entry->element = (UiElement*)names->find(entry->name);
        entry++;
    }
    actionCounts[3] = n;
    actionCounts[0] = 0;
    actionCounts[1] = 0;
    actionCounts[2] = 0;
    actionCounts[4] = 0;
    actionCounts[5] = 0;
    result = 0;
}

// Chooses the action table D_80128018.
void UiManager::useLevelActions() {
    UiManager_Action* a = gLevelActions;
    s32 n = 0;
    UiManager_Action* entry = a;
    while (TRUE) {
        s32 result = a->result;
        a++;
        if (result == UI_ACTIONS_END) {
            break;
        }
        n++;
        entry->element = (UiElement*)names->find(entry->name);
        entry++;
    }
    actionCounts[0] = 0;
    actionCounts[1] = n;
    actionCounts[2] = 0;
    actionCounts[3] = 0;
    actionCounts[4] = 0;
    result = 0;
}

// Chooses the action table D_80128014.
void UiManager::useFrontEndActions() {
    UiManager_Action* a = gFrontEndActions;
    s32 n = 0;
    UiManager_Action* entry = a;
    while (TRUE) {
        s32 result = a->result;
        a++;
        if (result == UI_ACTIONS_END) {
            break;
        }
        n++;
        entry->element = (UiElement*)names->find(entry->name);
        entry++;
    }
    actionCounts[0] = n;
    actionCounts[1] = 0;
    actionCounts[2] = 0;
    actionCounts[3] = 0;
    actionCounts[4] = 0;
    result = 0;
}

void UiManager::setup() {
    unk7C = -750;
    InputRouter* d = gInputRouter;
    bindWorld();
    unk6C = -1;
    screen = NULL;
    focus = NULL;
    prevFocus = NULL;
    prevScreen = NULL;
    unk60 = 0;
    unk64 = 0;
    unk68 = 0;
    unk70 = 0;
    unkB0 = 0;
    unkB4 = 0;
    unkBC = 1;
    unkB8 = 0;
    unkC0 = 0;
    unk74 = 0;
    unk78 = 0;
    unkC4 = 0;
    unk40 = d;
    names = gObjectNameTable;
    hud = new RoundHud;
    hud->initHouseCount();
}

GameObject* UiManager::findElement(const char* name) {
    return names->find(name);
}

// Hides the shown screen's elements.
void UiManager::hideScreenElements() {
    UiElement* e;
    for (e = screen; e != NULL; e = e->getLink(UI_LINK_NEXT)) {
        e->disappear();
        UiElement* child = e->getLink(UI_LINK_CHILD);
        if (child != NULL) {
            hideChain(child);
        }
    }
}

// Hides `e`, the elements after it and their groups.
void UiManager::hideChain(UiElement* e) {
    for (; e != NULL; e = e->getLink(UI_LINK_NEXT)) {
        e->disappear();
        UiElement* child = e->getLink(UI_LINK_CHILD);
        if (child != NULL) {
            hideChain(child);
        }
    }
}

void UiManager::hideElement(GameObject* e) {
    e->disappear();
}

// Shows the screen's elements again and focuses its first.
void UiManager::reshowScreen() {
    UiElement* e;
    for (e = screen; e != NULL; e = e->getLink(UI_LINK_NEXT)) {
        e->focusOut();
        if (e->props->hidden != 0) {
            e->disappear();
        } else {
            e->appear();
        }
        UiElement* child = e->getLink(UI_LINK_CHILD);
        if (child != NULL) {
            showChain(child);
        }
        if (e->isList()) {
            UiScrollList_Relayout(e);
        }
    }
    screen->focusIn();
}

// Shows `e`, the elements after it and their groups.
void UiManager::showChain(UiElement* e) {
    for (; e != NULL; e = e->getLink(UI_LINK_NEXT)) {
        e->focusOut();
        if (e->props->hidden != 0) {
            e->disappear();
        } else {
            e->appear();
        }
        UiElement* child = e->getLink(UI_LINK_CHILD);
        if (child != NULL) {
            showChain(child);
        }
        if (e->isList()) {
            UiScrollList_Relayout(e);
        }
    }
}

void UiManager::showElement(UiElement* e) {
    e->focusOut();
    if (e->props->hidden != 0) {
        e->disappear();
    } else {
        e->appear();
    }
}

// Deletes element `e`.
void UiManager::destroyElement(GameObject* e) {
    e->desc->removeObject(e);
    e->release();
    delete e;
}

// Registers an element under its record's name, hidden (addElement, inlined).
static inline void registerElement(ObjectRecord* desc, UiElement* e) {
    if (desc->props != NULL) {
        gObjectNameTable->add(desc->props->names[0], e);
        e->disappear();
    }
}

// Makes a model item (ui_model_item) for record `desc`.
UiElement* UiManager::makeModelItem(ObjectRecord* desc) {
    WorldObject* obj = unk18->createAnim(desc->desc, desc->variant);
    UiModelItem* e = new UiModelItem;
    e->GameObject::setWorldObject(obj);
    registerElement(desc, e);
    return e;
}

// Registers an element under its record's name, hidden.
void UiManager::addElement(ObjectRecord* desc, UiElement* e) {
    registerElement(desc, e);
}

// Makes a name-entry field or key (MenuNameEntry) for `desc`.
UiElement* UiManager::makeNameEntry(ObjectRecord* desc) {
    WorldObject* model = unk18->createAnim(desc->desc, desc->variant);
    MenuNameEntry* e = new MenuNameEntry;
    e->GameObject::setWorldObject(model);
    addElement(desc, e);
    return e;
}

// Makes a slider (UiVerticalSlider) for `desc`.
UiElement* UiManager::makeSlider(ObjectRecord* desc) {
    WorldObject* model = unk18->createAnim(desc->desc, desc->variant);
    UiVerticalSlider* e = new UiVerticalSlider;
    e->GameObject::setWorldObject(model);
    addElement(desc, e);
    return e;
}

// Makes a sound slider (SoundMenuSlider) for `desc`.
UiElement* UiManager::makeSoundSlider(ObjectRecord* desc) {
    WorldObject* model = unk18->createAnim(desc->desc, desc->variant);
    SoundMenuSlider* e = new SoundMenuSlider;
    e->GameObject::setWorldObject(model);
    addElement(desc, e);
    return e;
}

// Makes an option item (ui_option_item) for record `desc`.
UiElement* UiManager::makeOptionItem(ObjectRecord* desc) {
    WorldObject* obj = unk18->createAnim(desc->desc, desc->variant);
    UiOptionItem* e = new UiOptionItem;
    e->GameObject::setWorldObject(obj);
    addElement(desc, e);
    return e;
}

// Makes a level sign (LevelSign) for `desc`.
UiElement* UiManager::makeLevelSign(ObjectRecord* desc) {
    WorldObject* model = unk18->createAnim(desc->desc, desc->variant);
    LevelSign* e = new LevelSign;
    e->GameObject::setWorldObject(model);
    addElement(desc, e);
    return e;
}

// Makes a backdrop element (ui_background_item) for record `desc`.
UiElement* UiManager::func_800DF504(ObjectRecord* desc) {
    WorldObject* obj = unk18->createAnim(desc->desc, desc->variant);
    Unk_800B5968* e = new Unk_800B5968;
    e->GameObject::setWorldObject(obj);
    addElement(desc, e);
    return e;
}

// Makes scrolling lines (MenuTextScroller) for `desc`.
UiElement* UiManager::makeScrollLines(ObjectRecord* desc) {
    WorldObject* model = unk18->createAnim(desc->desc, desc->variant);
    MenuTextScroller* e = new MenuTextScroller;
    e->GameObject::setWorldObject(model);
    addElement(desc, e);
    return e;
}

// Makes the title screen's camera flight (ui_title_screen) for record `desc`.
UiElement* UiManager::makeTitleFlight(ObjectRecord* desc) {
    WorldObject* obj = unk18->createAnim(desc->desc, desc->variant);
    UiTitleScreen* e = new UiTitleScreen;
    e->GameObject::setWorldObject(obj);
    addElement(desc, e);
    return e;
}

// Makes the Controller Pak menu (controller_pak_menu) for record `desc`.
UiElement* UiManager::makePakMenu(ObjectRecord* desc) {
    WorldObject* obj = unk18->createAnim(desc->desc, desc->variant);
    ControllerPakMenu* e = new ControllerPakMenu;
    e->GameObject::setWorldObject(obj);
    addElement(desc, e);
    return e;
}

// Makes a caption (ui_caption) for record `desc`.
UiElement* UiManager::makeCaption(ObjectRecord* desc) {
    WorldObject* obj = unk18->createAnim(desc->desc, desc->variant);
    UiCaption* e = new UiCaption;
    e->GameObject::setWorldObject(obj);
    addElement(desc, e);
    return e;
}

// Makes the results screen (ui_round_results) for record `desc`.
UiElement* UiManager::makeResults(ObjectRecord* desc) {
    WorldObject* obj = unk18->createAnim(desc->desc, desc->variant);
    UiRoundResults* e = new UiRoundResults;
    e->GameObject::setWorldObject(obj);
    addElement(desc, e);
    return e;
}

// Makes the level intro (ui_level_intro) for record `desc`.
UiElement* UiManager::makeLevelIntro(ObjectRecord* desc) {
    WorldObject* obj = unk18->createAnim(desc->desc, desc->variant);
    UiLevelIntro* e = new UiLevelIntro;
    e->GameObject::setWorldObject(obj);
    addElement(desc, e);
    return e;
}

// Makes the scrolling caption list (ui_scroll_list) for record `desc`.
UiElement* UiManager::makeCaptionList(ObjectRecord* desc) {
    WorldObject* obj = unk18->createAnim(desc->desc, desc->variant);
    UiScrollList* e = new UiScrollList;
    e->GameObject::setWorldObject(obj);
    addElement(desc, e);
    return e;
}

// Makes a command button (ui_command_item); its model is variant 0 for record `desc`.
UiElement* UiManager::makeCommandItem(ObjectRecord* desc) {
    WorldObject* obj = unk18->createAnim(desc->desc, 0);
    UiCommandItem* e = new UiCommandItem;
    e->GameObject::setWorldObject(obj);
    addElement(desc, e);
    return e;
}

// Saves the HUD camera's orientation, far clip and position.
void UiManager::saveCamera() {
    N64Camera* camera = gCameraRig->unkC;
    camera->node->getForwardUp(&camForward.x, &camUp.x);
    camFar = camera->farClip;
    camera->node->getPosition(&camPos.x);
}

INCLUDE_RODATA("src/seg2/ui_manager", _vt.9UiManager);

UiManager::~UiManager() {
    gUiManager = NULL;
}

UiManager::UiManager() {
    gUiManager = this;
    unk20 = 0;
    actionCounts[0] = 0;
    actionCounts[1] = 0;
    actionCounts[2] = 0;
    actionCounts[3] = 0;
    actionCounts[5] = 0;
    unk5C = NULL;
    unkC8 = 0;
    unk80[0] = '\0';
    unk9E[0] = '\0';
    unkAA[0] = '\0';
#if defined(VERSION_PAL)
    timer = 1000;
    unk12C = 0;
#else
    timer = 1000;
#endif
}

#if defined(VERSION_PAL)
s32 UiManager::func_pal_800DFCAC() {
    return unk12C;
}

void UiManager::func_pal_800DFCB8(s32 value) {
    unk12C = value;
}

#endif
void UiManager::setResult(s32 value) {
    result = value;
}

UiElement* UiManager::getKeptFocus() {
    return unk5C;
}

char* UiManager::getScoreNoteText() {
    return unkD6;
}

char* UiManager::getScoreNoteTitle() {
    return unkCC;
}

s32 UiManager::isScoreNoteShown() {
    return unkC8;
}

s32 UiManager::isMapShown() {
    return unkC4;
}

s32 UiManager::getIntroStep() {
    return unk78;
}

char* UiManager::getTrickScore() {
    return unkAA;
}

char* UiManager::getTrickPoints() {
    return unk9E;
}

char* UiManager::getTrickName() {
    return unk80;
}

s32 UiManager::isIntroRunning() {
    return unk74;
}

s32 UiManager::func_800DFB48() {
    return unk6C;
}

UiElement* UiManager::getPrevScreen() {
    return prevScreen;
}

UiElement* UiManager::getPrevFocus() {
    return prevFocus;
}

s32 UiManager::func_800DFB6C() {
    return unkBC;
}

s32 UiManager::func_800DFB78() {
    return unk60;
}

s32 UiManager::isPaused() {
    return unkB4;
}

s32 UiManager::isScreenShown() {
    return unk70;
}

s32 UiManager::isTrickShown() {
    return timer > 0;
}

f32 UiManager::func_800DFBA8() {
    return unk68;
}

void UiManager::setKeptFocus(UiElement* e) {
    unk5C = e;
}

void UiManager::clearTrick() {
    timer = 0;
}

void UiManager::setScoreNoteText(const char* text) {
    strcpy(unkD6, text);
    unkC8 = 1;
}

void UiManager::setScoreNoteTitle(const char* text) {
    strcpy(unkCC, text);
    unkC8 = 1;
}

void UiManager::setScoreNoteShown(s32 value) {
    unkC8 = value;
}

void UiManager::setMapShown(s32 value) {
    unkC4 = value;
}

void UiManager::setIntroStep(s32 value) {
    unk78 = value;
}

void UiManager::setIntroRunning(s32 value) {
    unk74 = value;
}

void UiManager::setPrevScreen(UiElement* e) {
    prevScreen = e;
}

void UiManager::setPrevFocus(UiElement* e) {
    prevFocus = e;
}

void UiManager::func_800DFC54(s32 value) {
    unkBC = value;
}

void UiManager::func_800DFC5C(s32 value) {
    unk60 = value;
}

void UiManager::func_800DFC64(s32 value) {
    unk6C = value;
}

void UiManager::setPaused(s32 value) {
    unkB4 = value;
}

void UiManager::setScreenShown(s32 value) {
    unk70 = value;
}

void UiManager::func_800DFC7C(s32 value) {
    unkB0 = value;
}

void UiManager::func_800DFC84(s32 value) {
    unkB8 = value;
}

void UiManager::func_800DFC8C(f32 value) {
    unk68 = value;
}

void UiManager::setFocus(UiElement* e) {
    focus = e;
}

UiElement* UiManager::getFocus() {
    return focus;
}

UiElement* UiManager::getScreen() {
    return screen;
}

UiManager* UiManager::getInstance() {
    return gUiManager;
}
