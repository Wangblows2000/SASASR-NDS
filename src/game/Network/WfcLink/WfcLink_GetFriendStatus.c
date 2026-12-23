/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWC_GetFriendStatus();

s32 WfcLink_GetFriendStatus(s32 p0, s32 p1, u8 *p2) {
    if ((u32)(s32)p1 < (u32)0x40) {
        s32 v0;
        if ((s32)p2 != 0) {
            s32 t1 = *(u16 *)((u8 *)((s32)p0 + ((s32)p1 << 1)) + 0x329e);
            *(u16 *)p2 = t1;
            v0 = t1;
        }
        s32 t2 = ((s32 (*)())*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x3370) + 0x28) + 0x14))(*(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x3370) + 0x28), p1, *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x3370) + 0x28) + 0x14), v0);
        s32 t3 = DWC_GetFriendStatus(t2, 0);
        return t3;
    }
    if ((s32)p2 != 0) {
        *(u16 *)p2 = 0;
    }
    return 0;
}

#pragma thumb reset
