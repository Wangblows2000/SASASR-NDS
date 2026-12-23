/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void DWCi_GPGetInfoCallback_RecvBuddyAuth();
s32 gpGetInfo();

s32 DWCi_GPRecvBuddyAuthCallback(s32 p0, u8 *p1) {
    gpGetInfo(p0, *(u32 *)p1, 0, 0, (u32)DWCi_GPGetInfoCallback_RecvBuddyAuth, 0);
    return 1;
}

#pragma thumb reset
