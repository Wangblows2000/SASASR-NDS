/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021189c0[];
s32 func_0206c68c();
s32 func_0206c664();

void func_02051094(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)data_021189c0 + 0x4);
    if (t0 != 0) {
        func_0206c68c(((u8 *)p1 + 0x14), *(u32 *)((u8 *)t0 + 0x1348), t0);
        return;
    }
    func_0206c664(((u8 *)p1 + 0x14), 0);
}

#pragma thumb reset
