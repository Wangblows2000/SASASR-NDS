/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sState_util_setting_list[];

void DWCUtilSettingList_SetIsFromMethodMenu(s32 p0) {
    *(u8 *)((u8 *)sState_util_setting_list + 0x1) = p0;
}

#pragma thumb reset
