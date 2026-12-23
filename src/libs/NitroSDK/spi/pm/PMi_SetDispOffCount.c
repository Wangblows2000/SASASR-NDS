/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_pm[];

void PMi_SetDispOffCount(void) {
    *(u32 *)((u8 *)sWork_pm + 0x8) = *(u32 *)0x2fffc3c;
}

#pragma thumb reset
