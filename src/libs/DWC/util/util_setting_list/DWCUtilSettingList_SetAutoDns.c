/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilConfig_GetEdited();
extern u8 sState_util_setting_list[];
s32 DWCUtilConfig_SetAutoDns();
s32 DWCUtilSettingList_DrawList();

void DWCUtilSettingList_SetAutoDns(s32 p0) {
    s32 t0 = DWCUtilConfig_GetEdited();
    if (*(u8 *)(t0 + 0xf6) != (s32)p0) {
        *(u8 *)(*(u32 *)((u8 *)sState_util_setting_list + 0x8) + 0x43) = p0;
        DWCUtilConfig_SetAutoDns(p0);
        DWCUtilSettingList_DrawList();
    }
}

#pragma thumb reset
