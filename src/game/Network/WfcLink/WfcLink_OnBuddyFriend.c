/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWfcLinkState[];

void WfcLink_OnBuddyFriend(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)sWfcLinkState + 0x4);
    *(u8 *)((u8 *)t0 + 0x31b2) = 1;
    s32 t1 = *(u32 *)((u8 *)t0 + 0x3370);
    if (t1 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t1 + 0x28) + 0x1c))(*(u32 *)((u8 *)t1 + 0x28), p0, 0);
    }
}

#pragma thumb reset
