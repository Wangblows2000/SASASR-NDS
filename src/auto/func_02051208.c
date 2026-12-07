/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021189c0[];
s32 func_0206c650();
s32 func_0204e214();
s32 func_0206c9c0();
s32 func_0206c6e0();
extern u8 data_0210afd8[];
s32 func_0206c61c();

void func_02051208(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)((u8 *)data_021189c0 + 0x4);
    if (t0 == 0) {
        func_0206c650(((u8 *)p1 + 0x14), 0);
        return;
    }
    s32 t1 = func_0204e214(t0, ((u32)(*(u32 *)*(u32 *)((u8 *)p1 + 0xc) << 0x18) >> 0x18));
    if (t1 != 0) {
        s32 t2 = *(s8 *)((u8 *)t1 + 0);
        if (t2 != 0) {
            s32 t3 = func_0206c9c0(t1, t2);
            func_0206c6e0(((u8 *)p1 + 0x14), t3);
            return;
        }
        func_0206c61c(((u8 *)p1 + 0x14), data_0210afd8);
        return;
    }
    func_0206c61c(((u8 *)p1 + 0x14), data_0210afd8);
}

#pragma thumb reset
