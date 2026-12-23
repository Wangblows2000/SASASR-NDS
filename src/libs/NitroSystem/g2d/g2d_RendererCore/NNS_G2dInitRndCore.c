/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MIi_CpuClear16();

void NNS_G2dInitRndCore(u8 *p0) {
    MIi_CpuClear16(0, p0, 0x70);
    *(u32 *)((u8 *)p0 + 0x4) = 2;
    *(u32 *)p0 = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    *(u32 *)((u8 *)p0 + 0x24) = 0;
    *(u32 *)((u8 *)p0 + 0x30) = 1;
    *(u32 *)((u8 *)p0 + 0x28) = 0;
}

#pragma thumb reset
