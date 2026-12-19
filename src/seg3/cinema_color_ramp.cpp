#include "common.h"
#include "types/cinema_color_ramp.h"
#include "types/gol_file_parser.h"
#include "types/gol_world_entity.h"
#include "ids/tokens/ceb.h"

CinemaColorRamp::CinemaColorRamp() {
    initRamp();
}

void CinemaColorRamp::initRamp() {
    unk4 = NULL;
    running = FALSE;
    unk18[0] = 0;
    unk18[1] = 0;
    unk18[2] = 0;
    start[0] = 0;
    start[1] = 0;
    start[2] = 0;
    value.x = 0.0f;
    value.y = 0.0f;
    value.z = 0.0f;
    rate.x = 0.0f;
    rate.y = 0.0f;
    rate.z = 0.0f;
}

// Parses the element's block: Constants, StartValues, Rate and the common tokens.
void CinemaColorRamp::parseRamp(GolFileParser* parser, CinemaScene* player) {
    u32 token;

    parser->expectToken(TOKEN_OPEN_BRACE);
    while ((token = parser->nextToken()) != TOKEN_CLOSE_BRACE) {
        switch (token) {
            case CEB_Constants:
                unk18[0] = parser->readInt();
                unk18[1] = parser->readInt();
                unk18[2] = parser->readInt();
                break;
            case CEB_StartValues:
                start[0] = parser->readInt();
                start[1] = parser->readInt();
                start[2] = parser->readInt();
                break;
            case CEB_Rate:
                rate.x = parser->readFloat();
                rate.y = parser->readFloat();
                rate.z = parser->readFloat();
                break;
            default:
                parseModel(parser, player, token);
                break;
        }
    }
}

void CinemaColorRamp::resetRamp() {
    unk4 = NULL;
    running = FALSE;
    unk18[0] = 0;
    unk18[1] = 0;
    unk18[2] = 0;
    start[0] = 0;
    start[1] = 0;
    start[2] = 0;
    value.x = 0.0f;
    value.y = 0.0f;
    value.z = 0.0f;
    rate.x = 0.0f;
    rate.y = 0.0f;
    rate.z = 0.0f;
    reset();
}

void CinemaColorRamp::begin() {
    if (!running && unk4 != NULL) {
        running = TRUE;
        value.x = start[0];
        value.y = start[1];
        value.z = start[2];
        apply();
    }
}

void CinemaColorRamp::attachModel(GolWorldEntity* entity) {
    if (!running) {
        if (unk4 == NULL) {
            unk4 = entity;
        }
        begin();
    }
}

void CinemaColorRamp::stop() {
    if (running) {
        running = FALSE;
        if (unk4 != NULL) {
            unk4->restoreColors();
        }
    }
}

// Steps the values by `rate * dt` when that changes them by a whole unit.
void CinemaColorRamp::update(f32 dt) {
    if (running && unk4 != NULL) {
        f32 dx = dt * rate.x;
        f32 dy = dt * rate.y;
        f32 dz = dt * rate.z;
        s32 ix = dx;
        s32 iy = dy;
        s32 iz = dz;

        if (ix != 0 || iy != 0 || iz != 0) {
            value.x += dx;
            value.y += dy;
            value.z += dz;
            apply();
        }
    }
}

// Hands the constants and the current values (as integers) to the object.
void CinemaColorRamp::apply() {
    CinemaColorRamp_Arg arg;

    arg.unk0[0] = unk18[0];
    arg.unk0[1] = unk18[1];
    arg.unk0[2] = unk18[2];
    arg.unkC = 0;
    arg.unk10[0] = value.x;
    arg.unk10[1] = value.y;
    arg.unk10[2] = value.z;
    arg.unk1C = 0;
    unk4->adjustColors(&arg);
}

// The implicit destructor (_._15CinemaColorRamp) and the vtable are emitted here.
