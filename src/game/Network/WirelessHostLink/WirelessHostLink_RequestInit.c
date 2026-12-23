/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MI_CpuFill8();
s32 NetLink_NewDataMessage();
s32 NetLink_PostMessage();

void WirelessHostLink_RequestInit(s32 p0, s32 p1, s32 p2) {
    MI_CpuFill8(*(u32 *)((u8 *)p0 + 0x31c8), 0, 0x70);
    MI_CpuFill8(*(u32 *)((u8 *)p0 + 0x31cc), 0, 0x40);
    s32 t0 = NetLink_NewDataMessage(p0, 0, 1);
    *(u8 *)((u8 *)t0 + 0x4) = p1;
    *(u8 *)((u8 *)t0 + 0x5) = p2;
    NetLink_PostMessage(p0, t0, -1);
}

#pragma thumb reset
