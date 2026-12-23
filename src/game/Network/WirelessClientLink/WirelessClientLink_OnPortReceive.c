/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gWirelessClientLink[];
s32 DC_InvalidateRange();
s32 NetSession_ReceivePacket();

void WirelessClientLink_OnPortReceive(u8 *p0) {
    s32 t0 = *(u32 *)gWirelessClientLink;
    if (*(u16 *)((u8 *)p0 + 0x2) == 0) {
        if (*(u16 *)((u8 *)p0 + 0x4) == 0x15) {
            DC_InvalidateRange(*(u32 *)((u8 *)p0 + 0xc), *(u16 *)((u8 *)p0 + 0x10));
            NetSession_ReceivePacket(*(u32 *)((u8 *)t0 + 0x4), *(u32 *)((u8 *)p0 + 0xc), *(u16 *)((u8 *)p0 + 0x10));
        }
    }
}

#pragma thumb reset
