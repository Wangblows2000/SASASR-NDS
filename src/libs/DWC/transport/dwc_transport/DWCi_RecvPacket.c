/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sTransWork_dwc_transport[];
s32 DWCi_UpdateLastRecvTick();
s32 DWCi_RecvReliable();
s32 DWCi_RecvUnreliable();

void DWCi_RecvPacket(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = *(u32 *)sTransWork_dwc_transport;
    if (t0 != 0) {
        if ((s32)p1 != 0) {
            if ((s32)p2 != 0) {
                DWCi_UpdateLastRecvTick(p0, t0);
                if ((s32)p3 != 0) {
                    DWCi_RecvReliable(p0, p1, p2);
                    return;
                }
                DWCi_RecvUnreliable(p0, p1, p2);
            }
        }
    }
}

#pragma thumb reset
