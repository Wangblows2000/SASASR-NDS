/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021189c0[];
s32 func_0204e1a4();
s32 func_0206c650();

void func_020512b8(s32 p0, u8 *p1) {
    s32 t0 = func_0204e1a4(*(u32 *)((u8 *)data_021189c0 + 0x4), ((u32)(*(u32 *)*(u32 *)((u8 *)p1 + 0xc) << 0x18) >> 0x18));
    func_0206c650(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset
