#include <nitro/types.h>
#include <w62/w62.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x4];
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
} UnkSub_02084a20;

typedef struct {
    u8 pad0[0x8];
    UnkSub_02084a20 *f8;
} UnkObj_02084a20;

typedef struct {
    u8 pad0[0xf5];
    u8 ff5;
    u8 ff6;
} UnkCtx_02084a20;

extern UnkObj_02084a20 sState_util_setting_list;

UnkCtx_02084a20 *DWCUtilConfig_GetEdited(void);
BOOL DWCUtilSettingList_IsItemEnabled(s32 a);
void DWCUtilSettingList_SetButtonSprite(s32 a, s32 b, s32 c);

void DWCUtilSettingList_DrawRowButtons(s32 a, s32 b) {
    UnkCtx_02084a20 *p = DWCUtilConfig_GetEdited();
    s32 x;
    s32 y;
    s32 c;
    s32 z;

    switch (a) {
    case 0:
    case 1:
        x = 0;
        y = 0;
        if (!DWCUtilSettingList_IsItemEnabled(0)) {
            y = 2;
        }
        break;
    case 2:
        z = 0;
        y = 0;
        if (p->ff5) {
            x = 1;
            c = 4;
        } else {
            x = 2;
            c = 3;
        }
        if (sState_util_setting_list.f8->f4) {
            y = 1;
        }
        if (sState_util_setting_list.f8->f5) {
            z = 1;
        }
        DWCUtilSettingList_SetButtonSprite(c, z, b);
        break;
    case 3:
    case 4:
    case 5:
        x = 0;
        if (p->ff5) {
            y = 2;
        } else {
            y = 0;
        }
        break;
    case 6:
        z = 0;
        y = 0;
        if (p->ff6) {
            x = 1;
            c = 4;
        } else {
            if (p->ff5 == 0) {
                y = 2;
            }
            x = 2;
            c = 3;
        }
        if (sState_util_setting_list.f8->f6) {
            y = 1;
        }
        if (sState_util_setting_list.f8->f7) {
            z = 1;
        }
        DWCUtilSettingList_SetButtonSprite(c, z, b);
        break;
    case 7:
    case 8:
        x = 0;
        if (p->ff6) {
            y = 2;
        } else {
            y = 0;
        }
        break;
    default:
        x = 0;
        y = 2;
        break;
    }
    DWCUtilSettingList_SetButtonSprite(x, y, b);
}

#pragma thumb reset
