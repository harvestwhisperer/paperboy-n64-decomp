#include "common.h"
#include "types/cinema_image.h"
#include "types/gol_file_parser.h"
#include "types/render/gol_render_device.h"
#include "types/surface/tiled_surface.h"
#include "src/main/game_main.h"
#include "ids/tokens/ceb.h"

CinemaImage::CinemaImage() {
    initImage();
}

CinemaImage::~CinemaImage() {
    resetImage();
}

void CinemaImage::initImage() {
    image = NULL;
    imageName[0] = '\0';
    initScreen();
}

// Parses the image's block: its name (Image) and the screen element's tokens.
void CinemaImage::parseImage(GolFileParser* parser, CinemaScene* player, GolRenderDevice* dev) {
    s32 token;

    parser->expectToken(TOKEN_OPEN_BRACE);
    flags = SCREENELEM_CENTER_X | SCREENELEM_CENTER_Y;
    while ((token = parser->nextToken()) != TOKEN_CLOSE_BRACE) {
        if (token == CEB_Image) {
            parser->nextToken();
            strncpy(imageName, (char*)parser->stringValue, 8);
        } else {
            parseScreenToken(parser, token, player, dev);
        }
    }
    if (imageName[0] == '\0') {
        parser->parseError(PARSEERR_EXPECTED_KEYWORD);
    }
}

// Finds the image by name on the device.
void CinemaImage::bindImage(GolRenderDevice* dev) {
    char msg[64];

    image = dev->findTiledSurface(imageName);
    if (image == NULL) {
        strncpy(msg, imageName, 8);
        msg[8] = '\0';
        strcat(msg, ": Unable to find image");
        __assert("", 0, 0, 0);
    }
}

void CinemaImage::resetImage() {
    image = NULL;
    imageName[0] = '\0';
    initScreen();
    reset();
}

void CinemaImage::measure(s32* width, s32* height) {
    *width = image->totalWidth;
    *height = image->totalHeight;
}

// Draws the image into the rectangle, tinted while the element has a colour.
void CinemaImage::drawContent(GolRenderDevice* dev, s32 x, s32 y, s32 w, s32 h, f32 scaleX,
                          f32 scaleY) {
    ColorRGBA white;
    GolRect rect;

    rect.left = x;
    rect.top = y;
    rect.right = x + w;
    rect.bottom = y + h;
    if (flags & SCREENELEM_HAS_COLOR) {
        image->color = color;
    }
    dev->drawImageClipped(image, 0.0f, &rect, NULL);
    if (flags & SCREENELEM_HAS_COLOR) {
        white.r = 0xFF;
        white.g = 0xFF;
        white.b = 0xFF;
        white.a = 0xFF;
        image->color = white;
    }
}
