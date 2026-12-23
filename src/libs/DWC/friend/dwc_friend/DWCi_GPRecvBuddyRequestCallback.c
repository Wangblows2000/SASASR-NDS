/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_dwc_friend[];
void DWCi_GPGetInfoCallback_RecvBuddyRequest();
s32 gpGetInfo();

void DWCi_GPRecvBuddyRequestCallback(s32 p0, u8 *p1) {
    if (*(u32 *)((u8 *)*(u32 *)((u8 *)sWork_dwc_friend + 0xc) + 0x18) != 0) {
        gpGetInfo(p0, *(u32 *)p1, 0, 0, (u32)DWCi_GPGetInfoCallback_RecvBuddyRequest, 0);
    }
}

#pragma thumb reset
