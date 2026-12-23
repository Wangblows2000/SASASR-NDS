/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWC_IsValidFriendData();
s32 DWC_DeleteBuddyFriendData();
s32 MI_CpuFill8();
extern u8 gGameData[];

s32 FriendRoster_DeleteFriend(s32 p0, s32 p1) {
    if ((u32)(s32)p1 < (u32)0x40) {
        s32 t0 = DWC_IsValidFriendData(((s32)((u8 *)p0 + 0x40) + (0xc * (s32)p1)));
        if (t0 != 0) {
            DWC_DeleteBuddyFriendData(((s32)((u8 *)p0 + 0x40) + (0xc * (s32)p1)));
            MI_CpuFill8(((s32)((u8 *)p0 + 0x360) + (0x14 * (s32)p1)), 0, 0x14);
            s32 t1 = *(u32 *)gGameData;
            if (*(u8 *)((u8 *)*(u32 *)gGameData + 0x1410) == 0) {
                ((s32 (*)())*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t1 + 0x8) + 0x18))(*(u32 *)((u8 *)t1 + 0x8), *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t1 + 0x8) + 0x18));
            }
            s32 t2 = *(u32 *)gGameData;
            if (*(u8 *)((u8 *)*(u32 *)gGameData + 0x1410) == 0) {
                *(u8 *)((u8 *)t2 + 0x1412) = 1;
            }
            return 1;
        }
        return 0;
    }
    return 0;
}

#pragma thumb reset
