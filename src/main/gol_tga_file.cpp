#include "common.h"
#include "types/gol_tga_file.h"
#include "types/surface/tiled_surface.h"
#include "types/gol_surface.h"
#include "src/main/gol_tga_file.h"
#include "src/main/pak_note_name.h"

static inline void tileDims(TiledSurface* ts, u32 col, u32 row, s32* w, s32* h) {
    *w = ts->tileWidths[col];
    *h = ts->tileHeights[row];
}

char* gTgaExtension = ".tga";

void GolTgaFile::readHeader() {
    s32 dummy;
    u8 hdr[18];

    if (this->file.readAt(0, hdr, 0x12, &dummy) != 0) {
        __assert("", NULL, 0, NULL);
    }

    u32 b0 = hdr[0];
    u32 b1 = hdr[1];
    u32 b2 = hdr[2];
    this->idLength = b0;
    this->colorMapType = b1;
    this->imageType = b2;
    this->colorMapStart = hdr[3] + (hdr[4] << 8);
    u32 cmBitDepth = hdr[7];
    u32 cmlHi = hdr[6];
    this->colorMapBitDepth = cmBitDepth;
    this->colorMapLength = hdr[5] + (cmlHi << 8);
    this->xOrigin = hdr[8] + (hdr[9] << 8);
    this->yOrigin = hdr[10] + (hdr[11] << 8);
    this->width = hdr[12] + (hdr[13] << 8);
    u32 id = hdr[17];
    u32 hHi = hdr[15];
    this->imageDescriptor = id;
    u32 bitsPerPixel = hdr[16];
    this->paletteCount = 0;
    this->dataOffset = this->idLength + 0x12;
    this->height = hdr[14] + (hHi << 8);
    u32 stride = (((this->width * bitsPerPixel) + 0x1F) & ~0x1F) >> 3;
    this->stride = stride;
    this->dataSize = stride * this->height;

    if (this->colorMapType != 0) {
        if (bitsPerPixel < 9) {
            s32 palDataSize = ((this->colorMapBitDepth + 7) >> 3) * this->colorMapLength;
            u8* palBuf = new u8[palDataSize];
            if (palBuf == NULL) {
                __assert("", NULL, 0, NULL);
            }
            if (this->file.readAt(this->dataOffset, palBuf, palDataSize, &dummy) != 0) {
                __assert("", NULL, 0, NULL);
            }
            this->paletteCount = this->colorMapLength;
            if (this->paletteCount >= 0x101) {
                this->paletteCount = 0x100;
            }

            u8* p;
            u32 i;
            u32 lo;
            u32 hi;
            switch (this->colorMapBitDepth) {
                case 0x0F: {
                    p = palBuf;
                    i = 0;
                    if (i < this->paletteCount) {
                        do {
                            lo = *p++;
                            hi = *p++;
                            this->palette[i].a = 0xFF;
                            u32 val = lo | (hi << 8);
                            this->palette[i].b = (val & 0x1F) * 8;
                            this->palette[i].g = (val & 0x3E0) >> 2;
                            this->palette[i].r = (val & 0x7C00) >> 7;
                            i++;
                        } while (i < this->paletteCount);
                    }
                    break;
                }
                case 0x10: {
                    p = palBuf;
                    i = 0;
                    if (i < this->paletteCount) {
                        do {
                            lo = *p++;
                            hi = *p++;
                            this->palette[i].a = 0;
                            u32 val = lo | (hi << 8);
                            this->palette[i].b = (val & 0x1F) * 8;
                            this->palette[i].g = (val & 0x3E0) >> 2;
                            this->palette[i].r = (val & 0x7C00) >> 7;
                            i++;
                        } while (i < this->paletteCount);
                    }
                    break;
                }
                case 0x18: {
                    p = palBuf;
                    i = 0;
                    if (i < this->paletteCount) {
                        do {
                            this->palette[i].b = *p++;
                            this->palette[i].g = *p++;
                            u32 r = *p++;
                            this->palette[i].a = 0xFF;
                            this->palette[i].r = r;
                            i++;
                        } while (i < this->paletteCount);
                    }
                    break;
                }
                case 0x20: {
                    p = palBuf;
                    i = 0;
                    if (i < this->paletteCount) {
                        do {
                            this->palette[i].b = *p++;
                            this->palette[i].g = *p++;
                            this->palette[i].r = *p++;
                            this->palette[i].a = *p++;
                            i++;
                        } while (i < this->paletteCount);
                    }
                    break;
                }
            }

            if (palBuf != NULL) {
                delete[] palBuf;
            }
            this->dataOffset = this->dataOffset + palDataSize;
        }
    }

    switch (bitsPerPixel) {
        case 4: {
            GolSurfaceFormat* pf = &this->pixelFormat;
            pf->paletteMask = 0xF;
            pf->bitDepth = 4;
            break;
        }
        case 8: {
            GolSurfaceFormat* pf = &this->pixelFormat;
            pf->paletteMask = 0xFF;
            pf->bitDepth = 8;
            break;
        }
        case 16: {
            GolSurfaceFormat* pf = &this->pixelFormat;
            this->pixelFormat.maskRed = 0x7C00;
            pf->maskGreen = 0x3E0;
            pf->maskBlue = 0x1F;
            pf->bitDepth = 0x10;
            break;
        }
        case 24: {
            GolSurfaceFormat* pf = &this->pixelFormat;
            this->pixelFormat.maskRed = 0xFF0000;
            pf->maskGreen = 0xFF00;
            pf->maskBlue = 0xFF;
            pf->bitDepth = 0x18;
            break;
        }
        case 32: {
            GolSurfaceFormat* pf = &this->pixelFormat;
            this->pixelFormat.maskRed = 0xFF0000;
            pf->maskGreen = 0xFF00;
            pf->maskBlue = 0xFF;
            pf->maskAlpha = 0xFF000000;
            pf->bitDepth = 0x20;
            break;
        }
        default:
            __assert("", NULL, 0, NULL);
            break;
    }
}

void GolTgaFile::readToSurface(GolSurface* dstSurface, s32 flipFlag, u8* transColor) {
    s32 dummy;
    GolSurfaceFormat localPf;
    u8* dstPtr;
    s32 stride;
    s32 scaleX = 1;
    s32 scaleY = 1;
    s32 step;
    s32 fileOff;
    u8* readBuf;
    u8* decodeBuf;
    GolSurfaceFormat* pf;

    s32 oob = (dstSurface->height < this->height || dstSurface->width < this->width);
    if (oob) {
        __assert("", NULL, 0, NULL);
    }

    s32 needScale = (this->height != dstSurface->height || this->width != dstSurface->width);
    if (needScale) {
        scaleX = dstSurface->width / this->width;
        scaleY = dstSurface->height / this->height;
    }

    localPf = dstSurface->hdr;

    GolSurfaceFormat* pfPtr = &localPf;
    this->setupConversion(pfPtr, transColor);
    if (pfPtr->paletteMask != 0) {
        this->mapPalette(dstSurface->getPalette(), transColor);
    }

    dstSurface->lock(&dstPtr, &stride, LOCK_READ | LOCK_WRITE);
    step = stride;
    fileOff = this->dataOffset;

    readBuf = new u8[this->stride + 2];
    if (readBuf == NULL) {
        __assert("", NULL, 0, NULL);
    }

    decodeBuf = readBuf;
    if (this->imageType >= 9) {
        decodeBuf = new u8[this->stride + 2];
        if (decodeBuf == NULL) {
            __assert("", NULL, 0, NULL);
        }
    }

    if (flipFlag == 0) {
        dstPtr += (dstSurface->height - 1) * step;
        step = -step;
    }

    flipFlag = 0;
    pf = &localPf;

    while ((u32)flipFlag < this->height) {
        if (this->file.readAt(fileOff, readBuf, this->stride, &dummy) != 0) {
            dstSurface->unlock();
            __assert("", NULL, 0, NULL);
        }

        if (this->imageType >= 9) {
            this->decompressTgaRle(readBuf, decodeBuf);
        }

        this->convertRow(decodeBuf, dstPtr, &localPf);

        if (scaleX >= 2) {
            this->scaleRow(dstPtr, scaleX, dstSurface->width, pf->bitDepth);
        }
        if (scaleY >= 2) {
            for (s32 i = 1; i < scaleY; i++) {
                memcpy(dstPtr + step, dstPtr, stride);
                dstPtr += step;
            }
        }

        flipFlag++;
        fileOff += dummy;
        dstPtr += step;
    }

    if (readBuf != NULL) {
        delete[] readBuf;
    }
    if (this->imageType >= 9 && decodeBuf != NULL) {
        delete[] decodeBuf;
    }

    dstSurface->unlock();
}

void GolTgaFile::decompressTgaRle(u8* src, u8* dst) {
    s32 totalWritten = 0;
    u32 pixelPos = 0;
    u32 bytesPerPixel = (u32)(this->pixelFormat.bitDepth + 7) >> 3;
    s32 header;
    s32 count;
    s32 savedPos;
    s32 nextPos;
    u32 j;

    while (pixelPos < this->width) {
        header = *src;
        src++;
        if (this->width < (u32)(pixelPos + (header & 0x7F) + 1)) {
            return;
        }
        if (header & 0x80) {
            nextPos = pixelPos + 1;
            count = header & ~0x80;
            pixelPos = nextPos + count;
            j = 0;
            savedPos = totalWritten;
            if (bytesPerPixel != 0) {
                do {
                    dst[totalWritten] = *src;
                    src++;
                    totalWritten++;
                    j++;
                } while (j < bytesPerPixel);
            }
            for (count--; count != -1; count--) {
                j = 0;
                if (bytesPerPixel != 0) {
                    do {
                        dst[totalWritten] = dst[savedPos + j];
                        totalWritten++;
                        j++;
                    } while (j < bytesPerPixel);
                }
            }
        } else {
            nextPos = pixelPos + 1;
            pixelPos = nextPos + header;
            do {
                j = 0;
                if (bytesPerPixel != 0) {
                    do {
                        dst[totalWritten] = *src;
                        src++;
                        totalWritten++;
                        j++;
                    } while (j < bytesPerPixel);
                }
                header--;
            } while (header != -1);
        }
    }
}

void GolTgaFile::readToTiledSurface(TiledSurface* dstSurface, s32 flipFlag, u8* transColor) {
    GolSurfaceFormat localPf;
    s32 lockPitch;
    s32 tileW;
    s32 tileH;
    s32 dummy;
    s32 colWidth;
    s32 rowH;
    u32 scanLine;
    s32 fileOff;
    s32* pitchArr;
    u8** ptrArr;
    u8* readBuf;
    u8* lineBuf;
    s32 scaleX;
    s32 rowPos;
    u32 rowIdx;
    s32 step;
    s32 sentinel;
    u8* decodeBuf;

    u32 c;
    u32 r;

    u32 dstDim;
    u32 srcDim;
    s32 needAssert = ((dstDim = dstSurface->totalHeight), (srcDim = this->height), srcDim != dstDim) ||
                     ((dstDim = dstSurface->totalWidth), (srcDim = this->width), srcDim != dstDim);
    if (needAssert) {
        __assert("", NULL, 0, NULL);
    }

    GolSurfaceFormat* pfPtr = &localPf;
    localPf = dstSurface->getTile(0, 0)->hdr;

    this->setupConversion(pfPtr, transColor);

    if (pfPtr->paletteMask != 0) {
        if (this->paletteCount != 0) {
            for (c = 0; c < dstSurface->colCount; c++) {
                for (r = 0; r < dstSurface->rowCount; r++) {
                    GolSurface* tile = dstSurface->getTile(c, r);
                    this->mapPalette(tile->getPalette(), transColor);
                }
            }
        }
    }

    ptrArr = new u8*[dstSurface->colCount * dstSurface->rowCount];
    if (ptrArr == NULL) {
        __assert("", NULL, 0, NULL);
    }
    pitchArr = new s32[dstSurface->colCount * dstSurface->rowCount];
    if (pitchArr == NULL) {
        __assert("", NULL, 0, NULL);
    }

    c = 0;
    while (c < dstSurface->colCount) {
        r = 0;
        while (r < dstSurface->rowCount) {
            GolSurface* tile = dstSurface->getTile(c, r);
            tile->lock(&ptrArr[c * dstSurface->rowCount + r], &lockPitch, LOCK_READ | LOCK_WRITE);
            pitchArr[c * dstSurface->rowCount + r] = lockPitch;
            r++;
        }
        c++;
    }

    fileOff = this->dataOffset;

    readBuf = new u8[this->stride + 2];
    if (readBuf == NULL) {
        __assert("", NULL, 0, NULL);
    }

    lineBuf = new u8[(this->stride + 2) * 4];
    if (lineBuf == NULL) {
        __assert("", NULL, 0, NULL);
    }

    if (this->imageType >= 9) {
        decodeBuf = new u8[this->stride + 2];
        if (decodeBuf == NULL) {
            __assert("", NULL, 0, NULL);
        }
    } else {
        decodeBuf = readBuf;
    }

    rowPos = 0;
    rowIdx = rowPos;
    scaleX = localPf.bitDepth >> 3;

    step = 1;

    if (flipFlag == 0) {
        step = -1;
        s32 totalH = 0;
        r = 0;
        rowIdx = dstSurface->rowCount - 1;
        while (r < dstSurface->rowCount) {
            tileDims(dstSurface, 0, r, &tileW, &tileH);
            r++;
            totalH += tileH;
        }
        rowPos = (dstSurface->totalHeight - (totalH - tileH)) - 1;
    }

    scanLine = 0;
    sentinel = 0x7FFFFFFF;

    while (scanLine < this->height) {
        if (this->file.readAt(fileOff, readBuf, this->stride, &dummy) != 0) {
            for (c = 0; c < dstSurface->colCount; c++) {
                for (r = 0; r < dstSurface->rowCount; r++) {
                    GolSurface* tile = dstSurface->getTile(c, r);
                    tile->unlock();
                }
            }
            __assert("", NULL, 0, NULL);
        }

        if (this->imageType >= 9) {
            this->decompressTgaRle(readBuf, decodeBuf);
        }

        this->convertRow(decodeBuf, lineBuf, &localPf);

        u32 xAccum = 0;
        u32 tileCol = 0;
        rowH = 0;

        while (tileCol < dstSurface->colCount) {
            tileDims(dstSurface, tileCol, rowIdx, &colWidth, &rowH);

            if (rowPos == sentinel) {
                rowPos = rowH - 1;
            }

            u32 nPix = colWidth * scaleX;
            u32 nPixEnd = nPix + xAccum;
            u32 maxPix = this->width * scaleX;
            if (maxPix < nPixEnd) {
                nPix = maxPix - xAccum;
            }

            u32 ti = tileCol * dstSurface->rowCount + rowIdx;
            u8* pixPtr = ptrArr[ti];
            s32 pitch = pitchArr[ti];
            memcpy(pixPtr + pitch * rowPos, lineBuf + xAccum, nPix);
            xAccum += nPix;
            tileCol++;
        }

        fileOff += dummy;
        rowPos += step;
        if (rowPos == rowH) {
            rowPos = 0;
            rowIdx++;
        } else if (rowPos == -1) {
            rowPos = 0x7FFFFFFF;
            rowIdx--;
        }
        scanLine++;
    }

    if (readBuf != NULL) {
        delete[] readBuf;
    }
    if (lineBuf != NULL) {
        delete[] lineBuf;
    }
    if (ptrArr != NULL) {
        delete[] ptrArr;
    }
    if (pitchArr != NULL) {
        delete[] pitchArr;
    }

    if (this->imageType >= 9 && decodeBuf != NULL) {
        delete[] decodeBuf;
    }

    for (c = 0; c < dstSurface->colCount; c++) {
        for (r = 0; r < dstSurface->rowCount; r++) {
            GolSurface* tile = dstSurface->getTile(c, r);
            tile->unlock();
        }
    }

    s32 flags = dstSurface->flags & ~(MATERIAL_FLAT | MATERIAL_SMOOTH);
    dstSurface->flags = flags | MATERIAL_TEXTURED;
    if (!((flags | MATERIAL_TEXTURED) & (MATERIAL_DECAL | MATERIAL_MODULATE))) {
        dstSurface->flags = flags | MATERIAL_TEXTURED | MATERIAL_DECAL;
    }
}

void GolTgaFile::readToBuffer(u8* dst) {
}

void GolTgaFile::decodeToSurface(u8* srcBuffer, GolSurface* dstSurface, s32 flipFlag, u8* transColor) {
}

GolTgaFile::GolTgaFile() {
    dataSize = 0;
    dataOffset = 0;
}

const char* GolTgaFile::getExtension() {
    return gTgaExtension;
}

void GolTgaFile::open(const char* filename) {
    u32 nameLen = strlen(filename);
    u32 extLen = strlen(gTgaExtension);
    if ((extLen >= nameLen) || (memcmp(filename + (nameLen - extLen), gTgaExtension, extLen) != 0)) {
        u32 totalLen = nameLen + extLen + 1;
        char* buf = new char[totalLen];
        if (buf == NULL) {
            __assert("", NULL, 0, NULL);
        }
        strcpy(buf, filename);
        strcat(buf, gTgaExtension);
        this->GolImgFile::open(buf);
        if (buf != NULL) {
            delete[] buf;
        }
    } else {
        this->GolImgFile::open(filename);
    }
}
