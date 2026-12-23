/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sRakuRaku[];

s32 RakuRaku_GetWcmState(void) {
    return *(u32 *)((u8 *)sRakuRaku + 0x2c);
}

#pragma thumb reset
