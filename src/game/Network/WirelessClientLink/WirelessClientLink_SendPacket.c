/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NetLink_NewDataMessage();
s32 MI_CpuCopy8();
s32 NetLink_PostMessage();

void WirelessClientLink_SendPacket(s32 p0, u8 *p1, s32 p2, s32 p3) {
    s32 v0 = 8;
    if ((s32)p2 == 0) {
        v0 = 7;
    }
    s32 t1 = NetLink_NewDataMessage(p0, v0, ((u32)*(u32 *)p1 >> 0x10));
    MI_CpuCopy8(p1, (t1 + 0x4), ((u32)*(u32 *)p1 >> 0x10));
    NetLink_PostMessage(p0, t1, p3);
}

#pragma thumb reset
