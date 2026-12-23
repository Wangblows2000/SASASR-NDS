/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWfcLinkState[];

void WfcLink_OnServersUpdated(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)sWfcLinkState + 0x4);
    if ((s32)p1 != 0) {
        *(u8 *)((u8 *)t0 + 0x31b2) = 1;
    }
    *(u8 *)((u8 *)t0 + 0x31ad) = 1;
}

#pragma thumb reset
