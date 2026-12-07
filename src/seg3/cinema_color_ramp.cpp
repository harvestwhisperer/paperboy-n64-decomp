#include "common.h"
#include "types/cinema_color_ramp.h"
#include "types/gol_file_parser.h"
#include "types/gol_world_entity.h"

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

void CinemaColorRamp::stop() {
    if (running) {
        running = FALSE;
        if (unk4 != NULL) {
            unk4->restoreColors();
        }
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

void CinemaColorRamp::begin() {
    if (!running && unk4 != NULL) {
        running = TRUE;
        value.x = start[0];
        value.y = start[1];
        value.z = start[2];
        apply();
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

// Parses the element's block: the constants (0x2C), start values (0x2D), rates (0x2E) and the
// common tokens.
void CinemaColorRamp::parseRamp(GolFileParser* parser, CinemaScene* player) {
    u32 token;

    parser->expectToken(5);
    while ((token = parser->nextToken()) != 6) {
        switch (token) {
            case 0x2C:
                unk18[0] = parser->readInt();
                unk18[1] = parser->readInt();
                unk18[2] = parser->readInt();
                break;
            case 0x2D:
                start[0] = parser->readInt();
                start[1] = parser->readInt();
                start[2] = parser->readInt();
                break;
            case 0x2E:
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

INCLUDE_RODATA("src/seg3/cinema_color_ramp", _vt.15CinemaColorRamp);

CinemaColorRamp::CinemaColorRamp() {
    initRamp();
}

// The compiler's implicit destructor (_._15CinemaColorRamp), emitted with the vtable.
INCLUDE_ASM("src/seg3/cinema_color_ramp", _._15CinemaColorRamp);
