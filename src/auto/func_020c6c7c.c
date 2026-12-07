/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c02b4();
extern u8 data_021263bc[];
s32 func_020c6b00();
s32 func_020c6b38();

void func_020c6c7c(u8 *p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x4);
    if (t0 != 0) {
        func_020c02b4(t0, p0);
        *(u32 *)((u8 *)p0 + 0x4) = 0;
    }
    func_020c02b4(data_021263bc, p0);
    *(u8 *)((u8 *)p0 + 0x3d) = p1;
    if (t0 != 0) {
        func_020c6b00(t0, p0);
    }
    func_020c6b38(p0);
}

#pragma thumb reset
