/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_dwc_friend[];
s32 MI_CpuFill8();

void DWCi_DeleteFriendFromList(s32 p0, s32 p1, s32 p2) {
    if (*(u32 *)((u8 *)sWork_dwc_friend + 0xc) != 0) {
        MI_CpuFill8(((s32)p0 + (0xc * (s32)p1)), 0, 0xc);
        s32 t0 = *(u32 *)((u8 *)sWork_dwc_friend + 0xc);
        s32 t1 = *(u32 *)((u8 *)*(u32 *)((u8 *)sWork_dwc_friend + 0xc) + 0x3c);
        if (t1 != 0) {
            ((s32 (*)())t1)(p1, p2, *(u32 *)((u8 *)t0 + 0x40), t1);
        }
    }
}

#pragma thumb reset
