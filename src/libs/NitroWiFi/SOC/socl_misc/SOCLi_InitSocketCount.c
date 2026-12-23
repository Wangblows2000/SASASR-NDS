/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 SOCLiSocketCount[];
s32 MI_CpuFill8();

void SOCLi_InitSocketCount(void) {
    MI_CpuFill8(SOCLiSocketCount, 0, 8);
}

#pragma thumb reset
