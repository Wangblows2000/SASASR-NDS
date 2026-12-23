/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_config[];

s32 DWCUtilConfig_GetData(void) {
    return *(u32 *)sWork_util_config;
}

#pragma thumb reset
