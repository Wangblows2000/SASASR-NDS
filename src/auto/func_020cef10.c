/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02113a80[];
s32 func_020d4b04();
s32 func_020d5058();

void func_020cef10(s32 p0, s32 p1, s32 p2) {
    s32 t0 = *(u32 *)data_02113a80;
    if (t0 != -1) {
        if ((u32)(s32)p2 > (u32)0x1c) {
            func_020d4b04(t0, p0, ((u8 *)p1 + 0x5000200), p2, 1);
            return;
        }
    }
    func_020d5058(p0, ((u8 *)p1 + 0x5000200), p2);
}

#pragma thumb reset
