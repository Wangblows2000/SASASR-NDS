/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02121bb4[];
s32 MI_CpuCopy();

void WCMi_SetCpsifMacAddress(s32 p0) {
    MI_CpuCopy(p0, data_02121bb4, 6);
}

#pragma thumb reset
