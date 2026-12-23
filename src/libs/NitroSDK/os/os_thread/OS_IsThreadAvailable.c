/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 OSi_IsThreadInitialized[];

s32 OS_IsThreadAvailable(void) {
    return *(u32 *)OSi_IsThreadInitialized;
}

#pragma thumb reset
