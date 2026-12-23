/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NetLink_NewDataMessage();
s32 MI_CpuCopy8();
s32 NetLink_PostMessage();

void WfcLink_RequestAnybodyMatch(s32 p0, s32 p1) {
    s32 t0 = NetLink_NewDataMessage(p0, 5, 3);
    MI_CpuCopy8(p1, (t0 + 0x4), 3);
    NetLink_PostMessage(p0, t0, -1);
}

#pragma thumb reset
