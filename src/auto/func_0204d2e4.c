/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021189a0[];
s32 func_020dac5c();
extern u8 data_027e0064[];

void func_0204d2e4(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)*(u32 *)((u8 *)p1 + 0xc);
    if (t0 != 0) {
        func_020dac5c(data_021189a0, t0);
        *(u32 *)((u8 *)*(u32 *)data_027e0064 + 0xb84) = (u32)data_021189a0;
        *(u32 *)((u8 *)*(u32 *)data_027e0064 + 0xbd8) = *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x4);
    }
}

#pragma thumb reset
