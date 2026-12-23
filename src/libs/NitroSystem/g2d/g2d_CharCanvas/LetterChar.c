// flags: -O2,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99
#include <nitro/types.h>

typedef struct {
    u8 *ptr;
    s8 bits;
    u8 cur;
} UnkBits_020c4900;

typedef struct {
    u32 *dst;
    u8 *src;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    s32 pitch;
    s32 bpp;
    u32 dstBpp;
    s32 colorOff;
} UnkGlyph_020c4900;

u32 NNSi_G2dBitReaderRead(UnkBits_020c4900 *r, int n);

#pragma thumb on
void LetterChar(const UnkGlyph_020c4900 *p)
{
    u32 x0;
    s32 y0;
    s32 y1;
    u32 dstBpp;
    u32 i;
    u32 x1;
    s32 sx;
    s32 sy;
    u8 *src;
    s32 bitPos;
    s32 pitch;
    s32 bpp;

    x0 = p->x >= 0 ? p->x : 0;
    y0 = p->y;
    if (y0 < 0) y0 = 0;
    x1 = p->x + p->w;
    if ((s32)x1 >= 8) x1 = 8;
    y1 = p->y + p->h;
    if (y1 >= 8) y1 = 8;
    sy = -(p->y > 0 ? 0 : p->y);
    sx = -(p->x > 0 ? 0 : p->x);
    pitch = p->pitch;
    bpp = p->bpp;
    bitPos = sy * pitch + bpp * sx;
    src = p->src;
    dstBpp = p->dstBpp;

    x0 *= dstBpp;
    x1 *= dstBpp;

    if (dstBpp == 4) {
        UnkBits_020c4900 r;
        u32 *row = p->dst + y0;
        u32 *end = p->dst + y1;
        s32 off = p->colorOff;
        if (row < end) do {
            u32 v = *row;
            r.bits = 0;
            r.ptr = src + ((u32)bitPos >> 3);
            r.cur = 0;
            NNSi_G2dBitReaderRead(&r, bitPos % 8);
            i = x0;
            if (i < (u32)x1) {
                do {
                    u32 c = NNSi_G2dBitReaderRead(&r, bpp);
                    if (c) {
                        v = (v & ~(0xf << i)) | ((off + c) << i);
                    }
                    i += 4;
                } while (i < x1);
            }
            *row = v;
            bitPos += pitch;
            row++;
        } while (row < end);
    } else {
        UnkBits_020c4900 r;
        u32 *row = p->dst + y0 * 2;
        u32 *end = p->dst + y1 * 2;
        s32 off = p->colorOff;
        if (row < end) do {
            u32 lo = row[0];
            u32 hi = row[1];
            r.bits = 0;
            r.ptr = src + ((u32)bitPos >> 3);
            r.cur = 0;
            NNSi_G2dBitReaderRead(&r, bitPos % 8);
            i = x0;
            if (i < (u32)x1) do {
                u32 c = NNSi_G2dBitReaderRead(&r, bpp);
                if (c) {
                    if (i < 32) {
                        lo = (lo & ~(0xff << i)) | ((off + c) << i);
                    } else {
                        u32 sh = i - 32;
                        hi = (hi & ~(0xff << sh)) | ((off + c) << sh);
                    }
                }
                i += 8;
            } while (i < x1);
            row[0] = lo;
            row[1] = hi;
            bitPos += pitch;
            row += 2;
        } while (row < end);
    }
}
#pragma thumb reset
