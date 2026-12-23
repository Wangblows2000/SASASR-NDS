/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_config[];
s32 DWCUtilConfig_ParseIpAddr();

void DWCUtilConfig_SetNetmask(s32 p0) {
    DWCUtilConfig_ParseIpAddr(p0, (*(u32 *)sWork_util_config + 0x4f0), *(u32 *)sWork_util_config);
}

#pragma thumb reset
