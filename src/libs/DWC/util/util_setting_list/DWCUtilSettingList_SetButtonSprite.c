#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x18];
    u32 *f18[5];    /* 0x18 */
    u32 *f2c;       /* 0x2c */
    u32 *f30;       /* 0x30 */
} UnkSub_0212030c;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f4;
    u8 pad6[2];
    UnkSub_0212030c *f8;
} UnkObj_0212030c;

extern UnkObj_0212030c sState_util_setting_list;
extern u8 kButtonImages_util_setting_list[][3];
s32 DWCUtilSettingList_GetRowAt(s32 a);
void DWCUtilCell_CopyToOam(s32 a, s32 b, u32 *c);

static inline void SetX(u32 *p, u32 lo, u32 hi) { *p = (*p & 0xfe00ff00) | (lo & 0xff) | ((hi << 23) >> 7); }

void DWCUtilSettingList_SetButtonSprite(s32 a, s32 b, s32 idx) {
    u16 tab[5];
    u32 **e;
    tab[0] = 0xcc;
    tab[1] = 0xc0;
    tab[2] = 0xc0;
    tab[3] = 0x8f;
    tab[4] = 0x8f;
    e = &sState_util_setting_list.f8->f18[idx];
    if ((u32)(a - 1) <= 1) {
        if (DWCUtilSettingList_GetRowAt(idx) == 2) {
            e = &sState_util_setting_list.f8->f2c;
        } else {
            e = &sState_util_setting_list.f8->f30;
        }
    }
    if (kButtonImages_util_setting_list[a][b] != 0) {
        DWCUtilCell_CopyToOam(0, kButtonImages_util_setting_list[a][b], *e);
        SetX(*e, 0, tab[a]);
        *(u16 *)((u8 *)*e + 4) = (*(u16 *)((u8 *)*e + 4) & 0xfffff3ff) | 0xc00;
    } else {
        SetX(*e, 0, 0x100);
    }
}

#pragma thumb reset
