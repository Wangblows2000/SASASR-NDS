/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_config[];

s32 DWCUtilConfig_GetStatus(s32 p0) {
    return *(u8 *)((*(u32 *)sWork_util_config + ((s32)p0 << 8)) + 0xe7);
}

#pragma thumb reset
