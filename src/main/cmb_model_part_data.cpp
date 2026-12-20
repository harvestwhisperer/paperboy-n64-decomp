#include "common.h"
#include "types/gol_file_parser.h"
#include "types/cmb_model_part_data.h"
#include "ids/tokens/adb.h"

void CmbModelPartData::read(GolFileParser* parser) {
    parser->expectToken(TOKEN_OPEN_BRACE);

    while (1) {
        s32 token = parser->nextToken();
        if (token == TOKEN_CLOSE_BRACE) {
            return;
        }
        switch (token) {
            case ADB_Tracks:
                trackBase = parser->readInt();
                break;
            case ADB_Frames: {
                s32 t = parser->nextToken();
                if (t != TOKEN_INT) {
                    parser->parseError(PARSEERR_EXPECTED_INT);
                }
                s32 v = parser->intValue;
                frames = v;
                break;
            }
            case ADB_LoopFrames: {
                s32 t = parser->nextToken();
                if (t != TOKEN_INT) {
                    parser->parseError(PARSEERR_EXPECTED_INT);
                }
                s32 v = parser->intValue;
                loopFrames = v;
                break;
            }
            case ADB_Speed:
                speed = parser->readInt() * 0.001f;
                break;
            case ADB_Velocity:
                vel.x = parser->readFloat();
                vel.y = parser->readFloat();
                vel.z = parser->readFloat();
                break;
            case ADB_Bounds:
                bounds.center.x = parser->readFloat();
                bounds.center.y = parser->readFloat();
                bounds.center.z = parser->readFloat();
                bounds.radius = parser->readFloat();
                break;
            case ADB_Position:
                pos[0] = parser->readFloat();
                pos[1] = parser->readFloat();
                pos[2] = parser->readFloat();
                break;
            default:
                parser->parseError(PARSEERR_SYNTAX);
                break;
        }
    }
}

CmbModelPartData::CmbModelPartData() {
    frames = 0;
    loopFrames = 0;
    trackBase = 0;
    speed = 0.0f;
    vel.x = 0.0f;
    vel.y = 0.0f;
    vel.z = 0.0f;
    bounds.center.x = 0.0f;
    bounds.center.y = 0.0f;
    bounds.center.z = 0.0f;
    pos[0] = 0.0f;
    pos[1] = 0.0f;
    pos[2] = 0.0f;
    bounds.radius = 4.999999967e+36f;
}

f32 CmbModelPartData::wrapValue(f32 value) {
    f32 limit = loopFrames;
    if (value >= limit) {
        s32 n = (s32)(value / limit);
        value -= limit * n;
    }
    return value;
}

void CmbModelPartData::getPos(f32* dst) {
    dst[0] = pos[0];
    dst[1] = pos[1];
    dst[2] = pos[2];
}

void CmbModelPartData::setPos(f32* src) {
    pos[0] = src[0];
    pos[1] = src[1];
    pos[2] = src[2];
}
