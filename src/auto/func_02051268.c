/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021189c0[];
s32 func_0204e280();
s32 func_0206c9c0();
s32 func_0206c6e0();
extern u8 data_0210afd8[];
s32 func_0206c61c();

void func_02051268(s32 p0, u8 *p1) {
    s32 t0 = func_0204e280(*(u32 *)((u8 *)data_021189c0 + 0x4), ((u32)(*(u32 *)*(u32 *)((u8 *)p1 + 0xc) << 0x18) >> 0x18));
    if (t0 != 0) {
        s32 t1 = *(s8 *)((u8 *)t0 + 0);
        if (t1 != 0) {
            s32 t2 = func_0206c9c0(t0, t1);
            func_0206c6e0(((u8 *)p1 + 0x14), t2);
            return;
        }
        func_0206c61c(((u8 *)p1 + 0x14), data_0210afd8);
        return;
    }
    func_0206c61c(((u8 *)p1 + 0x14), data_0210afd8);
}

#pragma thumb reset
