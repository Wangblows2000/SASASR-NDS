/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sLoadingScreen[];

s32 LoadingScreen_IsActive(void) {
    return *(u8 *)((u8 *)sLoadingScreen + 0x1);
}

#pragma thumb reset
