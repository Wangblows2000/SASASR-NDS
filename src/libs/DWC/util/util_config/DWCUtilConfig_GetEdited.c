/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_config[];

s32 DWCUtilConfig_GetEdited(void) {
    return (*(u32 *)sWork_util_config + 0x400);
}

#pragma thumb reset
