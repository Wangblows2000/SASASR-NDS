/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_RecvPacket();

void DWCi_GT2ReceivedCallback_dwc_main(s32 p0, s32 p1, s32 p2, s32 p3) {
    DWCi_RecvPacket(p0, p1, p2, p3);
}

#pragma thumb reset
