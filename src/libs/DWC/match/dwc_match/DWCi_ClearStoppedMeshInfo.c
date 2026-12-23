/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_GetMatchCnt();
s32 MI_CpuFill8();

void DWCi_ClearStoppedMeshInfo(void) {
    s32 t0 = DWCi_GetMatchCnt();
    *(u32 *)((u8 *)t0 + 0x5a8) = 0;
    s32 t1 = DWCi_GetMatchCnt(t0);
    MI_CpuFill8((t1 + 0x5ac), 0, 0x28);
}

#pragma thumb reset
