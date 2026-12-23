/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWfcLinkState[];
s32 WfcLink_PollError();

void WfcLink_OnLogin(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)sWfcLinkState + 0x4);
    if ((s32)p0 != 0) {
        WfcLink_PollError(t0, sWfcLinkState);
    }
    *(u8 *)((u8 *)t0 + 0x31ac) = 1;
}

#pragma thumb reset
