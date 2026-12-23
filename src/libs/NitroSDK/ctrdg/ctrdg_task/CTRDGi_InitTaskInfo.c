/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MI_CpuFill8();

void CTRDGi_InitTaskInfo(s32 p0) {
    MI_CpuFill8(p0, 0, 0x24);
}

#pragma thumb reset
