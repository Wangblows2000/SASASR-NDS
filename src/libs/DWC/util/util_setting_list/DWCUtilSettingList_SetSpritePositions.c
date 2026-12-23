#include <nitro/types.h>
#include <w62/w62.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x18];
    u32 *f18[5];
    u32 *f2c;
    u32 *f30;
    u32 *volatile f34;
    u8 pad38[0x44 - 0x38];
    u8 f44;
} UnkSub_02084d24;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f4;
    u8 pad6[2];
    UnkSub_02084d24 *f8;
} UnkObj_02084d24;

extern UnkObj_02084d24 sState_util_setting_list;

s32 FX_DivS32(s32 a, s32 b);
s32 FX_ModS32(s32 a, s32 b);

static inline void GetObjPos_02084d24(const u32 *oam, u32 *x, u32 *y) {
    *x = (*oam & 0x01ff0000) >> 16;
    *y = *oam & 0xff;
}

static inline void SetObjPos_02084d24(u32 *oam, s32 x, s32 y) {
    *oam = (*oam & 0xfe00ff00) | (u8)y | ((u32)(x << 23) >> 7);
}

void DWCUtilSettingList_SetSpritePositions(void) {
    s32 q = FX_DivS32(sState_util_setting_list.f4, 0x1d);
    s32 r = 0x34 - FX_ModS32(sState_util_setting_list.f4, 0x1d);
    s32 yy;
    s32 i;
    int x;
    int y;

    if (sState_util_setting_list.f8->f34 != NULL) {
        x = q == 0 ? 0x26 : 0x100;
        SetObjPos_02084d24(sState_util_setting_list.f8->f34, x, r);
    }
    for (i = 0, yy = r; i < 5; i++, yy += 0x1d) {
        GetObjPos_02084d24(sState_util_setting_list.f8->f18[i], (u32 *)&x, (u32 *)&y);
        SetObjPos_02084d24(sState_util_setting_list.f8->f18[i], x, yy);
    }
    if (q <= 2) {
        GetObjPos_02084d24(sState_util_setting_list.f8->f2c, (u32 *)&x, (u32 *)&y);
        SetObjPos_02084d24(sState_util_setting_list.f8->f2c, x, r + (2 - q) * 0x1d);
    } else {
        SetObjPos_02084d24(sState_util_setting_list.f8->f2c, 0x100, 0);
    }
    if (q >= 2 && q <= 6) {
        GetObjPos_02084d24(sState_util_setting_list.f8->f30, (u32 *)&x, (u32 *)&y);
        SetObjPos_02084d24(sState_util_setting_list.f8->f30, x, r + (6 - q) * 0x1d);
    } else {
        SetObjPos_02084d24(sState_util_setting_list.f8->f30, 0x100, 0);
    }
    sState_util_setting_list.f8->f44 = 1;
}

#pragma thumb reset
