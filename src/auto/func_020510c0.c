/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021189c0[];
s32 func_02053b88();
s32 func_02038334();
s32 func_0204dd98();
s32 func_0206c650();

void func_020510c0(s32 p0, s32 p1) {
    if (*(u32 *)((u8 *)data_021189c0 + 0x4) == 0) {
        s32 t0 = func_02053b88(0x134c, 0);
        s32 t1 = func_02038334(0x134c, t0);
        if (t1 != 0) {
            func_0204dd98();
        }
        *(u32 *)((u8 *)data_021189c0 + 0x4) = t0;
        func_0206c650(((u8 *)p1 + 0x14), 1);
        return;
    }
    func_0206c650(((u8 *)p1 + 0x14), 0);
}

#pragma thumb reset
