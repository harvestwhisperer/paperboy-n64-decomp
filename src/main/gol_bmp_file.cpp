#include "common.h"
#include "types/gol_bmp_file.h"
#include "types/surface/tiled_surface.h"
#include "types/gol_surface.h"
#include "src/main/gol_bmp_file.h"
#include "src/main/lzss.h"
#include "src/main/pak_note_name.h"

char* gBmpExtension = ".bmp";

static inline void tileDims(TiledSurface* ts, u32 col, u32 row, s32* w, s32* h) {
    *w = ts->tileWidths[col];
    *h = ts->tileHeights[row];
}

void GolBmpFile::readHeader() {
    BmpHeader bmp;

    s32 dummy;

    s32 compression = 0;
    u32 bitsPerPixel = 0;
    u32 planes;
    u32 shift;
    s32 fileOffset = 0;
    u8* palBuf;
    u8* p;
    u32 i;

    if (file.readAt(0, bmp.fileHdr, 0xE, &dummy) != 0) {
        __assert("", NULL, 0, NULL);
    }

    p = bmp.fileHdr;
    bmp.sig = p[0] + (p[1] << 8);
    if (bmp.sig != 0x4D42) {
        bitsPerPixel = p[0] & 0x3C;
        if (bitsPerPixel != 4 && bitsPerPixel != 8 && bitsPerPixel != 0x18 && bitsPerPixel != 0x20) {
            __assert("", NULL, 0, NULL);
        }
        if (bitsPerPixel >= 9) {
            this->paletteCount = 0;
        } else if (p[0] & 0x80) {
            this->paletteCount = 0;
        } else {
            this->paletteCount = p[1] + 1;
        }
        p += 2;
        this->width = p[0] + (p[1] << 8);
        p += 2;
        fileOffset += 6;
        this->height = p[0] + (p[1] << 8);

        if (bitsPerPixel < 9) {
            i = this->paletteCount * 3;
            palBuf = (i <= sizeof(this->paletteBuf)) ? this->paletteBuf : new u8[i];
            if (palBuf == NULL) {
                __assert("", NULL, 0, NULL);
            }
            if (this->file.readAt(fileOffset, palBuf, i, &dummy) != 0) {
                __assert("", NULL, 0, NULL);
            }
            fileOffset += i;
            p = palBuf;
            for (i = 0; i < this->paletteCount; i++) {
                this->palette[i].b = *p++;
                this->palette[i].g = *p++;
                this->palette[i].r = *p++;
                this->palette[i].a = 0xFF;
            }
            if (palBuf != this->paletteBuf && palBuf != NULL) {
                delete[] palBuf;
            }
        }

        u32 stride = (((this->width * bitsPerPixel) + 0x1F) & ~0x1F) >> 3;
        this->dataOffset = fileOffset;
        this->stride = stride;
        this->compression = 0x80;
        this->imageSize = stride * this->height;
    } else {
        p += 2;
        bmp.fileSize = p[0] + (p[1] << 8) + (p[2] << 16) + (p[3] << 24);
        p += 8;
        bmp.reserved1 = bmp.fileHdr[6] + (bmp.fileHdr[7] << 8);
        bmp.reserved2 = bmp.fileHdr[8] + (bmp.fileHdr[9] << 8);
        bmp.dataOffset = p[0] + (p[1] << 8) + (p[2] << 16) + (p[3] << 24);
        this->dataOffset = bmp.dataOffset;

        if (this->file.readAt(0xE, bmp.dibHdr, 0x40, &dummy) != 0) {
            __assert("", NULL, 0, NULL);
        }

        p = bmp.dibHdr;
        u32 biSize = p[0] + (p[1] << 8) + (p[2] << 16) + (p[3] << 24);
        fileOffset = biSize + 0xE;
        p += 4;

        if (biSize == 0xC) {
            // BITMAPCOREHEADER
            this->width = p[0] + (p[1] << 8);
            this->height = bmp.dibHdr[6] + (bmp.dibHdr[7] << 8);
            u32 planesHi = bmp.dibHdr[9];
            u32 bitsHi = bmp.dibHdr[11];
            this->paletteCount = 0;
            planes = bmp.dibHdr[8] + (planesHi << 8);
            bitsPerPixel = bmp.dibHdr[10] + (bitsHi << 8);
            shift = planes * bitsPerPixel;

            if (bitsPerPixel < 9) {
                u32 palCount = 1 << shift;
                this->paletteCount = palCount;
                if (palCount >= 0x101) {
                    __assert("", NULL, 0, NULL);
                }
                u32 palSize = this->paletteCount * 3;
                palBuf = (palSize <= sizeof(this->paletteBuf)) ? this->paletteBuf : new u8[palSize];
                if (palBuf == NULL) {
                    __assert("", NULL, 0, NULL);
                }
                if (this->file.readAt(fileOffset, palBuf, this->paletteCount * 3, &dummy) != 0) {
                    __assert("", NULL, 0, NULL);
                }
                p = palBuf;
                for (i = 0; i < this->paletteCount; i++) {
                    this->palette[i].b = *p++;
                    this->palette[i].g = *p++;
                    this->palette[i].r = *p++;
                    this->palette[i].a = 0xFF;
                }
                if (palBuf != this->paletteBuf && palBuf != NULL) {
                    delete[] palBuf;
                }
                u32 palCnt = this->paletteCount;
                if (palCnt < 0x100) {
                    memset(this->palette + palCnt, 0, (0x100 - palCnt) * 4);
                }
            }

            u32 stride = (((this->width * bitsPerPixel) + 0x1F) & ~0x1F) >> 3;
            this->stride = stride;
            this->imageSize = stride * this->height;
        } else if (biSize == 0x28) {
            // BITMAPINFOHEADER
            this->width = p[0] + (p[1] << 8) + (p[2] << 16) + (p[3] << 24);
            p += 4;
            this->height = p[0] + (p[1] << 8) + (p[2] << 16) + (p[3] << 24);
            p += 8;
            planes = bmp.dibHdr[12] + (bmp.dibHdr[13] << 8);
            bitsPerPixel = bmp.dibHdr[14] + (bmp.dibHdr[15] << 8);
            compression = p[0] + (p[1] << 8) + (p[2] << 16) + (p[3] << 24);
            p += 4;
            this->imageSize = p[0] + (p[1] << 8) + (p[2] << 16) + (p[3] << 24);
            p += 12;
            u32 paletteCount = p[0] + (p[1] << 8) + (p[2] << 16) + (p[3] << 24);
            this->paletteCount = paletteCount;

            if (bitsPerPixel < 9) {
                shift = planes * bitsPerPixel;
                if (paletteCount == 0) {
                    this->paletteCount = 1 << shift;
                }
                u32 palSize = this->paletteCount * 4;
                palBuf = (palSize <= sizeof(this->paletteBuf)) ? this->paletteBuf : new u8[palSize];
                if (palBuf == NULL) {
                    __assert("", NULL, 0, NULL);
                }
                if (this->file.readAt(fileOffset, palBuf, this->paletteCount * 4, &dummy) != 0) {
                    __assert("", NULL, 0, NULL);
                }
                p = palBuf;
                for (i = 0; i < this->paletteCount; i++) {
                    this->palette[i].b = *p++;
                    this->palette[i].g = *p++;
                    this->palette[i].r = *p;
                    p += 2;
                    this->palette[i].a = 0xFF;
                }
                if (palBuf != this->paletteBuf && palBuf != NULL) {
                    delete[] palBuf;
                }
                u32 palCnt = this->paletteCount;
                if (palCnt < 0x100) {
                    memset(this->palette + palCnt, 0, (0x100 - palCnt) * 4);
                }
            }

            this->stride = (((this->width * bitsPerPixel) + 0x1F) & ~0x1F) >> 3;
        } else if (biSize == 0x40) {
            // OS/2 v2 BMP
            this->width = p[0] + (p[1] << 8) + (p[2] << 16) + (p[3] << 24);
            p += 4;
            this->height = p[0] + (p[1] << 8) + (p[2] << 16) + (p[3] << 24);
            p += 8;
            planes = bmp.dibHdr[12] + (bmp.dibHdr[13] << 8);
            bitsPerPixel = bmp.dibHdr[14] + (bmp.dibHdr[15] << 8);
            compression = p[0] + (p[1] << 8) + (p[2] << 16) + (p[3] << 24);
            p += 4;
            this->imageSize = p[0] + (p[1] << 8) + (p[2] << 16) + (p[3] << 24);
            p += 12;
            u32 paletteCount = p[0] + (p[1] << 8) + (p[2] << 16) + (p[3] << 24);
            this->paletteCount = paletteCount;

            if (bitsPerPixel < 9) {
                shift = planes * bitsPerPixel;
                if (paletteCount == 0) {
                    this->paletteCount = 1 << shift;
                }
                // NOTE: allocates paletteCount * 3 but reads paletteCount * 4 (original code bug)
                u32 palSize = this->paletteCount * 3;
                palBuf = (palSize <= sizeof(this->paletteBuf)) ? this->paletteBuf : new u8[palSize];
                if (palBuf == NULL) {
                    __assert("", NULL, 0, NULL);
                }
                if (this->file.readAt(fileOffset, palBuf, this->paletteCount * 4, &dummy) != 0) {
                    __assert("", NULL, 0, NULL);
                }
                p = palBuf;
                for (i = 0; i < this->paletteCount; i++) {
                    this->palette[i].b = *p++;
                    this->palette[i].g = *p++;
                    this->palette[i].r = *p;
                    p += 2;
                    this->palette[i].a = 0xFF;
                }
                if (palBuf != this->paletteBuf && palBuf != NULL) {
                    delete[] palBuf;
                }
                u32 palCnt = this->paletteCount;
                if (palCnt < 0x100) {
                    memset(this->palette + palCnt, 0, (0x100 - palCnt) * 4);
                }
            }

            this->stride = (((this->width * bitsPerPixel) + 0x1F) & ~0x1F) >> 3;
        }

        this->compression = compression;
        if (compression != 0) {
            __assert("", NULL, 0, NULL);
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
            pf->maskRed = 0x7C00;
            pf->maskGreen = 0x3E0;
            pf->maskBlue = 0x1F;
            pf->bitDepth = 0x10;
            break;
        }
        case 24: {
            GolSurfaceFormat* pf = &this->pixelFormat;
            pf->maskRed = 0xFF0000;
            pf->maskGreen = 0xFF00;
            pf->maskBlue = 0xFF;
            pf->bitDepth = 0x18;
            break;
        }
        case 32: {
            GolSurfaceFormat* pf = &this->pixelFormat;
            pf->maskRed = 0xFF0000;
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

void GolBmpFile::readToSurface(GolSurface* dstSurface, s32 flipFlag, u8* transColor) {
    s32 carryLen;
    GolSurfaceFormat localPf;
    s32 dummy;
    s32 stride;
    u8* dstPtr;
    u32 row;
    s32 step;
    s32 scaleX = 1;
    s32 scaleY = 1;

    s32 oob = (dstSurface->height < this->height || dstSurface->width < this->width);
    if (oob) {
        __assert("", NULL, 0, NULL);
    }

    s32 needScale = (this->height != dstSurface->height || this->width != dstSurface->width);
    if (needScale) {
        scaleX = dstSurface->width / this->width;
        scaleY = dstSurface->height / this->height;
    }

    s32 totalRows = this->height * scaleY;
    localPf = dstSurface->hdr;

    GolSurfaceFormat* pf = &localPf;
    this->setupConversion(pf, transColor);
    if (pf->paletteMask != 0) {
        if (this->paletteCount != 0) {
            this->mapPalette(dstSurface->getPalette(), transColor);
        }
    }

    dstSurface->lock(&dstPtr, &stride, LOCK_READ | LOCK_WRITE);
    step = stride;
    s32 fileOff = this->dataOffset;

    if (this->compression == 0x80) {
        u8* carryover = NULL;
        if (flipFlag != 0) {
            dstPtr += (totalRows - 1) * stride;
            step = -stride;
        }

        u8* rawBuf = this->blockBuffer;
        if (rawBuf == NULL) {
            __assert("", NULL, 0, NULL);
        }

        u32 bufSize = this->stride + 2;
        u8* tmpBuf = (bufSize <= sizeof(this->paletteBuf)) ? this->paletteBuf : new u8[bufSize];
        if (tmpBuf == NULL) {
            __assert("", NULL, 0, NULL);
        }

        s32 scanSize = this->pixelFormat.bitDepth;
        if (scanSize == 4) {
            scanSize = (this->width + 1) * 4;
        } else {
            scanSize = scanSize * this->width;
        }
        scanSize >>= 3;

        carryLen = 0;
        row = 0;

        while (row < this->height) {
            if (carryLen < scanSize) {
                s32 filled;
                if (carryLen != 0) {
                    memcpy(tmpBuf, carryover, carryLen);
                    filled = carryLen;
                } else {
                    filled = 0;
                }
                if (filled < scanSize) {
                    do {
                        if (this->file.readAt(fileOff, rawBuf, 4, &dummy) != 0) {
                            dstSurface->unlock();
                            __assert("", NULL, 0, NULL);
                        }
                        carryLen = rawBuf[0] + (rawBuf[1] << 8);
                        s32 compSize = rawBuf[2] + (rawBuf[3] << 8);
                        fileOff += 4;
                        if (compSize < carryLen) {
                            carryover = &rawBuf[sizeof(this->blockBuffer) - compSize];
                            if (this->file.readAt(fileOff, carryover, compSize, &dummy) != 0) {
                                dstSurface->unlock();
                                __assert("", NULL, 0, NULL);
                            }
                            lzss_decompress(carryover, rawBuf);
                        } else {
                            if (this->file.readAt(fileOff, rawBuf, carryLen, &dummy) != 0) {
                                dstSurface->unlock();
                                __assert("", NULL, 0, NULL);
                            }
                        }
                        fileOff += compSize;
                        s32 copyLen = scanSize - filled;
                        carryover = rawBuf;
                        if (carryLen < copyLen) {
                            copyLen = carryLen;
                        }
                        memcpy(tmpBuf + filled, carryover, copyLen);
                        carryover += copyLen;
                        filled += copyLen;
                        carryLen -= copyLen;
                    } while (filled < scanSize);
                }
            } else {
                memcpy(tmpBuf, carryover, scanSize);
                carryover += scanSize;
                carryLen -= scanSize;
            }

            this->convertRow(tmpBuf, dstPtr, &localPf);

            if (scaleX >= 2) {
                this->scaleRow(dstPtr, scaleX, dstSurface->width, localPf.bitDepth);
            }

            if (scaleY >= 2) {
                for (s32 i = 1; i < scaleY; i++) {
                    memcpy(dstPtr + step, dstPtr, stride);
                    dstPtr += step;
                }
            }

            row++;
            dstPtr += step;
        }

        if (tmpBuf != this->paletteBuf && tmpBuf != NULL) {
            delete[] tmpBuf;
        }
    }

    dstSurface->unlock();
}

void GolBmpFile::decodeToSurface(u8* srcBuffer, GolSurface* dstSurface, s32 flipFlag, u8* transColor) {
    s32 stride;
    u8* dstPtr;
    GolSurfaceFormat localPf;
    s32 scaleX = 1;
    s32 scaleY = 1;

    s32 oob = (dstSurface->height < this->height || dstSurface->width < this->width);
    if (oob) {
        __assert("", NULL, 0, NULL);
    }

    s32 needScale = (this->height != dstSurface->height || this->width != dstSurface->width);
    if (needScale) {
        scaleX = dstSurface->width / this->width;
        scaleY = dstSurface->height / this->height;
    }

    s32 totalRows = this->height * scaleY;

    localPf = dstSurface->hdr;

    GolSurfaceFormat* pfPtr = &localPf;

    this->setupConversion(pfPtr, transColor);

    if (pfPtr->paletteMask != 0) {
        if (this->paletteCount != 0) {
            this->mapPalette(dstSurface->getPalette(), transColor);
        }
    }

    dstSurface->lock(&dstPtr, &stride, LOCK_READ | LOCK_WRITE);
    s32 step = stride;

    if (flipFlag == 0) {
        dstPtr += (totalRows - 1) * step;
        step = -step;
    }
    u32 row = 0;

    while (row < this->height) {
        this->convertRow(srcBuffer, dstPtr, &localPf);

        if (scaleX >= 2) {
            u32 bpp = localPf.bitDepth;
            switch (bpp) {
                case 8: {
                    u8* dst8 = dstPtr + dstSurface->width - 1;
                    u8* src8 = dstPtr + this->width - 1;
                    s32 srcWidth = this->width;
                    while (srcWidth > 0) {
                        for (s32 copies = scaleX; copies > 0; copies--) {
                            *dst8-- = *src8;
                        }
                        src8--;
                        srcWidth--;
                    }
                    break;
                }
                case 15:
                case 16: {
                    u16* dst16 = (u16*)dstPtr + dstSurface->width - 1;
                    u16* src16 = (u16*)dstPtr + this->width - 1;
                    s32 srcWidth = this->width;
                    while (srcWidth > 0) {
                        for (s32 copies = scaleX; copies > 0; copies--) {
                            *dst16-- = *src16;
                        }
                        src16--;
                        srcWidth--;
                    }
                    break;
                }
            }
        }

        if (scaleY >= 2) {
            for (s32 y = 1; y < scaleY; y++) {
                memcpy(dstPtr + step, dstPtr, stride);
                dstPtr += step;
            }
        }

        row++;
        srcBuffer += this->stride;
        dstPtr += step;
    }

    dstSurface->unlock();
}

void GolBmpFile::readToBuffer(u8* dst) {
    s32 scanSize;
    s32 fileOff = this->dataOffset;
    u32 row;
    u8* dstPos;
    s32 dummy;

    if (this->compression != 0x80) {
        return;
    }

    u8* carryover = NULL;
    u8* tmpBuf = this->blockBuffer;
    dstPos = dst + this->height * this->stride;
    if (tmpBuf == NULL) {
        __assert("", NULL, 0, NULL);
    }

    scanSize = this->pixelFormat.bitDepth;
    if (scanSize == 4) {
        scanSize = (this->width + 1) * 4;
    } else {
        scanSize = scanSize * this->width;
    }
    scanSize >>= 3;

    s32 carryLen = 0;
    row = 0;
    if (this->height != 0) {
        do {
            dstPos -= this->stride;
            if (carryLen < scanSize) {
                s32 filled;
                if (carryLen != 0) {
                    memcpy(dstPos, carryover, carryLen);
                    filled = carryLen;
                } else {
                    filled = 0;
                }
                if (filled < scanSize) {
                    do {
                        if (this->file.readAt(fileOff, tmpBuf, 4, &dummy) != 0) {
                            __assert("", NULL, 0, NULL);
                        }
                        carryLen = tmpBuf[0] + (tmpBuf[1] << 8);
                        s32 compSize = tmpBuf[2] + (tmpBuf[3] << 8);
                        fileOff += 4;
                        if (compSize < carryLen) {
                            carryover = &tmpBuf[sizeof(this->blockBuffer) - compSize];
                            if (this->file.readAt(fileOff, carryover, compSize, &dummy) != 0) {
                                __assert("", NULL, 0, NULL);
                            }
                            lzss_decompress(carryover, tmpBuf);
                        } else {
                            if (this->file.readAt(fileOff, tmpBuf, carryLen, &dummy) != 0) {
                                __assert("", NULL, 0, NULL);
                            }
                        }
                        fileOff += compSize;
                        s32 copyLen = scanSize - filled;
                        carryover = tmpBuf;
                        if (carryLen < copyLen) {
                            copyLen = carryLen;
                        }
                        memcpy(dstPos + filled, carryover, copyLen);
                        carryover += copyLen;
                        filled += copyLen;
                        carryLen -= copyLen;
                    } while (filled < scanSize);
                }
            } else {
                memcpy(dstPos, carryover, scanSize);
                carryover += scanSize;
                carryLen -= scanSize;
            }
            row++;
        } while (row < this->height);
    }
}

void GolBmpFile::readToTiledSurface(TiledSurface* dstSurface, s32 flipFlag, u8* transColor) {
    u8* rawBuf = NULL;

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
    u8* tmpBuf;
    u8** ptrArr;
    u8* lineBuf;
    s32 scaleX;
    s32 rowPos;
    u32 rowIdx;
    s32 step;
    s32* readOutPtr;
    s32 sentinel;

    u32 c;
    u32 r;

    rowPos = 0;
    rowIdx = 0;
    step = 1;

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
    scaleX = pfPtr->bitDepth >> 2;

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

    u32 tileIdx = 0;
    c = 0;
    while (c < dstSurface->colCount) {
        r = 0;
        s32* pitchPtr = (s32*)(tileIdx * 4 + (u32)pitchArr);
        u8** bufPtr = (u8**)(tileIdx * 4 + (u32)ptrArr);
        while (r < dstSurface->rowCount) {
            GolSurface* tile = dstSurface->getTile(c, r);
            tileIdx++;
            r++;
            tile->lock(bufPtr, &lockPitch, 3);
            bufPtr++;
            *pitchPtr = lockPitch;
            pitchPtr++;
        }
        c++;
    }

    fileOff = this->dataOffset;

    if ((this->compression != 0x80 && flipFlag == 0) ||
        (this->compression == 0x80 && flipFlag != 0)) {
        step = -1;
        s32 totalH = 0;
        r = 0;
        rowIdx = dstSurface->rowCount - 1;
        for (; r < dstSurface->rowCount; r++) {
            tileDims(dstSurface, 0, r, &tileW, &tileH);
            totalH += tileH;
        }
        rowPos = (dstSurface->totalHeight - (totalH - tileH)) - 1;
    }

    lineBuf = new u8[(this->stride + 2) * 4];
    if (lineBuf == NULL) {
        __assert("", NULL, 0, NULL);
    }

    if (this->compression == 0x80) {
        rawBuf = this->blockBuffer;
        u8* carryover = NULL;

        if (rawBuf == NULL) {
            __assert("", NULL, 0, NULL);
        }

        tmpBuf = new u8[this->stride + 2];
        if (tmpBuf == NULL) {
            __assert("", NULL, 0, NULL);
        }

        s32 scanSize = this->pixelFormat.bitDepth;
        if (scanSize == 4) {
            scanSize = (this->width + 1) * 4;
        } else {
            scanSize = scanSize * this->width;
        }
        scanSize >>= 3;

        s32 carryLen = 0;
        scanLine = 0;
        readOutPtr = &dummy;
        sentinel = 0x7FFFFFFF;

        while (scanLine < this->height) {
            if (carryLen < scanSize) {
                s32 filled;
                if (carryLen != 0) {
                    memcpy(tmpBuf, carryover, carryLen);
                    filled = carryLen;
                } else {
                    filled = 0;
                }
                while (filled < scanSize) {
                    if (this->file.readAt(fileOff, rawBuf, 4, readOutPtr) != 0) {
                        for (c = 0; c < dstSurface->colCount; c++) {
                            for (r = 0; r < dstSurface->rowCount; r++) {
                                GolSurface* tile = dstSurface->getTile(c, r);
                                tile->unlock();
                            }
                        }
                        __assert("", NULL, 0, NULL);
                    }
                    fileOff += 4;
                    carryLen = rawBuf[0] + (rawBuf[1] << 8);
                    s32 compSize = rawBuf[2] + (rawBuf[3] << 8);

                    if (compSize < carryLen) {
                        carryover = &rawBuf[sizeof(this->blockBuffer) - compSize];
                        if (this->file.readAt(fileOff, carryover, compSize, readOutPtr) != 0) {
                            for (c = 0; c < dstSurface->colCount; c++) {
                                for (r = 0; r < dstSurface->rowCount; r++) {
                                    GolSurface* tile = dstSurface->getTile(c, r);
                                    tile->unlock();
                                }
                            }
                            __assert("", NULL, 0, NULL);
                        }
                        lzss_decompress(carryover, rawBuf);
                    } else {
                        if (this->file.readAt(fileOff, rawBuf, carryLen, readOutPtr) != 0) {
                            for (c = 0; c < dstSurface->colCount; c++) {
                                for (r = 0; r < dstSurface->rowCount; r++) {
                                    GolSurface* tile = dstSurface->getTile(c, r);
                                    tile->unlock();
                                }
                            }
                            __assert("", NULL, 0, NULL);
                        }
                    }

                    fileOff += compSize;
                    compSize = scanSize - filled;
                    if (carryLen < compSize) {
                        compSize = carryLen;
                    }

                    memcpy(tmpBuf + filled, rawBuf, compSize);
                    carryover = rawBuf + compSize;
                    carryLen -= compSize;
                    filled += compSize;
                }
            } else {
                memcpy(tmpBuf, carryover, scanSize);
                carryover += scanSize;
                carryLen -= scanSize;
            }

            this->convertRow(tmpBuf, lineBuf, &localPf);

            u32 xAccum = 0;
            u32 tileCol = 0;
            rowH = 0;

            while (tileCol < dstSurface->colCount) {
                tileDims(dstSurface, tileCol, rowIdx, &colWidth, &rowH);

                if (rowPos == sentinel) {
                    rowPos = rowH - 1;
                }

                u32 nPix = ((u32)(colWidth * scaleX) + 1) >> 1;
                u32 nPixEnd = nPix + xAccum;
                u32 maxPix = ((u32)(this->width * scaleX) + 1) >> 1;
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

        if (tmpBuf != NULL) {
            delete[] tmpBuf;
        }
    }

    if (rawBuf != NULL && rawBuf != this->blockBuffer) {
        delete[] rawBuf;
    }
    if (ptrArr != NULL) {
        delete[] ptrArr;
    }
    if (pitchArr != NULL) {
        delete[] pitchArr;
    }

    if (lineBuf != NULL) {
        delete[] lineBuf;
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

GolBmpFile::GolBmpFile() {
    this->dataOffset = 0;
    imageSize = 0;
    this->compression = 0;
}

const char* GolBmpFile::getExtension() {
    return gBmpExtension;
}

void GolBmpFile::open(const char* filename) {
    this->dataOffset = 0;
    this->imageSize = 0;
    this->compression = 0;
    u32 nameLen = strlen(filename);
    u32 extLen = strlen(gBmpExtension);
    if ((extLen >= nameLen) || (memcmp(filename + (nameLen - extLen), gBmpExtension, extLen) != 0)) {
        u32 totalLen = nameLen + extLen + 1;
        char* buf = (totalLen <= 0x40) ? this->pathBuf : new char[totalLen];
        if (buf == NULL) {
            __assert("", NULL, 0, NULL);
        }
        strcpy(buf, filename);
        strcat(buf, gBmpExtension);
        this->GolImgFile::open(buf);
        if (buf != this->pathBuf && buf != NULL) {
            delete[] buf;
        }
    } else {
        this->GolImgFile::open(filename);
    }
}
