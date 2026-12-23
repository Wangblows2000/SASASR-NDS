/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWfcLinkState[];
s32 NetPacketHeap_Free();
s32 WfcLink_PollError();

void WfcLink_OnSent(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)sWfcLinkState + 0x4);
    if (*(u8 *)((u8 *)*(u32 *)((u8 *)sWfcLinkState + 0x4) + 0x3358) == 0) {
        s32 t1 = *(u32 *)((u8 *)(t0 + 0x3360) + ((s32)p1 << 2));
        if (t1 != 0) {
            *(u16 *)((u8 *)t1 + 0x12) = (*(u16 *)((u8 *)t1 + 0x12) & ~(1 << p1));
            *(u16 *)((u8 *)t1 + 0x10) = (~(1 << p1) & *(u16 *)((u8 *)t1 + 0x10));
            *(u32 *)((u8 *)(t0 + 0x3360) + ((s32)p1 << 2)) = *(u32 *)((u8 *)t1 + ((s32)p1 << 2));
            if (*(u16 *)((u8 *)t1 + 0x10) == 0) {
                NetPacketHeap_Free((t0 + 0x3194), t1, t1, (t0 + 0x3360));
            }
        }
    }
    WfcLink_PollError(t0);
}

#pragma thumb reset
