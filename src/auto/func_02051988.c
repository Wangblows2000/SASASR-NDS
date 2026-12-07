/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021189c0[];

void func_02051988(void) {
    s32 t0 = *(u32 *)((u8 *)data_021189c0 + 0x4);
    if (t0 != 0) {
        s32 t1 = *(u32 *)((u8 *)t0 + 0x1344);
        if (t1 != 0) {
            *(u32 *)((u8 *)t0 + 0x1344) = (t1 - 0x1);
        }
    }
}

#pragma thumb reset
