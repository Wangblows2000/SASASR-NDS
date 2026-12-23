/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_AC_GetMemory();
s32 MIi_CpuCopy32();

void DWCi_AC_InsertApInfo(s32 p0, s32 p1) {
    s32 t0 = DWCi_AC_GetMemory(0x10);
    MIi_CpuCopy32(p1, (t0 + ((s32)p0 << 8)), 0xf0);
}

#pragma thumb reset
