/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MIi_CpuCopy16();

void CpuLoadOAMSub_(s32 p0, s32 p1, s32 p2) {
    MIi_CpuCopy16(p0, ((u8 *)p1 + 0x7000400), p2);
}

#pragma thumb reset
