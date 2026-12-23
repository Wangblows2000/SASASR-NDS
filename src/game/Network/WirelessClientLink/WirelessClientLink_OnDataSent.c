/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gWirelessClientLink[];
s32 NetPacketHeap_Free();
s32 OS_DisableInterrupts();
s32 OS_RestoreInterrupts();

void WirelessClientLink_OnDataSent(u8 *p0) {
    s32 t0 = *(u32 *)gWirelessClientLink;
    NetPacketHeap_Free((*(u32 *)gWirelessClientLink + 0x3194), *(u32 *)((u8 *)p0 + 0x14));
    s32 t1 = *(u16 *)((u8 *)p0 + 0xa);
    if (t1 == 4) {
        s32 t2 = OS_DisableInterrupts(t1);
        s32 t3 = (*(u32 *)((u8 *)t0 + 0x3f08) - 0x1);
        *(u32 *)((u8 *)t0 + 0x3f08) = t3;
        OS_RestoreInterrupts(t2, 0x3f08, t3);
    }
}

#pragma thumb reset
