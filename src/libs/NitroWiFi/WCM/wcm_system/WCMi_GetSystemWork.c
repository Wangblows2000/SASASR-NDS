/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 wcmw[];

s32 WCMi_GetSystemWork(void) {
    return *(u32 *)((u8 *)wcmw + 0x4);
}

#pragma thumb reset
