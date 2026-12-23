/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NetLink_NewDataMessage();
s32 NetLink_PostMessage();

void WirelessClientLink_RequestConnect(s32 p0, s32 p1) {
    s32 t0 = NetLink_NewDataMessage(p0, 3, 4);
    *(u32 *)((u8 *)t0 + 0x4) = p1;
    NetLink_PostMessage(p0, t0, -1);
}

#pragma thumb reset
