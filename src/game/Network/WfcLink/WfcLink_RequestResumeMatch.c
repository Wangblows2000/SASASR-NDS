/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NetLink_NewMessage();
s32 NetLink_PostMessage();

void WfcLink_RequestResumeMatch(s32 p0) {
    s32 t0 = NetLink_NewMessage(p0, 0xa);
    NetLink_PostMessage(p0, t0, 5);
}

#pragma thumb reset
