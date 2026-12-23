/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MIi_CpuClear32();

void NetInfoRequests_ctor(u8 *p0) {
    MIi_CpuClear32(0, p0, 0x10);
    *(u32 *)((u8 *)p0 + 0x18) = 0;
    *(u32 *)((u8 *)p0 + 0x14) = 0;
    *(u32 *)((u8 *)p0 + 0x10) = 0;
}

#pragma thumb reset
