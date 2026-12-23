/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sIsResetOccurred_os_pxi[];

s32 OSi_IsResetOccurred(void) {
    return *(u16 *)sIsResetOccurred_os_pxi;
}

#pragma thumb reset
