/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sState_util_setting_list[];
s32 FX_DivS32();

s32 DWCUtilSettingList_GetRowAt(s32 p0) {
    s32 t0 = FX_DivS32(*(u16 *)((u8 *)sState_util_setting_list + 0x4), 0x1d);
    return (t0 + (s32)p0);
}

#pragma thumb reset
