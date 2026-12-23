// hand-written ARM in the original (4:2:0 YCoCg -> RGB555 converter), here in C
#include <nitro/types.h>
#include "libs/Mobiclip/Mods/mods_ycocg2rgb.h"
#include "libs/Mobiclip/Mods/ModsDecoder.h"

#define MODS_RGB555(r, g, b, y) ((r)[y] + ((g)[y] << 5) + ((b)[y] << 10) | 0x8000)

/* Luma and chroma lines are 0x100 bytes apart; Co is in the left, Cg in the right 0x80 bytes.
 * Each 2x2 block has one chroma pair; the -4 on one diagonal is a dither. */
void Mods_ConvertYCoCgToRgb555(void *ctx) {
    const ModsDrawContext *c = (const ModsDrawContext *)ctx;
    const u8 *luma = c->luma;
    const u8 *chroma = c->chroma;
    const u8 *table = c->rgb5ClampTable + 0x100;
    u16 *dst0 = c->dst;
    s32 height = c->height;
    do {
        u16 *dst1 = (u16 *)((u8 *)dst0 + c->dstStride);
        s32 x = 0;
        do {
            s32 co = chroma[x >> 1] - 0x80;
            s32 cg = chroma[(x >> 1) + 0x80] - 0x80;
            const u8 *g = table + cg;
            const u8 *r = table + (co - cg);
            const u8 *b = r - co * 2;
            s32 y;
            y = luma[x];
            dst0[x] = MODS_RGB555(r, g, b, y);
            y = luma[x + 1] - 4;
            dst0[x + 1] = MODS_RGB555(r, g, b, y);
            y = luma[x + 0x100] - 4;
            dst1[x] = MODS_RGB555(r, g, b, y);
            y = luma[x + 0x101];
            dst1[x + 1] = MODS_RGB555(r, g, b, y);
            x += 2;
        } while ((x & 0xf) != 0 || x < (s32)c->width);
        luma += 0x200;
        chroma += 0x100;
        dst0 = (u16 *)((u8 *)dst0 + c->dstStride * 2);
        height -= 2;
    } while (height > 0);
}
