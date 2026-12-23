/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWfcLinkState[];
s32 WfcLink_HandleFriendStatus();

void WfcLink_OnFriendStatus(s32 p0, s32 p1, s32 p2, s32 p3) {
    WfcLink_HandleFriendStatus(*(u32 *)((u8 *)sWfcLinkState + 0x4), p0, p1, p2, p3);
}

#pragma thumb reset
