/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_GetMatchCnt();
s32 MI_CpuFill8();

void DWCi_NodeInfoList_Clear(void) {
    s32 t0 = DWCi_GetMatchCnt();
    MI_CpuFill8((t0 + 0x50), 0, 0x504);
}

#pragma thumb reset
