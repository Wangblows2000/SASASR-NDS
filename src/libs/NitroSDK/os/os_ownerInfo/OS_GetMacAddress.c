/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MI_CpuCopy8();

void OS_GetMacAddress(s32 p0) {
    MI_CpuCopy8(0x2fffcf4, p0, 6);
}

#pragma thumb reset
