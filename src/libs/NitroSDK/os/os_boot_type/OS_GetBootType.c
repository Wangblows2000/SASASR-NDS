/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_GetBootInfo();

s32 OS_GetBootType(void) {
    s32 t0 = OS_GetBootInfo();
    return *(u16 *)t0;
}

#pragma thumb reset
