#include <nitro/types.h>
#include <w188/tp.h>

typedef struct {
    s16 x;
    s16 y;
    u16 touch;
    u16 validity;
} UnkTpOut_020da130;

#pragma thumb on
/* raw touch sample -> calibrated screen point, clamped to 256x192 */
void func_020da130(UnkTpOut_020da130 *dst, const W188TpSample *src) {
    const W188TpCalib *c = &data_0212b6a4.calib;

    if (!data_0212b6a4.calibOn) {
        dst->x = src->x;
        dst->y = src->y;
        dst->touch = src->touch;
        dst->validity = src->validity;
        return;
    }
    dst->touch = src->touch;
    dst->validity = src->validity;
    if (!src->touch) {
        dst->x = 0;
        dst->y = 0;
        return;
    }
    dst->x = (s16)(((u64)((s64)(s32)(src->x << 2) - c->x0) * (u64)(s64)c->xDotInv) >> 22);
    if (dst->x < 0) {
        dst->x = 0;
    } else if (dst->x > 0xff) {
        dst->x = 0xff;
    }
    dst->y = (s16)(((u64)((s64)(s32)(src->y << 2) - c->y0) * (u64)(s64)c->yDotInv) >> 22);
    if (dst->y < 0) {
        dst->y = 0;
    } else if (dst->y > 0xbf) {
        dst->y = 0xbf;
    }
}
#pragma thumb reset
