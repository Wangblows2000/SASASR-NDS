/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_tp[];

s32 TP_GetLatestIndexInAuto(void) {
    return *(u16 *)((u8 *)sWork_tp + 0x10);
}

#pragma thumb reset
