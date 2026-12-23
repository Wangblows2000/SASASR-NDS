/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_tp[];
s32 TP_GetCalibratedPoint();

s32 TP_GetCalibratedResult(u8 *p0) {
    if ((*(u16 *)((u8 *)sWork_tp + 0x38) & 1) != 0) {
        return 1;
    }
    *(u16 *)p0 = *(u16 *)((u8 *)sWork_tp + 0x8);
    *(u16 *)((u8 *)p0 + 0x2) = *(u16 *)((u8 *)sWork_tp + 0xa);
    s32 t0 = *(u16 *)((u8 *)sWork_tp + 0xc);
    *(u16 *)((u8 *)p0 + 0x4) = t0;
    *(u16 *)((u8 *)p0 + 0x6) = *(u16 *)((u8 *)sWork_tp + 0xe);
    TP_GetCalibratedPoint(p0, p0, t0);
    return 0;
}

#pragma thumb reset
