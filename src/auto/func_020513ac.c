/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021189c0[];
s32 func_0204e3c0();
s32 func_0206c650();

void func_020513ac(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)data_021189c0 + 0x4);
    if (t0 != 0) {
        s32 t1 = func_0204e3c0(t0);
        func_0206c650(((u8 *)p1 + 0x14), t1);
        return;
    }
    func_0206c650(((u8 *)p1 + 0x14), 0);
}

#pragma thumb reset
