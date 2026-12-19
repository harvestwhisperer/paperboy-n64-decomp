#include "common.h"
#include "types/round_clock.h"
#include "types/game.h"
#include "types/gol_stream.h"
#include "src/main/music_player.h"
#include "src/seg2/message_dispatcher.h"
#include "src/seg2/level_table.h"
#include "src/seg2/game_settings.h"
#include "src/seg2/round_clock.h"
#include "src/seg2/ui_commands.h"
#include "src/seg2/headline_db.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/route_map.h"
#include "src/seg2/pak_save_menu.h"
#include "src/seg2/cheat_codes.h"
#include "src/seg2/player.h"
#include "ids/sounds.h"

GameSubContext* gGameSubContext = NULL;

static inline Player* player() {
    return gPlayer;
}

static inline MusicPlayer* musicPlayer() {
    return gMusicPlayer;
}

static inline RoundHud* roundHud() {
    return gRoundHud;
}

static inline LevelTable* levelTable() {
    return gLevelTable;
}

// The medal of a level: 0 none, 1 bronze, 2 silver, 3 gold.
static inline s32 medalOf(LevelRecord* rec) {
    return rec->unk140;
}

static inline s32 hitTimer(Player* p) {
    return p->unk1D8;
}

GameSubContext::GameSubContext() {
    unk0 = 7;
    unk4 = 7;
    unk8 = 0;
    unkC = 0;
    unk10 = 0;
    unk14 = 0;
    unk1C = 0;
    unk20 = 0;
    unk94 = 0;
    unk98 = NULL;
    unk9C = 0;
    unkA0 = 0;
    unkA4 = 0;
    unkAC = 0;
    unkC4 = 0;
    unkD8 = 0;
    unkDC = 0;
    unkE0 = 0;
    levelIndex = 1;
    unkE8 = 1;
    unkEC = 1;
    currentSong = 0;
    unkF4 = 0;
    unkF8 = 0;
    unk100 = 0;
    unk11C = 1;
    unk120 = 0;
    unk124 = 0;
    unk128 = 0;
    unk130 = 0;
    unk134 = 1;
    unk138 = 1;
    unk13C = 0;
    unk154 = 1;
    unk5B0 = 1;
    unk5D0 = -1;
    unk5EC = -1;
    gGameSubContext = this;
    unkFF = 0x64;
    unk158 = 0;
    unk160 = 0;
    unk178 = 0;
    unk5B4 = 0;
    unk5B8 = 0;
    unk5BC = 0;
    unk5C0 = 0;
    unk5C4 = 0;
    unk5C8 = 0;
    unk5CC = 0;
    unk5D4 = 0;
    unk5D8 = 0;
    unk5DC = 0;
    unk5E0 = 0;
    unk5E4 = 0;
    unk5E8 = 0;
    unk5F8 = 0;
    unkFD = 3;
    resetHealth();
    resetLives();
    unk188 = 0;
    unk18C.clear();
    unk1A4.clear();
    strcpy(unk1B0, "TITLES");
    strcpy(unk110, "NULL");
    unk140[0] = 0;
}

GameSubContext::~GameSubContext() {
    gGameSubContext = NULL;
}

void GameSubContext::resetProgress() {
    delete[] unk98;
    unk98 = new LevelRecord[0x1C];
    u8 j = 0;
    while (1) {
        if (j >= 0x1C)
            break;
        unkA8->unk20[j] = 0;
        j++;
    }
    resetUnlockedLevels();
    updateUnlockedLevels();
    unkA8->unk90.clear();
    GameSettings* d = gGameSettings;
    d->setGirl(0);
    d->applyCharacterAnims();
    d->setDifficulty(0);
    d->setName("PLAYER");
    d->setCameraZoom(0, -1);
    d->unk1E = 0x2D;
    d->unk1D = 0x32;
    gHeadlineDb->resetUsed();
}

void GameSubContext::init() {
    unk98 = new LevelRecord[0x1C];
    unk108 = 1;
    unk10C = 0;
    unkA8 = new GameSettings();
    char* filename = "\\GameData\\nothing.txt";
    GolFile sp10;
    if (GolStream::findFile(filename) != 8) {
        sp10.open(filename, 0x8A, 0x20);
        sp10.read(unk140, 0xC);
        sp10.close();
        for (s32 i = 0; i < 0xC; i++) {
            if (unk140[i] == 0)
                break;
            if (unk140[i] == '/') {
                unk140[i] = '-';
            }
        }
    }
    for (u8 j = 0; j < 0x1C; j++) {
        unk24[j] = 0;
    }
    unk24[0] = 1;
    unk24[1] = 1;
    unk24[3] = 1;
}

void GameSubContext::createHelpers() {
    if (unk9C == NULL) {
        unk9C = new CheatCodes();
        unk9C->init();
    }
    if (unkA0 == NULL) {
        unkA0 = new PakSaveMenu();
        unkA0->init();
    }
    DirectoryStack* tmp = new DirectoryStack();
    tmp->set("GAMEDATA");
    if (unkA4 == NULL) {
        unkA4 = new HeadlineDb();
        unkA4->load();
    }
    tmp->clear();
    delete tmp;
    if (unkAC == NULL) {
        unkAC = new RouteMap();
        RouteMap_Init(unkAC);
    }
}

u32 GameSubContext::getScoreTotal() {
    LevelTable* tbl = levelTable();
    u32 acc = 0;
    u32 i = 0;
    while (1) {
        if (i >= 0x1C)
            break;
        LevelInfo* entry = tbl->levels[i];
        s32 a = unk98[i].getSubscriberCount();
        if (a == 0 && unk24[(u8)i] != 0) {
            a = entry->startSubscribers;
        }
        if (i == 0)
            a = 0;
        acc += a;
        s32 vv = medalOf(&unk98[i]);
        if (vv != 1) {
            if (vv >= 2) {
                if (vv != 2) {
                    if (vv == 3) {
                        acc += 3;
                        goto count_done;
                    }
                } else {
                    acc += 2;
                    goto count_done;
                }
            }
        } else {
            acc += 1;
        count_done:;
        }
        i++;
    }
    return acc;
}

void GameSubContext::takeDamage(s32 arg1) {
    s32 skip = 0;
    if (player()->isFast() != 0 || gCheatCodes->invinc != 0) {
        skip = 1;
    }
    if (skip == 0 && hitTimer(player()) == 0) {
        s32 cap = unkFF;
        if (cap < 0) {
            cap += 3;
        }
        if ((cap >> 2) >= unkFE) {
            MusicPlayer_SetTempoFlag(musicPlayer(), 8);
        }
        if (unkFE > 0) {
            unkFE = unkFE - arg1;
            if (unkFE <= 0) {
                unkFE = 0;
                killPlayer();
            }
            roundHud()->setBar(unkFE, unkFF, "IHLT");
        }
    }
}

void GameSubContext::updateUnlockedLevels() {
    s32 s5 = gGameSubContext->unk120;
    LevelTable* tbl = gLevelTable;
    unk94 = 0;
    u8 i = 0;
    while (1) {
        if (i >= 0x1C)
            break;
        LevelInfo* entry = tbl->levels[i];
        s32 count = 0;
        s32 newState = 1;
        switch (entry->kind) {
            default: {
                s32 vv = unk98[i].unk140;
                if (vv != 1) {
                    if (vv >= 2) {
                        if (vv != 2) {
                            if (vv == 3) {
                                goto set_count_3;
                            }
                        } else {
                            count = 2;
                            goto count_matched;
                        }
                    }
                } else {
                    count = 1;
                    goto count_matched;
                }
                goto count_unmatched;
            set_count_3:
                count = 3;
            count_matched:
            count_unmatched:
                if (i == 0) {
                    newState = 1;
                } else {
                    u8 prev = i - 1;
                    u8 bits = unk98[prev].unk13C;
                    s32 pop = 0;
                    s32 k = 0;
                    do {
                        if ((bits >> k) & 1)
                            pop++;
                        k++;
                    } while ((u8)k < 8);
                    if ((pop << 24) > 0x02000000) {
                        newState = 1;
                    } else {
                        newState = 0;
                    }
                }
                break;
            }
            case 0:
            case 7:
                if (i == 1 && unk98[1].getSubscriberCount() == 0) {
                    count = entry->startSubscribers;
                } else if (i == 3 && unk98[3].getSubscriberCount() == 0) {
                    count = entry->startSubscribers;
                } else {
                    count = unk98[i].countSubscribers();
                }
                if (count == 0) {
                    if (!(unk94 < entry->getUnlockScore() && !s5)) {
                        count = entry->startSubscribers;
                    } else {
                        newState = 0;
                    }
                }
                break;
        }
        if (unk24[i] != 0)
            newState = 1;
        if (s5 != 0)
            newState = 1;
        unk24[i] = newState;
        unk94 += count;
        i++;
    }
}

void GameSubContext::destroy() {
    delete[] unk98;
    unk9C->release();
    delete unk9C;
    unkA0->shutdown();
    delete unkA0;
    unkA4->freeLists();
    delete unkA4;
    delete unkA8;
    RouteMap_Release(unkAC);
    delete unkAC;
}

u8 GameSubContext::countLevelFlags(u8 idx) {
    u8 bits = unk98[idx].unk13C;
    u8 count = 0;
    for (u8 i = 0; i < 8; i++) {
        if ((bits >> i) & 1) {
            count++;
        }
    }
    return count;
}

void GameSubContext::setHelpPage(s32 val) {
    unk158 = val;
}

void GameSubContext::addHealth(s32 delta) {
    s32 cap = unkFF;
    unkFE = unkFE + delta;
    if (cap < 0) {
        cap += 3;
    }
    if (unkFE > (cap >> 2)) {
        MusicPlayer_ClearTempoFlag(gMusicPlayer, 8);
    }
    if (unkFE > unkFF) {
        unkFE = unkFF;
    }
    gRoundHud->setBar(unkFE, unkFF, "IHLT");
}

void GameSubContext::resetHealth() {
    unkFE = unkFF;
}

void GameSubContext::resetLives() {
    unkFC = unkFD;
}

void GameSubContext::addLife() {
    unkFC = unkFC + 1;
}

void GameSubContext::addLives(s32 delta) {
    unkFC = unkFC + delta;
}

void GameSubContext::killPlayer() {
    Player* obj = gPlayer;
    obj->playSound(S_DIE);
    obj->crash(obj);
    DispatchMessage p(obj, obj, 0x2E);
    MessageDispatcher* arg1 = gMessageDispatcher;
    arg1->send(p, 1);
    if (unk104 != 0) {
        gRoundClock->endRound();
    }
}

s32 GameSubContext::testLevelFlagAt(s8 bit, s8 idx) {
    return unk98[idx].unk13C & (1 << bit);
}

s32 GameSubContext::testLevelFlag(s8 bit) {
    return unk98[levelIndex].unk13C & (1 << bit);
}

void GameSubContext::setLevelFlag(s8 bit) {
    if (unk168 == 0 || unk164 == 0) {
        unk98[levelIndex].unk13C |= (1 << bit);
    }
}

void GameSubContext::func_80008CC4() {
    unk10 = 1;
    func_80008C88();
}

void GameSubContext::func_80008CA0() {
    unk14 = 1;
    unk10 = 1;
    func_80008C88();
}

void GameSubContext::func_80008C94() {
    unk10 = unk14;
}

void GameSubContext::func_80008C88() {
    unk20 = 1;
}

void GameSubContext::setNextState(s32 val) {
    unk4 = val;
}

s32 GameSubContext::getState() {
    return unk0;
}

s32 GameSubContext::getNextState() {
    return unk4;
}

void GameSubContext::advanceState() {
    s32 tmp = unk4;
    unk4 = 0;
    unk0 = tmp;
}

void GameSubContext::finishLevel() {
    if (levelIndex == 0x1B && gLevelTable->isGoalMet() != 0 && unk5B4 == 0) {
        unk4 = 6;
        unk5B0 = 1;
        const char* name = "GAMEEND";
        strcpy(unk1B0, name);
        unk178 = 4;
    } else {
        unk4 = 1;
    }
    unk100 = 1;
}

void GameSubContext::resetUnlockedLevels() {
    s8 i;
    for (i = 0; i < 0x1C; i++) {
        unk24[i] = 0;
    }
    unk24[0] = 1;
    unk24[1] = 1;
    unk24[3] = 1;
}
