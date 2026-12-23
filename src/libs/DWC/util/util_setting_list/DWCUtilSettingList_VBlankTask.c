#include <nitro/types.h>
#include <w28/w28.h>

#pragma thumb on

extern u8 kRowBgOffset_util_setting_list[];

#define REG_BG0OFS (*(vu32 *)0x04000010)
#define REG_BG2OFS (*(vu32 *)0x04000018)

void DWCUtilSettingList_VBlankTask(void) {
    s32 q;
    s32 r;
    if (sState_util_setting_list.f8->f44 != 0) {
        q = FX_DivS32(sState_util_setting_list.f4, 0x1d);
        r = FX_ModS32(sState_util_setting_list.f4, 0x1d) - 0x33;
        REG_BG0OFS = (r << 16) & 0x1ff0000;
        REG_BG2OFS = ((r + kRowBgOffset_util_setting_list[q]) << 16) & 0x1ff0000;
        sState_util_setting_list.f8->f44 = 0;
    }
}

#pragma thumb reset
