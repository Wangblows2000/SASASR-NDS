#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
} UnkRect_02084e40;

typedef struct {
    u16 hdr;
    UnkRect_02084e40 r[4];
} UnkTab_020fda88;

typedef struct {
    u8 x0;
    u8 x1;
    u8 pad2[2];
    u16 x4;
} UnkObj_0212030c;

extern UnkObj_0212030c sState_util_setting_list;
extern u8 kDWCUtilScreenRect[];
extern UnkTab_020fda88 kButtonPalettes_util_setting_list;
extern u8 kRowToItem_util_setting_list[];
extern u8 kFixedButtonRects_util_setting_list[][8];

BOOL DWCUtilInput_IsTouchPressed(void *rect);
BOOL DWCUtilInput_IsTouchPressedPosSize(UnkRect_02084e40 *rect);
s32 FX_DivS32(s32 a, s32 b);

s32 DWCUtilSettingList_GetTouchedItem(void) {
    UnkRect_02084e40 r;
    s32 idx;
    s32 i;
    s32 off;

    if (!DWCUtilInput_IsTouchPressed(kDWCUtilScreenRect)) {
        return 0xe;
    }
    idx = FX_DivS32(sState_util_setting_list.x4, 0x1d);
    r = kButtonPalettes_util_setting_list.r[1];
    for (i = 0; i < 4; i++, idx++) {
        if (idx != 2 && idx != 6 && DWCUtilInput_IsTouchPressedPosSize(&r)) {
            return kRowToItem_util_setting_list[idx];
        }
        r.y += 0x1d;
    }
    idx = FX_DivS32(sState_util_setting_list.x4, 0x1d);
    for (i = 0; i < 4; i++, idx++) {
        if (idx == 2) {
            r = kButtonPalettes_util_setting_list.r[3];
            off = i * 0x1d;
            r.y += (u16)off;
            if (DWCUtilInput_IsTouchPressedPosSize(&r)) {
                return 2;
            }
            r = kButtonPalettes_util_setting_list.r[2];
            r.y += (u16)off;
            if (DWCUtilInput_IsTouchPressedPosSize(&r)) {
                return 3;
            }
            break;
        }
    }
    idx = FX_DivS32(sState_util_setting_list.x4, 0x1d);
    for (i = 0; i < 4; i++, idx++) {
        if (idx == 6) {
            r = kButtonPalettes_util_setting_list.r[3];
            off = i * 0x1d;
            r.y += (u16)off;
            if (DWCUtilInput_IsTouchPressedPosSize(&r)) {
                return 7;
            }
            r = kButtonPalettes_util_setting_list.r[2];
            r.y += (u16)off;
            if (DWCUtilInput_IsTouchPressedPosSize(&r)) {
                return 8;
            }
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        if (DWCUtilInput_IsTouchPressed(kFixedButtonRects_util_setting_list[i])) {
            return i + 0xb;
        }
    }
    return 0xe;
}

#pragma thumb reset
