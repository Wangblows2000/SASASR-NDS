#include <nitro/types.h>
#include <w28/w28.h>

#pragma thumb on

s32 DWCUtilSettingList_FindVisibleRow(s32 a) {
    s32 base = FX_DivS32(sState_util_setting_list.f4, 0x1d);
    s32 i;
    for (i = 0; i < 4; i++, base++) {
        if (base == a) {
            return i;
        }
    }
    return -1;
}

#pragma thumb reset
