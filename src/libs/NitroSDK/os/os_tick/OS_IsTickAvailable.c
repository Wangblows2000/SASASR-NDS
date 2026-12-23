/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 OSi_UseTick[];

s32 OS_IsTickAvailable(void) {
    return *(u16 *)OSi_UseTick;
}

#pragma thumb reset
