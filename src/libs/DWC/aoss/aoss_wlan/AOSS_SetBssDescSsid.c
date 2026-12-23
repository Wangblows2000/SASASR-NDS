/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MIi_CpuClear16();
s32 MI_CpuCopy8();

void AOSS_SetBssDescSsid(u8 *p0, u8 *p1) {
    MIi_CpuClear16(0, ((u8 *)p1 + 0xc), 0x20);
    *(u16 *)((u8 *)p1 + 0xa) = *(u32 *)p0;
    MI_CpuCopy8(((u8 *)p0 + 0x4), ((u8 *)p1 + 0xc), *(u16 *)((u8 *)p1 + 0xa));
}

#pragma thumb reset
