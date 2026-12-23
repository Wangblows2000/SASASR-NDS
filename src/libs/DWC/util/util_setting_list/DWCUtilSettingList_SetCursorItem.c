/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sState_util_setting_list[];
extern u8 kItemToRow_util_setting_list[];
s32 DWCUtilSettingList_FindVisibleRow();
s32 DWCUtilSettingList_DrawCursor();

void DWCUtilSettingList_SetCursorItem(s32 p0) {
    *(u8 *)sState_util_setting_list = p0;
    s32 t0 = DWCUtilSettingList_FindVisibleRow(*(u8 *)((u8 *)kItemToRow_util_setting_list + (s32)p0), kItemToRow_util_setting_list);
    *(u8 *)((u8 *)sState_util_setting_list + 0x2) = t0;
    DWCUtilSettingList_DrawCursor();
}

#pragma thumb reset
