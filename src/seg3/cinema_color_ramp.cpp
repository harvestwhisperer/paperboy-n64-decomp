#include "common.h"
#include "types/cinema_color_ramp.h"
#include "types/gol_file_parser.h"
#include "types/gol_world_entity.h"
#include "types/gdb_vertex_array.h"
#include "ids/tokens/ceb.h"

CinemaColorRamp::CinemaColorRamp() {
    initRamp();
}

void CinemaColorRamp::initRamp() {
    model = NULL;
    running = FALSE;
    shift[0] = 0;
    shift[1] = 0;
    shift[2] = 0;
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

// Parses the element's block: Shift, StartValues, Rate and the common tokens.
void CinemaColorRamp::parseRamp(GolFileParser* parser, CinemaScene* player) {
    u32 token;

    parser->expectToken(TOKEN_OPEN_BRACE);
    while ((token = parser->nextToken()) != TOKEN_CLOSE_BRACE) {
        switch (token) {
            case CEB_Shift:
                shift[0] = parser->readInt();
                shift[1] = parser->readInt();
                shift[2] = parser->readInt();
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
    model = NULL;
    running = FALSE;
    shift[0] = 0;
    shift[1] = 0;
    shift[2] = 0;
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
    if (!running && model != NULL) {
        running = TRUE;
        value.x = start[0];
        value.y = start[1];
        value.z = start[2];
        apply();
    }
}

void CinemaColorRamp::attachModel(GolWorldEntity* entity) {
    if (!running) {
        if (model == NULL) {
            model = entity;
        }
        begin();
    }
}

void CinemaColorRamp::stop() {
    if (running) {
        running = FALSE;
        if (model != NULL) {
            model->restoreColors();
        }
    }
}

// Steps the values by `rate * dt` when that changes them by a whole unit.
void CinemaColorRamp::update(f32 dt) {
    if (running && model != NULL) {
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
    VertexColorAdjust arg;

    arg.shiftR = shift[0];
    arg.shiftG = shift[1];
    arg.shiftB = shift[2];
    arg.shiftA = 0;
    arg.addR = value.x;
    arg.addG = value.y;
    arg.addB = value.z;
    arg.addA = 0;
    model->adjustColors(&arg);
}

// The implicit destructor (_._15CinemaColorRamp) and the vtable are emitted here.
