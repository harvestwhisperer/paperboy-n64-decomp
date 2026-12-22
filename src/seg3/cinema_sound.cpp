#include "common.h"
#include "types/cinema_sound.h"
#include "types/cinema_scene.h"
#include "types/gol_file_parser.h"
#include "types/audio.h"
#include "types/mus_sound_voice.h"
#include "ids/tokens/ceb.h"

// Starts the effect on a voice of the bank.
void CinemaSound::begin() {
    if (voice == NULL) {
        voice = bank->createVoice(effect);
        voice->setVolume(volume);
        voice->setPan(pan);
        voice->setPitch(pitch);
        voice->setPriority(priority);
        voice->start(loop);
    }
}

s32 CinemaSound::hasBank() {
    return bank != NULL;
}

CinemaSound::CinemaSound() {
    initSound();
}

void CinemaSound::initSound() {
    bank = NULL;
    voice = NULL;
    priority = 0;
    pan = 0.0f;
    loop = 0;
    effect = 0;
    volume = 1.0f;
    pitch = 1.0f;
}

// Parses the element's block; a sound element needs a bank.
void CinemaSound::parseSound(GolFileParser* parser, CinemaScene* player) {
    s32 token;

    if (bank != NULL) {
        resetSound();
    }
    parser->expectToken(TOKEN_OPEN_BRACE);
    while ((token = parser->nextToken()) != TOKEN_CLOSE_BRACE) {
        if (!parseSoundToken(parser, player, token)) {
            parser->parseError(PARSEERR_SYNTAX);
        }
    }
    if (bank == NULL) {
        parser->parseError(PARSEERR_EXPECTED_KEYWORD);
    }
}

// Parses one of the sound tokens (Effect, Priority, Volume, Pitch, Pan, Loop); FALSE for any
// other.
s32 CinemaSound::parseSoundToken(GolFileParser* parser, CinemaScene* player, s32 token) {
    u32 index;

    switch (token) {
        case CEB_Effect:
            index = parser->readInt();
            if (index >= player->soundBankCount) {
                parser->parseError(PARSEERR_INVALID_VALUE);
            }
            bank = player->soundBanks[index];
            effect = parser->readInt();
            break;
        case CEB_Priority:
            priority = parser->readInt();
            break;
        case CEB_Volume:
            volume = parser->readFloat();
            break;
        case CEB_Pitch:
            pitch = parser->readFloat();
            break;
        case CEB_Pan:
            pan = parser->readFloat();
            break;
        case CEB_Loop:
            loop = 1;
            break;
        default:
            return FALSE;
    }
    return TRUE;
}

void CinemaSound::resetSound() {
    bank = NULL;
    voice = NULL;
    priority = 0;
    pan = 0.0f;
    loop = 0;
    effect = 0;
    volume = 1.0f;
    pitch = 1.0f;
    reset();
}

// Gives the voice back to the bank.
void CinemaSound::stop() {
    if (voice != NULL) {
        bank->destroyVoice(voice);
        voice = NULL;
    }
}

// Stops the element once its voice has finished.
void CinemaSound::update() {
    if (voice != NULL && voice->isPlaying() == 0) {
        stop();
    }
}
