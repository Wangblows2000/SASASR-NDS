/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_config[];
s32 MI_CpuCopy8();

void DWCUtilConfig_GetSsid(s32 p0) {
    MI_CpuCopy8((*(u32 *)sWork_util_config + 0x440), p0, 0x20);
}

#pragma thumb reset
