#include <nitro/types.h>
#include <w28/w28.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xf5];
    u8 ff5;
    u8 ff6;
} UnkStruct_0208897c;

extern u8 kRowToItem_util_setting_list[];
UnkStruct_0208897c *DWCUtilConfig_GetEdited(void);
void DWCUtilSettingList_DrawCursor(void);

void DWCUtilSettingList_UpdateCursorItem(void) {
    UnkStruct_0208897c *s;
    s32 i;
    if ((u8)(sState_util_setting_list.f0 + 0xf5) <= 2) {
        DWCUtilSettingList_DrawCursor();
        return;
    }
    s = DWCUtilConfig_GetEdited();
    i = sState_util_setting_list.f2 + FX_DivS32(sState_util_setting_list.f4, 0x1d);
    switch (i) {
    case 2:
        if (s->ff5 != 0) {
            sState_util_setting_list.f0 = 2;
        } else {
            sState_util_setting_list.f0 = 3;
        }
        break;
    case 6:
        if (s->ff6 != 0) {
            sState_util_setting_list.f0 = 7;
        } else {
            sState_util_setting_list.f0 = 8;
        }
        break;
    default:
        sState_util_setting_list.f0 = kRowToItem_util_setting_list[i];
        break;
    }
    DWCUtilSettingList_DrawCursor();
}

#pragma thumb reset
