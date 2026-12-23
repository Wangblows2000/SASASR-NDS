/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_config[];
s32 MI_CpuCopy8();

void DWCUtilConfig_SetSsid(s32 p0) {
    MI_CpuCopy8(p0, (*(u32 *)sWork_util_config + 0x440), 0x20);
    *(u8 *)((u8 *)*(u32 *)sWork_util_config + 0x4e7) = 0;
}

#pragma thumb reset
