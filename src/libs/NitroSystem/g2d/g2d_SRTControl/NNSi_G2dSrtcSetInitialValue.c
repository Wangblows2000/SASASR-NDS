/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MIi_CpuClear16();

void NNSi_G2dSrtcSetInitialValue(u8 *p0) {
    MIi_CpuClear16(0, ((u8 *)p0 + 0x4), 0x18);
    *(u32 *)((u8 *)p0 + 0x4) = 0x1000;
    *(u32 *)((u8 *)p0 + 0x8) = 0x1000;
}

#pragma thumb reset
