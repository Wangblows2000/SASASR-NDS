/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_tp[];

s32 TP_CheckError(s32 p0) {
    return ((s32)p0 & *(u16 *)((u8 *)sWork_tp + 0x38));
}

#pragma thumb reset
