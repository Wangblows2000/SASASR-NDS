/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021189c0[];
s32 func_0204e358();
s32 func_0206c68c();

void func_02051330(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)((u8 *)data_021189c0 + 0x4);
    if (t0 != 0) {
        s32 t1 = func_0204e358(t0, ((u32)(*(u32 *)*(u32 *)((u8 *)p1 + 0xc) << 0x18) >> 0x18));
        func_0206c68c(((u8 *)p1 + 0x14), t1);
    }
}

#pragma thumb reset
