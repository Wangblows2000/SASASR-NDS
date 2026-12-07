/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212513c[];
s32 func_020c3018();
s32 func_020c2ff4();
s32 func_020c300c();
s32 func_020c2338();
s32 func_020c3000();

void func_020c2878(s32 p0) {
    s32 t0 = *(u32 *)(*(u32 *)((u8 *)data_0212513c + 0x8) + 0x80);
    if (t0 != 0) {
        s32 t1 = func_020c3018(p0, t0);
        func_020c2ff4(1);
        func_020c300c(*(u32 *)(*(u32 *)((u8 *)data_0212513c + 0x8) + 0x80));
        func_020c2338(p0);
        func_020c2ff4(0);
        func_020c300c(t1);
        func_020c3000();
        return;
    }
    func_020c2338();
}

#pragma thumb reset
