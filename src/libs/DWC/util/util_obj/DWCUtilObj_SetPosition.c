#include <nitro/types.h>
#include "w30/oamobj.h"

#pragma thumb on

static inline void GetPos_0208c940(const UnkOam_W30 *oam, u32 *x, u32 *y) {
    *x = (oam->attr01 & 0x01ff0000) >> 16;
    *y = oam->attr01 & 0xff;
}

static inline void SetPos_0208c940(UnkOam_W30 *oam, s32 x, s32 y) {
    oam->attr01 = (oam->attr01 & 0xfe00ff00) | (u8)y | (((u32)x << 23) >> 7);
}

void DWCUtilObj_SetPosition(UnkOamObj_W30 *o, s32 idx, s32 x, s32 y) {
    UnkOam_W30 *oam = o->oam;
    s32 i;
    int x0;
    int y0;
    s32 dx;
    s32 dy;
    int xi;
    int yi;
    if (idx >= 0) {
        SetPos_0208c940(&oam[idx], x, y);
        return;
    }
    GetPos_0208c940(&oam[0], (u32 *)&x0, (u32 *)&y0);
    SetPos_0208c940(&oam[0], x, y);
    dx = x - x0;
    dy = y - y0;
    for (i = 1; i < o->count; i++) {
        GetPos_0208c940(&oam[i], (u32 *)&xi, (u32 *)&yi);
        SetPos_0208c940(&oam[i], xi + dx, yi + dy);
    }
}

#pragma thumb reset
